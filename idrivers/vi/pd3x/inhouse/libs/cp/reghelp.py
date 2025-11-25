#!/usr/bin/python3
# Wed Oct 19 12:15:51 2022
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['ADCREF_SW']='''

    0x050C:    ADCREF_SW - Controls ADC reference


        ------+------------+---------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                               
        ------+------------+---------------------------------------------------------------------------------------------------------------------------
           04 | BUSY       | This bit is asserted when the GND_DGS or HRNG bit has been modified but settling time has not expired.                    
        ------+------------+---------------------------------------------------------------------------------------------------------------------------
           03 | HRNG_WE    |                                                                                                                           
        ------+------------+---------------------------------------------------------------------------------------------------------------------------
           02 | HRNG       | Adds 12.5V to the ADC common input.   Analog SW Ton/Toff settling time 10uS max.                                          
              |            | 0: Switch is open.  1: Enable +12.5V offset to ADC                                                                        
        ------+------------+---------------------------------------------------------------------------------------------------------------------------
           01 | GND_DGS_WE |                                                                                                                           
        ------+------------+---------------------------------------------------------------------------------------------------------------------------
           00 | GND_DGS    | Enable the use of Ground instead of segment DGS as ADC common_mode reference.  Analog SW Ton/Toff settling time 10uS max. 
              |            | 0: Switch is open.  1: GND DGS input to ADC                                                                               
              |            | NOT FOR SW USE (SW CONTROL is thru PE_DUT_CONNECT)                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CAL']='''

    0x023C:    ADC_CAL - Measure ADC Calibration co-efficient  hydrant

        This register contains the 19-bit coefficients for linearizing the Measure ADC Voltage/Current Measurements. Each level has 4 coefficients which are applied c0 +c1*Ref + c2*REF^2 + c3*REF^3. For the Common mode cal only 1 coefficient(c1) is provided for common mode correction.
        It is used to guarantee the encoding of PMU_ADC MEASURED when measuring a voltage or when measuring a current without regard to errors introduced by the common mode performance of the PMU. The PMU modes and measure ranges are specified in CONTROL register.
        If ADC_CAL_INH=1 in ADC_CAL_MODE register, the polynomial correction to the measured value will be bypassed.
        ADC_CAL_MODE register is used for setting common mode correction when measuring current.  If ADC_CAL_CM_INH = 0 in ADC_CAL_MODE register, the Common Mode corrections are applied to the   PMU_ADC_MEASURED value.
        This memory will be implemented as part of internal memory. See Figure 60.
        For Voltage Measure Calibration (MODE1, MV1):
        Range: -12.5V to +12.5V (PE_RNG_MV_LV_RNG=0)
        ADC Fixed Offset: 0x00000 (applied by RTL)
        M0_MV_C0 : LSB is 25V/(2^18) = 95.367uV.
        18b ADC Return:          19b Post Offset
        0x1FFFF: 12.5V        0x1FFFF
        0x00000:   0V                            0x00000
        0x20000: -12.5V        0x60000
        For Voltage Measure Calibration (MODE1, MV2): Note: ADC sample data returned as 18b Unipolar value, Post offset 19b 2's Complement
        Range: 0V to +6.25V (PE_RNG_MV_LV_RNG=1)
        ADC Fixed Offset: 0x00000 (applied by RTL)
        M0_MV_C0 : LSB is 6.25V/(2^18) = 23.842uV.
        18b ADC Return        19b Post Offset
        0x3FFFF: 6.25V        0x3FFFF
        0x20000 : 3.125V        0x20000
        0x00000:  0V        0x00000
        For Voltage Measure Calibration (MODE2, MV1):
        LP Range : -2V to +25V  (PE_CSR_MV_HV_RNG=0)
        ADC Fixed Offset: Add 0x1999A (20V offset applied by RTL)
        M0_MV_C0 : LSB is 25V/(2^18)*2 = 190.735uV .
        18b ADC Return         19b Post Offset
        0x1FFFF : 45V (illegal)    0x39999
        0x06666 : 25V         0x20000
        0x00000 : 20V        0x1999A
        0x23D70 : -2V        0x7D70A
        0x20000 : -5V (illegal)    0x7999A
        For Voltage Measure Calibration (MODE2, MV2):
        HP Range : 0V to +25V (PE_CSR_MV_HV_RNG=1)
        ADC Fixed Offset: 0x20000 (applied by RTL)
        M0_MV_C0 : LSB is 25V/(2^18) = 95.367uV.
        18b ADC Return          19b Post Offset
        0x1FFFF: 25V        0x3FFFF
        0x00000: 12.5V                         0x20000
        0x20000: 0V            0x00000
        For Current Measure Calibration:
        ADC Fixed Offset (applied by RTL)
        MI MODE 1 (Any MI range)  -  Subtract 0x0CCCC or add 0x73334
        MI MODE 2 (Any MI range)  -  Add 0x20000 then subtract 0x0CCCC (add 0x13334)
        The calibration formula is as follows
        x1 = reference value to be calibrated
        Normalized floating point calibration formula (all operands are normalized floating point numbers):
        Vcal = c0 + c1.x1 + c2.(x1^2) + c3.(x1^3) + FV_REF.CMC
        Fixed point calibration formula (all operands are 18bit fixed-point integers):
        Vcal= c0 + ((c1*x1) and gt; and gt;18)  +  ((c2*x1*x1) and gt; and gt;36) + ((c3*x1*x1*x1) and gt; and gt;54) + ((FV_REF*CMC) and gt; and gt;18)
        MODE 1:
        18b ADC Return          19b Post Offset
        0x1FFFF: 20uA (illegal)    0x19999
        0x0CCCD: Max legal        0x06667
        0x0B851: Max spec'd        0x051EB
        0x06666 : 0A           0x00000
        0x0147A: Min spec'd        0x7AE14
        0x00000: Min legal        0x7999A
        MODE 2:
        18b ADC Return          19b Post Offset
        0x1FFFF: 45uA (illegal)    0x39999
        0x0CCCD: Max legal        0x06667
        0x2B852  : Max spec'd    0x051EC
        0x06666  :  0A           0x00000
        0x2147B  :  Min spec'd    0x3AE15
        0x20000   : Min legal        0x7999A
        IR0_C0: LSB is 95.367 pA
        IR1_C0: LSB is 7.6294nA = 953.67 pA
        IR2_C0: LSB is 76.294nA = 9.5367 nA
        IR3_C0: LSB is 762.94nA = 95.367 nA
        C1 : LSB is 1/ 2^(18) = 3.814697e-6 (Note c1 is unsigned)
        0x00000 = gain 0
        0x10000 = gain 0.5
        0x20000 = gain 1.0
        0x3FFFF = gain 2.0  -  LSB
        C2 : LSB is 1 / (2^36 * C0_LSB)
        0x3FFFF = gain is +263143*(1/(2^36 * C0_LSB))
        0x00000 = gain is 0
        0x40000 = gain is -263144*(1/(2^36 * C0_LSB))
        C3 : LSB is 1 / (2^54 * C0_LSB^2)
        0x3FFFF = gain is +263143*(1/(2^54 * C0_LSB^2))
        0x00000 = gain is 0
        0x40000 = gain is -263144*(1/(2^54 * C0_LSB^2))
        The Common Mode Correction (CMC) resolution is as follows:
        CMC_LSB=MI_LSB/FV_LSB*2^18)
        FV LSB = 488uV
        Range 0 :  Current Meas range +/- 4uA == and gt; MI_LSB = 95.367pA
        R0_CMC_LSB = 745.48E-15 A/V
        Range 1 :  Current Meas range +/- 40uA == and gt; MI_LSB = 953.67pA
        R1_CMC_LSB = 7.4548E-12 A/V
        Range 2 :  Current Meas range +/- 400uA == and gt; MI_LSB = 9.5367nA
        R2_CMC_LSB = 74.548E-12 A/V
        Range 3 :  Current Meas range +/- 4mA == and gt; MI_LSB = 95.367nA
        R3_CMC_LSB = 745.48E-12 A/V

        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------
        18:00 | CALDAT | Calibration Coefficient                                                                                                                      
              |        | address 0-27 is for mode0 in below order                                                                                                     
              |        | 0-3: apply to MV1 (c0,c1,c2,c3)                                                                                                              
              |        | 4-7: apply to MV2 (c0,c1,c2,c3)                                                                                                              
              |        | 8-11: apply to MI IR0 (c0,c1,c2,c3)                                                                                                          
              |        | 12-15: apply to MI IR1 (c0,c1,c2,c3)                                                                                                         
              |        | 16-19: apply to MI IR2 (c0,c1,c2,c3)                                                                                                         
              |        | 20:23: apply to MI IR3 (c0,c1,c2,c3)                                                                                                         
              |        | 24: apply to CM correction MI IR0 (c1)                                                                                                       
              |        | 25: apply to CM correction MI IR1 (c1)                                                                                                       
              |        | 26: apply to CM correction MI IR2 (c1)                                                                                                       
              |        | 27: apply to CM correction MI IR3 (c1)                                                                                                       
              |        | Address 28-55 is for Mode 2 in same order as Mode 1                                                                                          
              |        | The MODE, RANGE, and LSB columns list the values for MV_C0, MV_C1, IR0_C0, IR1_C0, IR2_C0, IR3_C0,  C1, C2 and C3 for both mode0 and mode 1. 
              |        | c0, c1, c2, and c3 calibration coefficient LSB calculations for MV (Measure Voltage) and all four IR (Measure Current) ranges:               
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CAL_MODE']='''

    0x0244:    ADC_CAL_MODE - ADC calibration mode select


        ------+-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                                   
        ------+-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF           | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value. 
        ------+-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           03 | ADC_CAL_INH_WE    |                                                                                                                                               
        ------+-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           02 | ADC_CAL_INH       | Bypass Calibration on ADC measurement                                                                                                         
              |                   | 0: Calibration enabled on PMU_ADC measurement                                                                                                 
              |                   | 1: Calibration bypassed on PMU_ADC measurement                                                                                                
        ------+-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           01 | ADC_CAL_CM_INH_WE |                                                                                                                                               
        ------+-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------
           00 | ADC_CAL_CM_INH    | Bypass ADC Common mode correction                                                                                                             
              |                   | 0: not bypassed                                                                                                                               
              |                   | 1: bypassed                                                                                                                                   
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CAL_P']='''

    0x0240:    ADC_CAL_P - Measure ADC Calibration co-efficient hydrant Pointer

        This register contains the ram pointer for ADC_CAL

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                           
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------
        05:00 | ADR   | Pointer to ADC_CAL hydrant. Auto-incs on each access to ADC_CAL register and wraps back to 0 on last read. Values above 55 will be same as writing 0. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CFG']='''

    0x0230:    ADC_CFG - ADC configuration register

        LTC2358-18 ADC range configuration.
        ADC_CFG is used to control the ADC measure range only.  MEASURE_CSR.ADC_CH_MODE specifies whether PDIG3 is in 80 or 40 channel mode. If in 40 channel mode, SoftSpan values shifted to the ADC for channels 5-8 will be zeroed.

        ------+----------+-------------------------------
          Bit | Name     | Description                   
        ------+----------+-------------------------------
           31 | SSCH8_WE |                               
        ------+----------+-------------------------------
        30:28 | SSCH8    | (See SSCH1 description)       
        ------+----------+-------------------------------
           27 | SSCH7_WE |                               
        ------+----------+-------------------------------
        26:24 | SSCH7    | (See SSCH1 description)       
        ------+----------+-------------------------------
           23 | SSCH6_WE |                               
        ------+----------+-------------------------------
        22:20 | SSCH6    | (See SSCH1 description)       
        ------+----------+-------------------------------
           19 | SSCH5_WE |                               
        ------+----------+-------------------------------
        18:16 | SSCH5    | (See SSCH1 description)       
        ------+----------+-------------------------------
           15 | SSCH4_WE |                               
        ------+----------+-------------------------------
        14:12 | SSCH4    | (See SSCH1 description)       
        ------+----------+-------------------------------
           11 | SSCH3_WE |                               
        ------+----------+-------------------------------
        10:08 | SSCH3    | (See SSCH1 description)       
        ------+----------+-------------------------------
           07 | SSCH2_WE |                               
        ------+----------+-------------------------------
        06:04 | SSCH2    | (See SSCH1 description)       
        ------+----------+-------------------------------
           03 | SSCH1_WE |                               
        ------+----------+-------------------------------
        02:00 | SSCH1    | SoftSpan Configuration        
              |          | 000  -  Channel Disabled      
              |          | 001  -  0V-6.25V              
              |          | 010                           
              |          | 011                           
              |          | 100                           
              |          | 101                           
              |          | 111 -  Full Range (+/- 12.5v) 
        ------+----------+------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_RAW_DAT']='''

    0x0248:    ADC_RAW_DAT - Raw ADC data

        This register contains the first  raw sample for each ADC channel per capture. The sample is not calibrated nor accumulated and preserves the ADC SoftSpan and Channel ID information.
        This memory will be implemented as part of internal memory. See Figure 60.

        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                      
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        23:00 | VAL   | : RAW ADC sample data.                                                                                                                                                                                           
              |       | [23:21]  -  SoftSpan value                                                                                                                                                                                       
              |       | [20:18]  -  Channel ID                                                                                                                                                                                           
              |       | [17:0]    -  ADC 18-bit sample value                                                                                                                                                                             
              |       | The ADC sample data format is 2's complement except when Control.Mode is in Mode 1 and PE_RNG.MV_LV_RNG= 1 (0-6.25V Range).  When configured for 0-6.25V range(ADC SoftSpan='b001),  the ADC format is Unipolar. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['AVG_CNT']='''

    0x0218:    AVG_CNT - Number of samples taken for the current measurement.

        This register records the number of samples taken for the current measurement.

        ------+-------+--------------------------------------------------------------
          Bit | Name  | Description                                                  
        ------+-------+--------------------------------------------------------------
        07:00 | VAL   | Number of raw ADC samples taken for the current measurement. 
        ------+-------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AVG_SIZE']='''

    0x0214:    AVG_SIZE - Number of raw ADC samples to average, for each channel, to produce each measurement.

        This register can be written with the number of consecutive, raw ADC samples that are to be averaged to produce a measurement value for each channel.  In the FPGA, raw ADC samples are actually summed without the subsequent division required to produce the average value.  The division operation is performed in software.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                         
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | VAL   | Number of consecutive, raw ADC samples to be averaged (actually, summed only; no divide) to produce a measurement for each channel. MIN value of 1. 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CALBUS']='''

    0x0020:    CALBUS - CSR for CALBUS control and timer


        ------+---------+----------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                            
        ------+---------+----------------------------------------------------------------------------------------
           31 | CVAL_WE |                                                                                        
        ------+---------+----------------------------------------------------------------------------------------
        30:16 | CVAL    | Timer count down value, in 1us increments. This is loaded into the cal settling timer  
              |         | anytime the relay outputs change via the XCAL_CSR register, or a cal_bus_rst.  Default 
              |         | 5000=5000*1uS=5mS                                                                      
        ------+---------+----------------------------------------------------------------------------------------
           11 | CBRST   | Read back of the state of the CALBUSRST signal                                         
        ------+---------+----------------------------------------------------------------------------------------
           10 | CBUSY   | Indicates that the Cal relay settling timer is non-zero                                
        ------+---------+----------------------------------------------------------------------------------------
           09 | G_WE    |                                                                                        
        ------+---------+----------------------------------------------------------------------------------------
           08 | G       | Backplane to instrument guard DC cal relay control                                     
              |         | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+---------+----------------------------------------------------------------------------------------
           07 | LS_WE   |                                                                                        
        ------+---------+----------------------------------------------------------------------------------------
           06 | LS      | Backplane to instrument low sense DC cal relay control                                 
              |         | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+---------+----------------------------------------------------------------------------------------
           05 | HS_WE   |                                                                                        
        ------+---------+----------------------------------------------------------------------------------------
           04 | HS      | Backplane to instrument high sense DC cal relay control                                
              |         | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+---------+----------------------------------------------------------------------------------------
           03 | LF_WE   |                                                                                        
        ------+---------+----------------------------------------------------------------------------------------
           02 | LF      | Backplane to instrument low force DC cal relay control                                 
              |         | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+---------+----------------------------------------------------------------------------------------
           01 | HF_WE   |                                                                                        
        ------+---------+----------------------------------------------------------------------------------------
           00 | HF      | Backplane to instrument high force DC cal relay control                                
              |         | 1=closed, 0=open  Reset to the default value if CALBUSRST is received                  
        ------+---------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CHSW_CSR']='''

    0x0500:    CHSW_CSR - Control  and amp; Status for Channel Switch Control


        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PENDING | This bit is asserted when one of the CHSW_STATE registers' K_ADC or K_PMU bits has been modified for chan - els 0 - 79, but the change in state has not yet been implemented in the associated channel switch. It is the logical OR of all CHSW_STATE PENDING bits for chan - els 0 - 79. 
              |         | 0: all CHSW_STATE registers reflect the state of associated channel switches.  1: one or more CHSW_STATE registers has been modified, but the assoed                                                                                                                                      
              |         | channel switches have not yet been updated.  The logical OR of the four                                                                                                                                                                                                                   
              |         | PENDING bits, is Mirrored in the STATUS register as CHSW_PENDING.                                                                                                                                                                                                                         
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | BUSY    | Asserted high from the instant the PROG bit is strobed until all switch state has settled.                                                                                                                                                                                                
              |         | 0: Switches have settled.                                                                                                                                                                                                                                                                 
              |         | 1: Switch state is in the process of being updated.  This bit is mirrored he                                                                                                                                                                                                              
              |         | STATUS register as CHSW_BUSY.                                                                                                                                                                                                                                                             
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | PROG    | A write to this bit will cause the switch states to be updated for those SPI daisy chains that have been modified in the shadow registers. Self-clearing bit.                                                                                                                             
              |         | NOT FOR SW USE (SW CONTROL is thru PE_DUT_CONNECT)                                                                                                                                                                                                                                        
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CHSW_PREV']='''

    0x0508:    CHSW_PREV - Previous contents of 160-bit shift chain.

        The channel switches comprise a serial shift register chain for DUT disconnect control.  When the CHSW_CSR register PROG bit or DUTCONN_PROG bit is written the PDIG FPGA will program the corresponding channel switch control devices. While a daisy chain of switches or shift registers is being programmed, the serial output data of the daisy chain is the previous state of the devices.  That data is used to update the CHSW_PREV register data such that it will always reflect the condition of the switches before the last switch programming operation.
        THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
           01 | K_ADC | Previous Open/Short switch status for the associated channel: 
              |       | 0: Switch is open.  1: Switch is closed.                      
        ------+-------+---------------------------------------------------------------
           00 | K_PMU | Previous Leakage switch status for the associated channel:    
              |       | 0: Switch is open.  1: Switch is closed.                      
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CHSW_STATE']='''

    0x0504:    CHSW_STATE - Switch Control of 160-bit shift chain to connect ADC or PMU to DUT

        Implemented 160-bit shift chain using 74AHC594 devices.

        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                       
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | PENDING  | This bit is asserted when any of the K_ADC or K_PMU bits has been modified but the change in state has not yet been implemented in the associated channel switch. 
              |          | Pending value:                                                                                                                                                    
              |          | 0: K_ADC and K_PMU reflect the state of associated channel switches.                                                                                              
              |          | 1: K_ADC and/or K_PMU has been modified, but the associated cel                                                                                                   
              |          | switches have not yet been updated.                                                                                                                               
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | K_ADC_WE |                                                                                                                                                                   
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | K_ADC    | Open or close the ADC switch for the associated channel.                                                                                                          
              |          | 0: Switch is open.  1: Switch is closed.                                                                                                                          
              |          | NOT FOR SW USE (SW CONTROL is thru PE_DUT_CONNECT)                                                                                                                
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | K_PMU_WE |                                                                                                                                                                   
        ------+----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | K_PMU    | Open or close the PMU switch for the associated channel.                                                                                                          
              |          | 0: Switch is open.  1: Switch is closed.                                                                                                                          
              |          | NOT FOR SW USE (SW CONTROL is thru PE_DUT_CONNECT)                                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_ACC']='''

    0x0234:    CH_ACC - Channel averaging accumulator hydrant memory.

        Hydrant register that contains the accumulator results per ADC channel. This memory will be implemented as part of internal memory. See Figure 60.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                      
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | : Accumulator hydrant data.  For read operations, each 32-bit value is the 27b per channel accumulated value (sign extended to 32b). The number of samples for each channel that are accumulated based on the AVG_SIZE register. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH_ACC_P']='''

    0x0238:    CH_ACC_P - Channel averaging accumulator hydrant pointer

        Accumulator results (per ADC channel)

        ------+-------+--------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------
        02:00 | ADDR  | Address for CH_ACC readback using the CH_ACC hydrant, or for writing from the CPU. CH_ACC_P wraps after max value. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['CNV_RESYNC_INT']='''

    0x022C:    CNV_RESYNC_INT - Delay following a trigger before the next ADC conversion is performed.

        This is the fixed delay (after the post-trigger delay; TRIG_DLY register) used to resynchronize the ADC capture pulse to a trigger.  Units are 100MHz clock cycles.  When a trigger is received, the next ADC conversion will occur CNV_RESYNC_INT.VAL clock cycles later.  Converts after that will be a SAMPLE_INT register intervals until the next valid trigger is received.  Ordinarily, VAL will be set to be the time it takes for a conversion and acquisition to complete.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:00 | VAL   | Number of 100MHz clock cycles after a valid trigger when the next ADC convert will be scheduled to occur.  Out of reset, the default resynchronization interval is 10usec. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CONTROL']='''

    0x0104:    CONTROL - Global control register

        The Control register Mode change is is responded to globally by all PE channels within the segment. Prior to executing a mode change,  SW must ensure that STATUS.PE_BUSY is deasserted.  SW must again poll for PE_BUSY to deassert after a mode change before any additional changes to the instrument Unison inputs may be performed.

        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                                                                   
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | MODE_WE |                                                                                                                                                                                                                                                                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | MODE    | Specifies the instrument mode. This is the output and input voltage range that the instrument operates over. When in the -12.5V to +12.5V Mode, the PMU MV Range is -12.5V to +12.5V and the PMU FV Range is                                                                                                                  
              |         | 0      Mode 1, -12.5V to +12.5V. PMU FV Range is -12.5V to +12.5V and PMU FI range is 4mA. PMU MV and MI Ranges are specified using the PE_RNG register MV_LV_RNG and MI Fields respectively.                                                                                                                                 
              |         | When in Mode 1 measurement is High Precision (HP) only.                                                                                                                                                                                                                                                                       
              |         | 1      Mode 2, -2V to +25V. PMU FV Range is -2V to +25V and PMU FI Range is 4mA. PMU MV range is specified using the PE_CSR register MV_HV_RNG bit and MI range is specified using the PE_RNG register MI field. When in Mode 2 measurement may be switched between High/Low Precision with the PE_CSR.MV_HV_RNG (0=LP, 1=HP) 
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_CSR']='''

    0x0400:    CPSW_CSR - Initiates configuration of the three, 8-part calibration/PMU switch devices.  Also, provides a busy indicator status bit and a switch state status bit.

        Control and status register for the calibration/PMU Switches.  This register provides status on switch updates and register coherency, as well as a strobe bit to initiate switch programming.

        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                                                                                 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | CFG_DONE | After Power-up/Reset the ADGS5414 device must be configured for Daisy-chain mode.  This bit will be driven low after a reset condition, and then asserted high when the configuration sequence is complete.                                 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PENDING  | This bit is asserted when one of the CPSW_ST0, CPSW_ST1, CPSW_ST3 or CPSW_ST4 registers has been modified, but the change in state has not yet been implemented in the switch devices themselves by writing CPSW_PROG.                      
              |          | When PENDING bit values is:                                                                                                                                                                                                                 
              |          | 0: all CPSW_ST0/1/2/3 registers reflect the state of switch devices themselves.                                                                                                                                                             
              |          | 1: one or more CPSW_STATE registers has been modified, but the associated                                                                                                                                                                   
              |          | switch devices have not been programmed with the new settings.  This bit is                                                                                                                                                                 
              |          | mirrored in the STATUS register as CPSW_PENDING.                                                                                                                                                                                            
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | BUSY     | Asserted high from the instant the PROG bit is strobed until all the switch devices have settled. 0: Switches have settled.  1: Switch state is in the process of being updated.  This bit is mirrored in the STATUS register as CPSW_BUSY. 
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | PROG     | A write to this bit will cause the switch states to be updated. This is a self-clearing bit .                                                                                                                                               
        ------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_PREV0']='''

    0x0414:    CPSW_PREV0 - Switch state read back as a result of the last switch programming operation for CPSW_ST0 and CPSW_ST1 switches.

        This register contains the last state of the switches controlled by CPSW_ST0 and CPSW_ST1 following an updated of those switches.  Note that this is not necessarily the current state of those switches.  Instead, when a change is made to CPSW_ST0 and/or CPSW_ST1 and the CPSW_CSR PROG bit is written, the settings in CPSW_ST0 and CPSW_ST1 are shifted in to the SPI daisy chain switch device shift registers.  At the same time, the value that was in that shift register before the PROG operation is shifted out, back into the FPGA and stored in CPSW_PREV0 register.
        THIS REGISTER IS FOR DEBUG ONLY

        ------+----------------+-------------------------------------------------------------------
          Bit | Name           | Description                                                       
        ------+----------------+-------------------------------------------------------------------
           31 | 953KS          | Connect 953k ohm resistor to BD_CAL_HS.  (shift register bit 31)  
        ------+----------------+-------------------------------------------------------------------
           30 | 200KS          | Connect 200k ohm resistor to BD_CAL_HS.  (shift register bit 30)  
        ------+----------------+-------------------------------------------------------------------
           29 | 47K5S          | Connect 47.5k ohm resistor to BD_CAL_HS.  (shift register bit 29) 
        ------+----------------+-------------------------------------------------------------------
           28 | 10K2S          | Connect 10.2k ohm resistor to BD_CAL_HS.  (shift register bit 28) 
        ------+----------------+-------------------------------------------------------------------
           27 | 2K37S          | Connect 2.37k ohm resistor to BD_CAL_HS.  (shift register bit 27) 
        ------+----------------+-------------------------------------------------------------------
           26 | 499RS          | Connect 499 ohm resistor to BD_CAL_HS.  (shift register bit 26)   
        ------+----------------+-------------------------------------------------------------------
           25 | 100RS          | Connect 100 ohm resistor to BD_CAL_HS.  (shift register bit 25)   
        ------+----------------+-------------------------------------------------------------------
           24 | 24R9S          | Connect 24.9 ohm resistor to BD_CAL_HS.  (shift register bit 24)  
        ------+----------------+-------------------------------------------------------------------
           23 | 953KF          | Connect 953k ohm resistor to BD_CAL_HF.  (shift register bit 23)  
        ------+----------------+-------------------------------------------------------------------
           22 | 200KF          | Connect 200k ohm resistor to BD_CAL_HF.  (shift register bit 22)  
        ------+----------------+-------------------------------------------------------------------
           21 | 47K5F          | Connect 47.5k ohm resistor to BD_CAL_HF.  (shift register bit 21) 
        ------+----------------+-------------------------------------------------------------------
           20 | 10K2F          | Connect 10.2k ohm resistor to BD_CAL_HF.  (shift register bit 20) 
        ------+----------------+-------------------------------------------------------------------
           19 | 2K37F          | Connect 2.37k ohm resistor to BD_CAL_HF.  (shift register bit 19) 
        ------+----------------+-------------------------------------------------------------------
           18 | 499RF          | Connect 499 ohm resistor to BD_CAL_HF.  (shift register bit 18)   
        ------+----------------+-------------------------------------------------------------------
           17 | 100RF          | Connect 100 ohm resistor to BD_CAL_HF .  (shift register bit 17)  
        ------+----------------+-------------------------------------------------------------------
           16 | 24R9F          | Connect 24.9 ohm resistor to BD_CAL_HF.  (shift register bit 16)  
        ------+----------------+-------------------------------------------------------------------
           15 | GND_SENSE4     | Connect Cal sense seg 4 to BD_CAL_LS. (shift chain bit 15)        
        ------+----------------+-------------------------------------------------------------------
           14 | GND_SENSE3     | Connect Cal sense seg 3 to BD_CAL_LS. (shift chain bit 14)        
        ------+----------------+-------------------------------------------------------------------
           13 | GND_SENSE2     | Connect Cal sense seg 2 to BD_CAL_LS. (shift chain bit 13)        
        ------+----------------+-------------------------------------------------------------------
           12 | GND_SENSE1     | Connect Cal sense seg 1 to BD_CAL_LS. (shift chain bit 12)        
        ------+----------------+-------------------------------------------------------------------
           11 | CAL_SENSE4     | Connect Cal sense seg 4 to BD_CAL_HS. (shift chain bit 11)        
        ------+----------------+-------------------------------------------------------------------
           10 | CAL_SENSE3     | Connect Cal sense seg 3 to BD_CAL_HS. (shift chain bit 10)        
        ------+----------------+-------------------------------------------------------------------
           09 | CAL_SENSE2     | Connect Cal sense seg 2 to BD_CAL_HS. (shift chain bit 9)         
        ------+----------------+-------------------------------------------------------------------
           08 | CAL_SENSE1     | Connect Cal sense seg 1 to BD_CAL_HS. (shift chain bit 8)         
        ------+----------------+-------------------------------------------------------------------
           07 | BD_CAL_MON_REF | Connect BD_CAL_LS to CAL_MON_REF.                                 
              |                | (shift chain bit 7)                                               
        ------+----------------+-------------------------------------------------------------------
           06 | BD_CAL_MON     | Connect BD_CAL_HS to CAL_MON.  (shift chain bit 6)                
        ------+----------------+-------------------------------------------------------------------
           05 | CAL_HS_TIE     | Connect BD_CAL_HS to GS_tie point.  (shift chain bit 5)           
        ------+----------------+-------------------------------------------------------------------
           04 | CDAC_TIE       | Connect CalDac 100k resistor to GS_tie point. (shift chain bit 4) 
        ------+----------------+-------------------------------------------------------------------
           03 | GS4_TIE        | Connect DGS_seg4 to tie point.  (shift chain bit 3)               
        ------+----------------+-------------------------------------------------------------------
           02 | GS3_TIE        | Connect DGS_seg3 to tie point.  (shift chain bit 2)               
        ------+----------------+-------------------------------------------------------------------
           01 | GS2_TIE        | Connect DGS_seg2 to tie point.  (shift chain bit 1)               
        ------+----------------+-------------------------------------------------------------------
           00 | GS1_TIE        | Connect DGS_seg1 to tie point  (shift chain bit 0)                
        ------+----------------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_PREV1']='''

    0x0418:    CPSW_PREV1 - Switch state read back as a result of the last switch programming operation for CPSW_ST2 and CPSW_ST3 switches.

        This register contains the last state of the switches controlled by CPSW_ST3 and CPSW_ST4 following an updated of those switches.  Note that this is not necessarily the current state of those switches.  Instead, when a change is made to CPSW_ST2 and/or CPSW_ST3 and the CPSW_CSR PROG bit is written, the settings in CPSW_ST2 and CPSW_ST3 are shifted in to the SPI daisy chain switch device shift registers.  At the same time, the value that was in that shift register before the PROG operation is shifted out, back into the FPGA and stored in CPSW_PREV1.
        THIS REGISTER IS FOR DEBUG ONLY.

        ------+-----------+---------------------------------------------------------------
          Bit | Name      | Description                                                   
        ------+-----------+---------------------------------------------------------------
           23 | GND_LS    | Connect ground to BD_CAL_LS. (shift register bit 55)          
        ------+-----------+---------------------------------------------------------------
           22 | R_COM_LS  | Connect cal resistor common to BD_CAL_LS.                     
              |           | (shift register bit 54)                                       
        ------+-----------+---------------------------------------------------------------
           21 | CDAC_HS   | Connect  CDAC to BD_CAL_HS.  (shift register bit 53)          
        ------+-----------+---------------------------------------------------------------
           20 | CDAC_HR   | Sets CDAC to High Voltage Range.  (shift register bit 52)     
        ------+-----------+---------------------------------------------------------------
           19 | CX_51     | Unused  (shift register bit 51)                               
        ------+-----------+---------------------------------------------------------------
           18 | CX_50     | Unused  (shift register bit 50)                               
        ------+-----------+---------------------------------------------------------------
           17 | CX_49     | Unused  (shift register bit 49)                               
        ------+-----------+---------------------------------------------------------------
           16 | CX_48     | Unused  (shift register bit 48)                               
        ------+-----------+---------------------------------------------------------------
           15 | CDAC4_CF4 | Connect CDAC Seg4 Vout to Cal Force Seg4.                     
              |           | (shift register bit 47)                                       
        ------+-----------+---------------------------------------------------------------
           14 | CDAC3_CF3 | Connect CDAC Seg3 Vout to Cal Force Seg3.                     
              |           | (shift register bit 46)                                       
        ------+-----------+---------------------------------------------------------------
           13 | CDAC2_CF2 | Connect CDAC Seg2 Vout to Cal Force Seg2.                     
              |           | (shift register bit 45)                                       
        ------+-----------+---------------------------------------------------------------
           12 | CDAC1_CF1 | Connect CDAC Seg1 Vout to Cal Force Seg1.                     
              |           | (shift register bit 44)                                       
        ------+-----------+---------------------------------------------------------------
           11 | CDAC4_HS  | Connect CDAC Seg4 Vout to BD_CAL_HS. (shift register bit 43)  
        ------+-----------+---------------------------------------------------------------
           10 | CDAC3_HS  | Connect CDAC Seg3 Vout to BD_CAL_HS. (shift register bit 42)  
        ------+-----------+---------------------------------------------------------------
           09 | CDAC2_HS  | Connect CDAC Seg2 Vout to BD_CAL_HS. (shift register bit 41)  
        ------+-----------+---------------------------------------------------------------
           08 | CDAC1_HS  | Connect  CDAC Seg1 Vout to BD_CAL_HS. (shift register bit 40) 
        ------+-----------+---------------------------------------------------------------
           07 | CX_39     | Unused.  (shift register bit 39)                              
        ------+-----------+---------------------------------------------------------------
           06 | CX_38     | Unused.  (shift register bit 38)                              
        ------+-----------+---------------------------------------------------------------
           05 | K_F3      | Connect Seg4 CAL_FORCE to BD_CAL_HF.  (shift register bit 37) 
        ------+-----------+---------------------------------------------------------------
           04 | K_F2      | Connect Seg3 CAL_FORCE to BD_CAL_HF.  (shift register bit 36) 
        ------+-----------+---------------------------------------------------------------
           03 | K_F1      | Connect Seg2 CAL_FORCE to BD_CAL_HF.  (shift register bit 35) 
        ------+-----------+---------------------------------------------------------------
           02 | K_F0      | Connect Seg1 CAL_FORCE to BD_CAL_HF.  (shift register bit 34) 
        ------+-----------+---------------------------------------------------------------
           01 | R_2P5V    | Connect resistor common to 2.5V.  (shift register bit 33)     
        ------+-----------+---------------------------------------------------------------
           00 | R_0V      | Connect resistor common to 0V.  (shift register bit 32)       
        ------+-----------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_ST0']='''

    0x0404:    CPSW_ST0 - Switch state 0 (ADG5414 analog switches).

        This register is written with the next state for a subset of the Calibration/DCV switches.  Switch states are shifted serially via a 56-bit shift chain.  Note that the switch states written to this register will not actually be programmed into the instrument switches until the PROG bit in the CPSW_CSR register is written.
        56-bit Shift chain [15:0]:

        ------+-------------------+-------------------------------------------------------------------
          Bit | Name              | Description                                                       
        ------+-------------------+-------------------------------------------------------------------
           31 | GND_SENSE4_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           30 | GND_SENSE4        | Connect Cal sense seg 4 to BD_CAL_LS. (shift chain bit 15)        
        ------+-------------------+-------------------------------------------------------------------
           29 | GND_SENSE3_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           28 | GND_SENSE3        | Connect Cal sense seg 3 to BD_CAL_LS. (shift chain bit 14)        
        ------+-------------------+-------------------------------------------------------------------
           27 | GND_SENSE2_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           26 | GND_SENSE2        | Connect Cal sense seg 2 to BD_CAL_LS. (shift chain bit 13)        
        ------+-------------------+-------------------------------------------------------------------
           25 | GND_SENSE1_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           24 | GND_SENSE1        | Connect Cal sense seg 1 to BD_CAL_LS. (shift chain bit 12)        
        ------+-------------------+-------------------------------------------------------------------
           23 | CAL_SENSE4_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           22 | CAL_SENSE4        | Connect Cal sense seg 4 to BD_CAL_HS. (shift chain bit 11)        
        ------+-------------------+-------------------------------------------------------------------
           21 | CAL_SENSE3_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           20 | CAL_SENSE3        | Connect Cal sense seg 3 to BD_CAL_HS. (shift chain bit 10)        
        ------+-------------------+-------------------------------------------------------------------
           19 | CAL_SENSE2_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           18 | CAL_SENSE2        | Connect Cal sense seg 2 to BD_CAL_HS. (shift chain bit 9)         
        ------+-------------------+-------------------------------------------------------------------
           17 | CAL_SENSE1_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           16 | CAL_SENSE1        | Connect Cal sense seg 1 to BD_CAL_HS. (shift chain bit 8)         
        ------+-------------------+-------------------------------------------------------------------
           15 | BD_CAL_MON_REF_WE |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           14 | BD_CAL_MON_REF    | Connect BD_CAL_LS to CAL_MON_REF.                                 
              |                   | (shift chain bit 7)                                               
        ------+-------------------+-------------------------------------------------------------------
           13 | BD_CAL_MON_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           12 | BD_CAL_MON        | Connect BD_CAL_HS to CAL_MON.  (shift chain bit 6)                
        ------+-------------------+-------------------------------------------------------------------
           11 | CAL_HS_TIE_WE     |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           10 | CAL_HS_TIE        | Connect BD_CAL_HS to GS_tie point.  (shift chain bit 5)           
        ------+-------------------+-------------------------------------------------------------------
           09 | CDAC_TIE_WE       |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           08 | CDAC_TIE          | Connect CalDac 100k resistor to GS_tie point. (shift chain bit 4) 
        ------+-------------------+-------------------------------------------------------------------
           07 | GS4_TIE_WE        |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           06 | GS4_TIE           | Connect DGS_seg4 to tie point.  (shift chain bit 3)               
        ------+-------------------+-------------------------------------------------------------------
           05 | GS3_TIE_WE        |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           04 | GS3_TIE           | Connect DGS_seg3 to tie point.  (shift chain bit 2)               
        ------+-------------------+-------------------------------------------------------------------
           03 | GS2_TIE_WE        |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           02 | GS2_TIE           | Connect DGS_seg2 to tie point.  (shift chain bit 1)               
        ------+-------------------+-------------------------------------------------------------------
           01 | GS1_TIE_WE        |                                                                   
        ------+-------------------+-------------------------------------------------------------------
           00 | GS1_TIE           | Connect DGS_seg1 to tie point  (shift chain bit 0)                
        ------+-------------------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_ST1']='''

    0x0408:    CPSW_ST1 - Switch state 1 (ADG5414 switches)

        This register is written with the next state for a subset of the calibration switches.  Switch states are shifted serially via a 56-bit shift chain.  Note that the switch states written to this register will not actually be programmed into the instrument switches until the PROG bit in the CPSW_CSR register is written.
        56-bit Shift chain [31:16]:

        ------+----------+-------------------------------------------------------------------
          Bit | Name     | Description                                                       
        ------+----------+-------------------------------------------------------------------
           31 | 953KS_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           30 | 953KS    | Connect 953k ohm resistor to BD_CAL_HS.  (shift register bit 31)  
        ------+----------+-------------------------------------------------------------------
           29 | 200KS_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           28 | 200KS    | Connect 200k ohm resistor to BD_CAL_HS.  (shift register bit 30)  
        ------+----------+-------------------------------------------------------------------
           27 | 47K5S_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           26 | 47K5S    | Connect 47.5k ohm resistor to BD_CAL_HS.  (shift register bit 29) 
        ------+----------+-------------------------------------------------------------------
           25 | 10K2S_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           24 | 10K2S    | Connect 10.2k ohm resistor to BD_CAL_HS.  (shift register bit 28) 
        ------+----------+-------------------------------------------------------------------
           23 | 2K37S_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           22 | 2K37S    | Connect 2.37k ohm resistor to BD_CAL_HS.  (shift register bit 27) 
        ------+----------+-------------------------------------------------------------------
           21 | 499RS_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           20 | 499RS    | Connect 499 ohm resistor to BD_CAL_HS.  (shift register bit 26)   
        ------+----------+-------------------------------------------------------------------
           19 | 100RS_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           18 | 100RS    | Connect 100 ohm resistor to BD_CAL_HS.  (shift register bit 25)   
        ------+----------+-------------------------------------------------------------------
           17 | 24R9S_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           16 | 24R9S    | Connect 24.9 ohm resistor to BD_CAL_HS.  (shift register bit 24)  
        ------+----------+-------------------------------------------------------------------
           15 | 953KF_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           14 | 953KF    | Connect 953k ohm resistor to BD_CAL_HF.  (shift register bit 23)  
        ------+----------+-------------------------------------------------------------------
           13 | 200KF_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           12 | 200KF    | Connect 200k ohm resistor to BD_CAL_HF.  (shift register bit 22)  
        ------+----------+-------------------------------------------------------------------
           11 | 47K5F_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           10 | 47K5F    | Connect 47.5k ohm resistor to BD_CAL_HF.  (shift register bit 21) 
        ------+----------+-------------------------------------------------------------------
           09 | 10K2F_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           08 | 10K2F    | Connect 10.2k ohm resistor to BD_CAL_HF.  (shift register bit 20) 
        ------+----------+-------------------------------------------------------------------
           07 | 2K37F_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           06 | 2K37F    | Connect 2.37k ohm resistor to BD_CAL_HF.  (shift register bit 19) 
        ------+----------+-------------------------------------------------------------------
           05 | 499RF_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           04 | 499RF    | Connect 499 ohm resistor to BD_CAL_HF.  (shift register bit 18)   
        ------+----------+-------------------------------------------------------------------
           03 | 100RF_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           02 | 100RF    | Connect 100 ohm resistor to BD_CAL_HF .  (shift register bit 17)  
        ------+----------+-------------------------------------------------------------------
           01 | 24R9F_WE |                                                                   
        ------+----------+-------------------------------------------------------------------
           00 | 24R9F    | Connect 24.9 ohm resistor to BD_CAL_HF.  (shift register bit 16)  
        ------+----------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_ST2']='''

    0x040C:    CPSW_ST2 - Switch state 2 (ADG5414 switches)

        This register is written with the next state for a subset of the calibration switches.  Switch states are shifted serially via a 56-bit shift chain.  Note that the switch states written to this register will not actually be programmed into the instrument switches until the PROG bit in the CPSW_CSR register is written.
        56-bit Shift chain [47:32]:

        ------+--------------+---------------------------------------------------------------
          Bit | Name         | Description                                                   
        ------+--------------+---------------------------------------------------------------
           31 | CDAC4_CF4_WE |                                                               
        ------+--------------+---------------------------------------------------------------
           30 | CDAC4_CF4    | Connect CDAC Seg4 Vout to Cal Force Seg4.                     
              |              | (shift register bit 47)                                       
        ------+--------------+---------------------------------------------------------------
           29 | CDAC3_CF3_WE |                                                               
        ------+--------------+---------------------------------------------------------------
           28 | CDAC3_CF3    | Connect CDAC Seg3 Vout to Cal Force Seg3.                     
              |              | (shift register bit 46)                                       
        ------+--------------+---------------------------------------------------------------
           27 | CDAC2_CF2_WE |                                                               
        ------+--------------+---------------------------------------------------------------
           26 | CDAC2_CF2    | Connect CDAC Seg2 Vout to Cal Force Seg2.                     
              |              | (shift register bit 45)                                       
        ------+--------------+---------------------------------------------------------------
           25 | CDAC1_CF1_WE |                                                               
        ------+--------------+---------------------------------------------------------------
           24 | CDAC1_CF1    | Connect CDAC Seg1 Vout to Cal Force Seg1.                     
              |              | (shift register bit 44)                                       
        ------+--------------+---------------------------------------------------------------
           23 | CDAC4_HS_WE  |                                                               
        ------+--------------+---------------------------------------------------------------
           22 | CDAC4_HS     | Connect CDAC Seg4 Vout to BD_CAL_HS. (shift register bit 43)  
        ------+--------------+---------------------------------------------------------------
           21 | CDAC3_HS_WE  |                                                               
        ------+--------------+---------------------------------------------------------------
           20 | CDAC3_HS     | Connect CDAC Seg3 Vout to BD_CAL_HS. (shift register bit 42)  
        ------+--------------+---------------------------------------------------------------
           19 | CDAC2_HS_WE  |                                                               
        ------+--------------+---------------------------------------------------------------
           18 | CDAC2_HS     | Connect CDAC Seg2 Vout to BD_CAL_HS. (shift register bit 41)  
        ------+--------------+---------------------------------------------------------------
           17 | CDAC1_HS_WE  |                                                               
        ------+--------------+---------------------------------------------------------------
           16 | CDAC1_HS     | Connect  CDAC Seg1 Vout to BD_CAL_HS. (shift register bit 40) 
        ------+--------------+---------------------------------------------------------------
           15 | CX_39_WE     |                                                               
        ------+--------------+---------------------------------------------------------------
           14 | CX_39        | Unused.  (shift register bit 39)                              
        ------+--------------+---------------------------------------------------------------
           13 | CX_38_WE     |                                                               
        ------+--------------+---------------------------------------------------------------
           12 | CX_38        | Unused.  (shift register bit 38)                              
        ------+--------------+---------------------------------------------------------------
           11 | K_F3_WE      |                                                               
        ------+--------------+---------------------------------------------------------------
           10 | K_F3         | Connect Seg4 CAL_FORCE to BD_CAL_HF.  (shift register bit 37) 
        ------+--------------+---------------------------------------------------------------
           09 | K_F2_WE      |                                                               
        ------+--------------+---------------------------------------------------------------
           08 | K_F2         | Connect Seg3 CAL_FORCE to BD_CAL_HF.  (shift register bit 36) 
        ------+--------------+---------------------------------------------------------------
           07 | K_F1_WE      |                                                               
        ------+--------------+---------------------------------------------------------------
           06 | K_F1         | Connect Seg2 CAL_FORCE to BD_CAL_HF.  (shift register bit 35) 
        ------+--------------+---------------------------------------------------------------
           05 | K_F0_WE      |                                                               
        ------+--------------+---------------------------------------------------------------
           04 | K_F0         | Connect Seg1 CAL_FORCE to BD_CAL_HF.  (shift register bit 34) 
        ------+--------------+---------------------------------------------------------------
           03 | R_2P5V_WE    |                                                               
        ------+--------------+---------------------------------------------------------------
           02 | R_2P5V       | Connect resistor common to 2.5V.  (shift register bit 33)     
        ------+--------------+---------------------------------------------------------------
           01 | R_0V_WE      |                                                               
        ------+--------------+---------------------------------------------------------------
           00 | R_0V         | Connect resistor common to 0V.  (shift register bit 32)       
        ------+--------------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPSW_ST3']='''

    0x0410:    CPSW_ST3 - Switch state 3 (ADG1414 switches)

        This register is written with the next state for a subset of the calibration switches.  Switch states are shifted serially via a 56-bit shift chain.  Note that the switch states written to this register will not actually be programmed into the instrument switches until the PROG bit in the CPSW_CSR register is written.
        56-bit Shift chain [55:48]:

        ------+-------------+-----------------------------------------------------------
          Bit | Name        | Description                                               
        ------+-------------+-----------------------------------------------------------
           15 | GND_LS_WE   |                                                           
        ------+-------------+-----------------------------------------------------------
           14 | GND_LS      | Connect ground to BD_CAL_LS. (shift register bit 55)      
        ------+-------------+-----------------------------------------------------------
           13 | R_COM_LS_WE |                                                           
        ------+-------------+-----------------------------------------------------------
           12 | R_COM_LS    | Connect cal resistor common to BD_CAL_LS.                 
              |             | (shift register bit 54)                                   
        ------+-------------+-----------------------------------------------------------
           11 | CDAC_HS_WE  |                                                           
        ------+-------------+-----------------------------------------------------------
           10 | CDAC_HS     | Connect  CDAC to BD_CAL_HS.  (shift register bit 53)      
        ------+-------------+-----------------------------------------------------------
           09 | CDAC_HR_WE  |                                                           
        ------+-------------+-----------------------------------------------------------
           08 | CDAC_HR     | Sets CDAC to High Voltage Range.  (shift register bit 52) 
        ------+-------------+-----------------------------------------------------------
           07 | CX_51_WE    |                                                           
        ------+-------------+-----------------------------------------------------------
           06 | CX_51       | Unused  (shift register bit 51)                           
        ------+-------------+-----------------------------------------------------------
           05 | CX_50_WE    |                                                           
        ------+-------------+-----------------------------------------------------------
           04 | CX_50       | Unused  (shift register bit 50)                           
        ------+-------------+-----------------------------------------------------------
           03 | CX_49_WE    |                                                           
        ------+-------------+-----------------------------------------------------------
           02 | CX_49       | Unused  (shift register bit 49)                           
        ------+-------------+-----------------------------------------------------------
           01 | CX_48_WE    |                                                           
        ------+-------------+-----------------------------------------------------------
           00 | CX_48       | Unused  (shift register bit 48)                           
        ------+-------------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC0_LVL']='''

    0x0300:    DAC0_LVL - Set DAC0 output level. (LTC2756)

        Output level for DAC0.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                           
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | VAL   | Output Level setting for DAC0.  The DAC0_STIME BUSY bit is asserted from when this register is written until the DAC0 output settling time specification has elapsed. 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC0_READ']='''

    0x0308:    DAC0_READ - Contains the code data read back from the DAC0 every time DAC0_LVL is written.

        Note that DAC0 is interchangeable with CDAC used in the hardware schematics and elsewhere in this document.

        ------+-------+--------------------------------------------------------------------
          Bit | Name  | Description                                                        
        ------+-------+--------------------------------------------------------------------
        23:00 | VAL   | This is the last 24-bit data read back from DAC0.  FOR DEBUG ONLY. 
        ------+-------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC0_STIME']='''

    0x0304:    DAC0_STIME - Settling time for DAC

        Note that DAC is interchangeable with CDAC used in the hardware schematics and elsewhere in this document.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                           
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | BUSY  | Set to 1 when the DAC0_LVL register VAL field has been modified but DAC0 programming has not complete, or DAC0 output level has not settled.  This bit is mirrored in the STATUS register as DAC0_BUSY.  Any writes to this register while BUSY is 1 will be ignored. 
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | Settling time specification for DAC0 output level in units of 100MHz clock cycles.                                                                                                                                                                                    
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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

    0x0620:    DDRDAT - External Memory Measurement data read hydrant

        This is the data hydrant for reading and writing external DDR measurement data memory.  Each read or write operation advances the DDRDAT_P register pointer.  The value of the RDSIZE_ALT register VAL field determines how many 32-bit measurements are read back for each channel.  During a hydrant read operation, RDSIZE_ALT register VAL items of measurement data for channel 0 are read back followed by RDSIZE_ALT register VAL items of measurement data for channel 1, followed by RDSIZE_ALT register VAL items of measurement data for channel 2, and so on, across all available channels.  The number of channels available depends on the ADC_CFG register setting.
        Note, for details on the format of measurements in measurement memory and how these correlate to ADC channel input voltages, refer to the "Measurements" section in the main text of this document.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Read measurement and memory write hydrant data.  For read operations, this is the 27b per channel accumulated sample data (sign extended to 32b). 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDRDAT_P']='''

    0x0624:    DDRDAT_P - External memory DDRDAT hydrant pointer and number of measurement items to be read for each channel.

        DDRDAT_P is the pointer for the DDRDAT hydrant.  The RDSIZE_ALT register VAL field can be used to specify the number of 32-bit measurement items that are to be read back.  In 80/40-channel modes (set using the ADC_CFG register and reflected in the ADC_MODE register) DDR memory is organized with 128K (131,072) data items per channel.
        The RDSIZE_ALT register VAL field is relevant only for read operations.  It is ignored for write operations.  For a read operation, the RDSIZE_ALT register VAL field specifies the number of items read from a channels address space.  For example, if the RDSIZE_ALT register VAL field is set to 53 and ADR is written with 0, subsequent read operations would read 53 items from channel 0 (addresses 0  -  52) followed by 53 items for channel 1 (addresses 131,072   -  131,124, in 320-channel mode), followed by 53 items for channel 2 (addresses 262,144  -  262,196, in 320-channel mode), and so on, through all available channels.
        The RDSIZE_ALT register VAL field should not be set to form a value greater than 131,072 (ADC_MODE==0)  or 26144 (ADC_MODE==2).  The PDIG FPGA will not check for a valid value in the RDSIZE_ALT register VAL field and a value greater than that allowed will cause undefined behavior.  Any limit checking of the RDSIZE_ALT register VAL field is the responsibility of software.

        ------+-------+-------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                           
        ------+-------+-------------------------------------------------------------------------------------------------------
        31:00 | ADR   | Starting address for measurement data readback using the DDRDAT hydrant, or for writing from the CPU. 
        ------+-------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EFAILRTD']='''

    0x02F4:    EFAILRTD - Eent Fail bit round Trip delay

        This register provides a programmable delay which is the equivelant of the fail round trip and is used for delaying FAIL2 and FAIL3 to match
        externally generated fail paths. External path delays can be measured using the ERXLOG and ETXLOG difference in RTC value.

        ------+--------+-----------------------------------------------------------------------
          Bit | Name   | Description                                                           
        ------+--------+-----------------------------------------------------------------------
           03 | RTD_WE |                                                                       
        ------+--------+-----------------------------------------------------------------------
        02:00 | RTD    | Delay value with 10ns lsb. There is an offset of 140ns minimum delay. 
        ------+--------+----------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EFAILXP']='''

    0x02F0:    EFAILXP - Event Fail bit crosspoint

        This register provides a crosspoint to generate 4 different fail signals.
        e.g. FAIL0 = OR(FAIL0_MSK[3:0] AND SegFAIL[3:0] )
        The results of Fail0 and Fail1 are sent to the Event Switch. Fail2 and Fail3 are delayed by the equivelant of the fail round trip and returned
        to the segments. The fail returned to each segment is determined by the FAILn_MSK in which it participates.

        ------+--------------+-------------------------------------------------------------
          Bit | Name         | Description                                                 
        ------+--------------+-------------------------------------------------------------
           28 | FAIL3_MSK_WE |                                                             
        ------+--------------+-------------------------------------------------------------
        27:24 | FAIL3_MSK    | Mask for local Fail3 bit (seg4, seg3, seg2, seg1)           
        ------+--------------+-------------------------------------------------------------
           20 | FAIL2_MSK_WE |                                                             
        ------+--------------+-------------------------------------------------------------
        19:16 | FAIL2_MSK    | Mask for local Fail2 bit (seg4, seg3, seg2, seg1)           
        ------+--------------+-------------------------------------------------------------
           12 | FAIL1_MSK_WE |                                                             
        ------+--------------+-------------------------------------------------------------
        11:08 | FAIL1_MSK    | Mask for Fail1 bit to Event Switch (seg4, seg3, seg2, seg1) 
        ------+--------------+-------------------------------------------------------------
           04 | FAIL0_MSK_WE |                                                             
        ------+--------------+-------------------------------------------------------------
        03:00 | FAIL0_MSK    | Mask for Fail0 bit to Event Switch (seg4, seg3, seg2, seg1) 
        ------+--------------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ELOGTRG']='''

    0x0228:    ELOGTRG - Event Log trigger control


        ------+----------+--------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
           25 | SHRD_WE  |                                                                                                  
        ------+----------+--------------------------------------------------------------------------------------------------
           24 | SHRD     | Debug mode to replace the EV field of the write data to the ETXLOG with the shared id            
              |          | frame and done events                                                                            
        ------+----------+--------------------------------------------------------------------------------------------------
           23 | TRG      | : Trigger  occurred, hold off satisfied, cleared by EN rising edge                               
        ------+----------+--------------------------------------------------------------------------------------------------
           22 | TRGT_WE  | WE [21:20]                                                                                       
        ------+----------+--------------------------------------------------------------------------------------------------
           21 | TRGT_EN  | Trigger on slot event                                                                            
        ------+----------+--------------------------------------------------------------------------------------------------
           20 | TRGR_EN  | Trigger on slot fail                                                                             
        ------+----------+--------------------------------------------------------------------------------------------------
           19 | NOP_WE   |                                                                                                  
        ------+----------+--------------------------------------------------------------------------------------------------
           18 | NOP      | Allow NOP commands to cause write to log                                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           17 | CRC      | Allow CRC commands to cause write to log                                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           16 | CP_SZ_WE |                                                                                                  
        ------+----------+--------------------------------------------------------------------------------------------------
        13:05 | CP_SZ    | The number of entries to capture after the trigger, not including the capture completion         
              |          | stamp which is always written regardless of this registers setting. A zero will only capture the 
              |          | completion stamp, a 255 will capture 255 entries plus the completion stamp                       
        ------+----------+--------------------------------------------------------------------------------------------------
           04 | SEL_WE   | WE [3:2]                                                                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           03 | GBL      | Determines whether the local trigger is also a global trigger source. Set to 1 to pass the       
              |          | local trigger to the global trigger bus, where it is ORed with global triggers from other        
              |          | segments, ipp and opa modules.                                                                   
        ------+----------+--------------------------------------------------------------------------------------------------
           02 | SEL      | Determines whether trigger source is global or local. Set to 0 to trigger from the local         
              |          | trigger logic or 1 to trigger from the global trigger source.                                    
        ------+----------+--------------------------------------------------------------------------------------------------
           01 | EN_WE    | WE [0]                                                                                           
        ------+----------+--------------------------------------------------------------------------------------------------
           00 | EN       | This will cause the log to start capturing, and also listen for a trigger. Once the trigger      
              |          | condition is met and the requested number of entries has been captured, this bit will be         
              |          | cleared. If SW clears this bit from a one to a zero, it will cause a single completion log entry 
              |          | to stamp the last capture point. Reset value is one, enabled                                     
              |          | A live version is read back which is delayed from the cpu write by clock resync. A write         
              |          | followed by read will not return expected data.                                                  
        ------+----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ELTRG_HO']='''

    0x0230:    ELTRG_HO - Event Log Trigger hold off value


        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        31:16 | TCTR  | Number triggers that occurred                                                        
        ------+-------+--------------------------------------------------------------------------------------
        15:00 | TVAL  | Wait for this number of trigger occurrences before creating final trigger to log ram 
        ------+-------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EMSYNC_OP']='''

    0x0208:    EMSYNC_OP - Master Sync pulse Operation

        Direct control of MSYNC operation target.

        ------+--------+--------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                      
        ------+--------+--------------------------------------------------------------------------------------------------
           28 | LMSYNC | Generate local msync, to be used with FFRST                                                      
        ------+--------+--------------------------------------------------------------------------------------------------
        27:16 | LAST   | After MSYNCOP register is set by local write or cpu event opcode, this field records the         
              |        | value when the MSYNC signal is received. It provides a history of the last MSYNC target. It is   
              |        | cleared when DAT is loaded or by cpu event opcode.                                               
        ------+--------+--------------------------------------------------------------------------------------------------
           12 | DAT_WE |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
        11:00 | DAT    | Target for MSYNC operation, direct access. Normally done through OPC_CSR, which ensures all      
              |        | slots receive same value at the same time. Each of the 12 bits selects a target for the MSYNC as 
              |        | shown below. Bits 7:0 of the field are the same as opcode version. This direct access only       
              |        | affects evsw all participating targets must be updated before issuing msync.                     
              |        | 11: IMA FFRST set to align IMA link data fifos                                                   
              |        | 10: IMA LDEN reset to align event phase                                                          
              |        | 7: FFRST fifo reset for Segbus Event interface (use with LMSYNC)                                 
              |        | 2: For debug of Moon alignment / Moon counter reset                                              
              |        | 1: ERTC reset the event link RTC, which uses the clkref_50 as basis                              
              |        | 0: RTC reset in the instrument CPI which uses the clk100 as basis                                
              |        | All others reserved.                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERTC']='''

    0x0270:    ERTC - Readback of Event Run Time Counter


        ------+-------+----------------------------------------------------------------
          Bit | Name  | Description                                                    
        ------+-------+----------------------------------------------------------------
        25:00 | DAT   | Event Run Time Counter as recorded in etxlog, erxlog. lsb 10ns 
        ------+-------+---------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERXLOG']='''

    0x0238:    ERXLOG - Event Receiver Log Ram

        Slave Event log ram hydrant written to when data field is non zero after ERXLOGFTR is applied.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        31:00 | DAT   | ADR[1:0]==0                                      
              |       | Dat[20] : RXERR                                  
              |       | Dat [19:14]: Fail [5:0]                          
              |       | Dat[13:12] evopc phase                           
              |       | Dat[11:8]  evopc value                           
              |       | Dat[7:0] user events from evsw slot link inputs. 
              |       | ADR=[1:0]==1                                     
              |       | Dat[31] Last entry of requested Capture size     
              |       | Dat[25:0] ERTC timestamp with 10ns LSB           
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERXLOGFTR']='''

    0x0240:    ERXLOGFTR - Event RX Log Ram write filter

        This register matches the ERXLOG. This filter provides 1 bit for each write data[31:0] signal in the log except ERTC.

        ------+-------+-----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                       
        ------+-------+-----------------------------------------------------------------------------------
        20:00 | DAT   | Matches log data description                                                      
              |       | Except NOP  and CRC opcodes do not create write enables unless enabled in ELOGTRG 
        ------+-------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERXLOG_P']='''

    0x023C:    ERXLOG_P - Event RX Log Ram pointer

        The ERXLOG is accessed as 512 words x 64bits.

        ------+---------+--------------------------------------------------------------------
          Bit | Name    | Description                                                        
        ------+---------+--------------------------------------------------------------------
           31 | WADR_WE |                                                                    
        ------+---------+--------------------------------------------------------------------
        24:16 | WADR    | Last address written, note this is entry number not 32 bit words   
        ------+---------+--------------------------------------------------------------------
           15 | ADR_WE  |                                                                    
        ------+---------+--------------------------------------------------------------------
        09:00 | ADR     | Log ram hydrant pointer. Log has 512 entries and 2 words per entry 
        ------+---------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERXLTMSK']='''

    0x0248:    ERXLTMSK - Event RX Log Ram trigger mask

        This register matches the ERXLOG. This mask provides 1 bit for each write data[31:0] signal in the log except ERTC, and is the mask for
        generating a log trigger signal using ERXLTRG.

        ------+-------+------------------------------
          Bit | Name  | Description                  
        ------+-------+------------------------------
        20:00 | DAT   | Matches log data description 
              |       | Except ERTC                  
        ------+-------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['ERXLTRG']='''

    0x0244:    ERXLTRG - Event RX Log Ram trigger on value

        This register matches the ERXLOG. This filter provides 1 bit for each write data[31:0] signal in the log except ERTC, if this value and
        ERXLTMSK match log data and ERXLTMSK a trigger signal is generated.

        ------+-------+------------------------------
          Bit | Name  | Description                  
        ------+-------+------------------------------
        20:00 | DAT   | Matches log data description 
              |       | Except ERTC                  
        ------+-------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['ERX_CSR']='''

    0x0204:    ERX_CSR - Event Receiver control

        Slot receiver data alignment state machine.

        ------+----------+------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                    
        ------+----------+------------------------------------------------------------------------------------------------
        31:26 | RXD      | Data at the output of the DDR receiver deserialiser                                            
        ------+----------+------------------------------------------------------------------------------------------------
           25 | LP_WE    |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           24 | LP       | Loop TX data on to RX data                                                                     
        ------+----------+------------------------------------------------------------------------------------------------
           23 | RPHS_WE  |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
        22:21 | RPHS     | Event rx fifo read pointer phase at reset during link alignment.                               
        ------+----------+------------------------------------------------------------------------------------------------
        20:16 | SM       | Data alignment state machine value see rtl code for definitions                                
        ------+----------+------------------------------------------------------------------------------------------------
           15 | PLLEN_WE |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           14 | PLLEN    | Enable RX PLL. This powers up to 0 to hold the RX PLL in reset. It should be written to 1      
              |          | only after the Event Switch fpga on the THCTL is programmed. The effect of incorrect operation 
              |          | is the ALCK bit stuck high and failure to align to the incoming event data and clock from the  
              |          | event switch.                                                                                  
        ------+----------+------------------------------------------------------------------------------------------------
           13 | EN_WE    |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           12 | EN       | Enable event signal path to functional logic. Set to 0 when modifying setup to prevent         
              |          | unwanted triggers.                                                                             
        ------+----------+------------------------------------------------------------------------------------------------
           11 | CHKR_WE  | WE [10:8]                                                                                      
        ------+----------+------------------------------------------------------------------------------------------------
           10 | CHKR_SOE | Stop on error, when error counter reaches srx_soc values freeze the error checker              
              |          | registers                                                                                      
        ------+----------+------------------------------------------------------------------------------------------------
        09:08 | CHKR     | 0: no checkers                                                                                 
              |          | 1: enable crc checker                                                                          
              |          | 2: enable prbs checker for 50ms                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           07 | CHKERR   | 1 indicates error occurred in checker, write 1 also clears ERX_ECTR                            
        ------+----------+------------------------------------------------------------------------------------------------
           06 | APEND    | 1 indicates slot link alignment pending                                                        
        ------+----------+------------------------------------------------------------------------------------------------
           05 | ABUSY    | 1 indicates slot link alignment in progress, write 1 to start alignment process, cleared       
              |          | to 0 when completed                                                                            
        ------+----------+------------------------------------------------------------------------------------------------
           04 | ADONE    | 1 indicates slot link alignment completed                                                      
        ------+----------+------------------------------------------------------------------------------------------------
           03 | AULCK    | Indicates pll went unlocked on event clock from evsw. Writing 1 will clear this bit.           
        ------+----------+------------------------------------------------------------------------------------------------
           02 | ALCK     | Indicates pll locked on event clock from evsw. Writing 1 will force a pll reset and            
              |          | trigger realignment, for debug only.                                                           
        ------+----------+------------------------------------------------------------------------------------------------
           01 | AERR     | Indicates errors detected in slot link alignment                                               
        ------+----------+------------------------------------------------------------------------------------------------
           00 | LNKERR   | 1 indicates errors detected on slot link.                                                      
        ------+----------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['ERX_ECTR']='''

    0x0210:    ERX_ECTR - Event Receiver Error Counter


        ------+-------+----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                      
        ------+-------+----------------------------------------------------------------------------------
           10 | OVF   | 1: indicates greater than 1023 errors detected.                                  
        ------+-------+----------------------------------------------------------------------------------
        09:00 | DAT   | Indicates the number of errors detected. This counter is reset by write 1 to the 
              |       | srx_csr_chkerr                                                                   
        ------+-------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERX_EDAT']='''

    0x0214:    ERX_EDAT - Event Receiver Error Data


        ------+-------+---------------------------------------------------------------------------
          Bit | Name  | Description                                                               
        ------+-------+---------------------------------------------------------------------------
        29:12 | EXP   | This is the value of the PRBS or CRC field expected by local calculation. 
        ------+-------+---------------------------------------------------------------------------
        07:00 | ACT   | This is the value of the PRBS or CRC field received from the link.        
        ------+-------+--------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ERX_SOC']='''

    0x020C:    ERX_SOC - Event Receiver stop on error count


        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        09:00 | DAT   | This value represents the number of errors detected before the RX checker circuit freezes 
              |       | and provides expected and actual data in srx_err_dat                                      
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETFRCERR']='''

    0x0220:    ETFRCERR - Event Transmit PRBS value for error injection


        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        17:00 | DAT   | Value for the  PRBS generator at which the output will XOR'ed with the slt_test_frc_xor 
              |       | register before use in the TX to force an error.                                        
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETFRCXOR']='''

    0x0224:    ETFRCXOR - Event Transmit PRBS XOR field


        ------+-------+---------------------------------------------------------------------------
          Bit | Name  | Description                                                               
        ------+-------+---------------------------------------------------------------------------
        17:00 | DAT   | Field applied to PRBS data when forcing error. Set to 0 for no bit errors 
        ------+-------+--------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETPRBS']='''

    0x021C:    ETPRBS - Event Transmit PRBS start value


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        17:00 | PAT   | Starting value for the  PRBS generator. Note this register is the PRBS generator and so it 
              |       | will change value when the generator runs                                                  
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETST_CSR']='''

    0x0218:    ETST_CSR - Event TX/RX test control


        ------+------------+---------------------------------------------------------------------------------
          Bit | Name       | Description                                                                     
        ------+------------+---------------------------------------------------------------------------------
           03 | FRC_ERR_WE |                                                                                 
        ------+------------+---------------------------------------------------------------------------------
           02 | FRC_ERR    | Force the PRBS generator to create an error at code STFRCERR with a Xor mask of 
              |            | STFRCXOR                                                                        
        ------+------------+---------------------------------------------------------------------------------
           01 | START_WE   |                                                                                 
        ------+------------+---------------------------------------------------------------------------------
           00 | START      | Run the PRBS generator                                                          
        ------+------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETXLOG']='''

    0x0250:    ETXLOG - Event Transmitter Log Ram

        Slave Event log ram hydrant written to when data field is non zero after ETXLOGFTR is applied.
        ELOGTRG.SHRD field can be set to debug frame and done events generated by each segment, replacing the 8 user events in the log.

        ------+-------+----------------------------------------------------------------
          Bit | Name  | Description                                                    
        ------+-------+----------------------------------------------------------------
        31:00 | DAT   | ADR[1:0]==0                                                    
              |       | Dat [19:14]: Fail [5:0]                                        
              |       | Dat[13:12] evopc type 0: opc 1: oper[7:4] 2: oper[3:0]         
              |       | Dat[11:8]  evopc op code value                                 
              |       | Dat[7:0] user events to evsw slot link outputs.                
              |       | Dat[7:0]: SHRD {done 3:0, frame 3:0} fevents from each segment 
              |       | ADR=[1:0]==1                                                   
              |       | Dat[31] Last entry of requested Capture size                   
              |       | Dat[25:0] ERTC timestamp with 10ns LSB                         
        ------+-------+---------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETXLOGFTR']='''

    0x0258:    ETXLOGFTR - Event TX Log Ram write filter

        This register matches the ETXLOG. This filter provides 1 bit for each write data[31:0] signal in the log except ERTC.

        ------+-------+--------------------------------------------------------
          Bit | Name  | Description                                            
        ------+-------+--------------------------------------------------------
        19:00 | DAT   | Matches log data description                           
              |       | Except NOP and CRC opcodes do not create write enables 
        ------+-------+-------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETXLOG_P']='''

    0x0254:    ETXLOG_P - Event TX Log Ram pointer

        The SLOG is accessed as 512 words x 64bits.

        ------+---------+--------------------------------------------------------------------
          Bit | Name    | Description                                                        
        ------+---------+--------------------------------------------------------------------
           31 | WADR_WE |                                                                    
        ------+---------+--------------------------------------------------------------------
        24:16 | WADR    | Last address written, note this is entry number and not 32bit word 
        ------+---------+--------------------------------------------------------------------
           15 | ADR_WE  |                                                                    
        ------+---------+--------------------------------------------------------------------
        09:00 | ADR     | Log ram hydrant pointer. Log has 512 entries and 2 words per entry 
        ------+---------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ETXLTMSK']='''

    0x0260:    ETXLTMSK - Event TX Log Ram trigger mask

        This register matches the ETXLOG. This mask provides 1 bit for each write data[31:0] signal in the log except ERTC, and is the mask for
        generating a log trigger signal using ETXLTRG.

        ------+-------+------------------------------
          Bit | Name  | Description                  
        ------+-------+------------------------------
        19:00 | DAT   | Matches log data description 
              |       | Except ERTC                  
        ------+-------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['ETXLTRG']='''

    0x025C:    ETXLTRG - Event TX Log Ram trigger on value

        This register matches the ETXLOG. This filter provides 1 bit for each write data[31:0] signal in the log except ERTC, if this value and
        ETXLTMSK match log data and ETXLTMSK a trigger signal is generated.

        ------+-------+------------------------------
          Bit | Name  | Description                  
        ------+-------+------------------------------
        19:00 | DAT   | Matches log data description 
              |       | Except ERTC                  
        ------+-------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['ETX_CSR']='''

    0x0200:    ETX_CSR - Event transmitter control


        ------+----------+----------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                            
        ------+----------+----------------------------------------------------------------------------------------
           30 | FDAT_WE  |                                                                                        
        ------+----------+----------------------------------------------------------------------------------------
        29:24 | FDAT     | Force data to transmit on link. Must select fdat in _src field to apply this data.     
        ------+----------+----------------------------------------------------------------------------------------
           08 | FLDBG_WE |                                                                                        
        ------+----------+----------------------------------------------------------------------------------------
        07:06 | FLDBG    | Fail path debug, A 1 on the data bit will generate a single cycle fail bit to the evsw 
        ------+----------+----------------------------------------------------------------------------------------
           05 | TXI_WE   |                                                                                        
        ------+----------+----------------------------------------------------------------------------------------
           04 | TXI      | Invert transmit data polarity, required for first THCTL card                           
        ------+----------+----------------------------------------------------------------------------------------
           03 | PLLCK    | TX pll clkref_100 is locked for normal operation. Wirite 1 for debug only to reset the 
              |          | pll                                                                                    
        ------+----------+----------------------------------------------------------------------------------------
           02 | SRC_WE   |                                                                                        
        ------+----------+----------------------------------------------------------------------------------------
        01:00 | SRC      | 0: normal                                                                              
              |          | 1: alignment data                                                                      
              |          | 2: prbs                                                                                
              |          | 3: force fdat                                                                          
        ------+----------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV1DBG']='''

    0x0264:    EV1DBG - Event Interface for Segment 1 Debug


        ------+---------+-----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                   
        ------+---------+-----------------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a one to force the slave event rx alignment based on event(1)        
              |         | that should be sent after this enable is set. Reads back 1 until event is detected. Note that 
              |         | ERX_CSR_EN field must be set to allow events into the slave event module from the slot rx     
              |         | module.                                                                                       
        ------+---------+-----------------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                                    
        ------+---------+-----------------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the the 6 ddr data bits to slave                                             
        ------+---------+-----------------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                            
              |         | If !FRC then read of 6 bits of ddr data from slave                                            
        ------+---------+-----------------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                       
        ------+---------+-----------------------------------------------------------------------------------------------
        19:16 | OPC     | Readback of the last Opcode event received from the CPIn, fast rate only                      
        ------+---------+-----------------------------------------------------------------------------------------------
        15:08 | OPR     | Readback of the last Opcode event operand received from the CPIn, fast rate only              
        ------+---------+-----------------------------------------------------------------------------------------------
        07:00 | EV      | Readback of the user events received from CPIn                                                
        ------+---------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV1FRMCTR']='''

    0x027C:    EV1FRMCTR - Frame Event Counter for segment 1 slave

        The FRAME events generated by the slave fpga on segment 1 are counted in this register. The counter is reset by STARTPAT and RESUME events
        received from the Event Switch which are forwarded to the slave. Those which do not match the ID of the slave are discarded. The counter is
        incremented each time the slave sends a Frame Event to the CPI. The counter wraps at maximum.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        15:00 | DAT   | Frame event count from slave segement 1 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV2DBG']='''

    0x0268:    EV2DBG - Event Interface for Segment 2 Debug


        ------+---------+-----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                   
        ------+---------+-----------------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a one to force the slave event rx alignment based on event(1)        
              |         | that should be sent after this enable is set. Reads back 1 until event is detected. Note that 
              |         | ERX_CSR_EN field must be set to allow events into the slave event module from the slot rx     
              |         | module.                                                                                       
        ------+---------+-----------------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                                    
        ------+---------+-----------------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the the 6 ddr data bits to slave                                             
        ------+---------+-----------------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                            
              |         | If !FRC then read of 6 bits of ddr data from slave                                            
        ------+---------+-----------------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                       
        ------+---------+-----------------------------------------------------------------------------------------------
        19:16 | OPC     | Readback of the last Opcode event received from the CPIn, fast rate only                      
        ------+---------+-----------------------------------------------------------------------------------------------
        15:08 | OPR     | Readback of the last Opcode event operand received from the CPIn, fast rate only              
        ------+---------+-----------------------------------------------------------------------------------------------
        07:00 | EV      | Readback of the user events received from CPIn                                                
        ------+---------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV2FRMCTR']='''

    0x0280:    EV2FRMCTR - Frame Event Counter for segment 2 slave

        The FRAME events generated by the slave fpga on segment 2 are counted in this register. The counter is reset by STARTPAT and RESUME events
        received from the Event Switch which are forwarded to the slave. Those which do not match the ID of the slave are discarded. The counter is
        incremented each time the slave sends a Frame Event to the CPI. The counter wraps at maximum.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        15:00 | DAT   | Frame event count from slave segement 2 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV3DBG']='''

    0x02F8:    EV3DBG - Event Interface for Segment 3 Debug


        ------+---------+-----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                   
        ------+---------+-----------------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a one to force the slave event rx alignment based on event(1)        
              |         | that should be sent after this enable is set. Reads back 1 until event is detected. Note that 
              |         | ERX_CSR_EN field must be set to allow events into the slave event module from the slot rx     
              |         | module.                                                                                       
        ------+---------+-----------------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                                    
        ------+---------+-----------------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the the 6 ddr data bits to slave                                             
        ------+---------+-----------------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                            
              |         | If !FRC then read of 6 bits of ddr data from slave                                            
        ------+---------+-----------------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                       
        ------+---------+-----------------------------------------------------------------------------------------------
        19:16 | OPC     | Readback of the last Opcode event received from the CPIn, fast rate only                      
        ------+---------+-----------------------------------------------------------------------------------------------
        15:08 | OPR     | Readback of the last Opcode event operand received from the CPIn, fast rate only              
        ------+---------+-----------------------------------------------------------------------------------------------
        07:00 | EV      | Readback of the user events received from CPIn                                                
        ------+---------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV3FRMCTR']='''

    0x02E8:    EV3FRMCTR - Frame Event Counter for segment 3 slave

        The FRAME events generated by the slave fpga on segment 3 are counted in this register. The counter is reset by STARTPAT and RESUME events
        received from the Event Switch which are forwarded to the slave. Those which do not match the ID of the slave are discarded. The counter is
        incremented each time the slave sends a Frame Event to the CPI. The counter wraps at maximum.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        15:00 | DAT   | Frame event count from slave segement 3 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV4DBG']='''

    0x02FC:    EV4DBG - Event Interface for Segment 4 Debug


        ------+---------+-----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                   
        ------+---------+-----------------------------------------------------------------------------------------------
           31 | ALGN_EN | Alignment enable - write a one to force the slave event rx alignment based on event(1)        
              |         | that should be sent after this enable is set. Reads back 1 until event is detected. Note that 
              |         | ERX_CSR_EN field must be set to allow events into the slave event module from the slot rx     
              |         | module.                                                                                       
        ------+---------+-----------------------------------------------------------------------------------------------
           30 | FRC_WE  | WE [29:23]                                                                                    
        ------+---------+-----------------------------------------------------------------------------------------------
           29 | FRC     | Force data on to the the 6 ddr data bits to slave                                             
        ------+---------+-----------------------------------------------------------------------------------------------
        28:23 | XDAT    | If FRC then read/write 6 bits of ddr data to slave                                            
              |         | If !FRC then read of 6 bits of ddr data from slave                                            
        ------+---------+-----------------------------------------------------------------------------------------------
        21:20 | FAIL    | Readback of the last Fail events received from the CPIn, fast rate only                       
        ------+---------+-----------------------------------------------------------------------------------------------
        19:16 | OPC     | Readback of the last Opcode event received from the CPIn, fast rate only                      
        ------+---------+-----------------------------------------------------------------------------------------------
        15:08 | OPR     | Readback of the last Opcode event operand received from the CPIn, fast rate only              
        ------+---------+-----------------------------------------------------------------------------------------------
        07:00 | EV      | Readback of the user events received from CPIn                                                
        ------+---------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EV4FRMCTR']='''

    0x02EC:    EV4FRMCTR - Frame Event Counter for segment 4 slave

        The FRAME events generated by the slave fpga on segment 4 are counted in this register. The counter is reset by STARTPAT and RESUME events
        received from the Event Switch which are forwarded to the slave. Those which do not match the ID of the slave are discarded. The counter is
        incremented each time the slave sends a Frame Event to the CPI. The counter wraps at maximum.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        15:00 | DAT   | Frame event count from slave segement 4 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVDONE_DBG']='''

    0x0278:    EVDONE_DBG - Readback of the segment shared done flags

        The EVMAP register in each segment has a SHRID field to indicate that multiple segments are using the same Done ID value. This requires the
        cpi to set a flag upon a receipt of the Done event from the slave. When all the required events are received the Done event is sent to from
        the cpi to the event switch.and these flags are cleared. This register provides readback of the current state of the flags per shared ID.

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        31:28 | ISD4  | Done flag status for shared ID 4                           
        ------+-------+------------------------------------------------------------
        27:24 | ISD3  | Done flag status for shared ID 3                           
        ------+-------+------------------------------------------------------------
        23:20 | ISD2  | Done flag status for shared ID 2                           
        ------+-------+------------------------------------------------------------
        19:16 | ISD1  | :Done flag status for shared ID 1                          
              |       | Bit 3: Done flag received from seg 4 slave, waitng for all 
              |       | Bit 2: Done flag received from seg 3 slave, waitng for all 
              |       | Bit 1: Done flag received from seg 2 slave, waitng for all 
              |       | Bit 0: Done flag received from seg 1 slave, waitng for all 
        ------+-------+------------------------------------------------------------
        15:12 | ID4   | Done flag participation mask for shared ID 4               
        ------+-------+------------------------------------------------------------
        11:08 | ID3   | Done flag participation mask for shared ID 3               
        ------+-------+------------------------------------------------------------
        07:04 | ID2   | Done flag participation mask for shared ID 2               
        ------+-------+------------------------------------------------------------
        03:00 | ID1   | :Done flag participation mask for shared ID 1              
              |       | Bit 3: Done flag expected from seg 4 slave, waitng for all 
              |       | Bit 2: Done flag expected from seg 3 slave, waitng for all 
              |       | Bit 1: Done flag expected from seg 2 slave, waitng for all 
              |       | Bit 0: Done flag expected from seg 1 slave, waitng for all 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['EVFRM_DBG']='''

    0x0274:    EVFRM_DBG - Readback of the segment shared frame flags

        The EVMAP register in each segment has a SHRID field to indicate that multiple segments are using the same Frame ID value. This requires the
        cpi to set a flag upon a receipt of the frame event from the slave. When all the required events are received, the Frame event is sent to from
        the cpi to the event switch.and these flags are cleared. The flags are also cleared by the segment recognizing its own Pat_Start or Resume
        event. This register provides readback of the current state of the flags per shared ID.

        ------+-------+--------------------------------------------------------------
          Bit | Name  | Description                                                  
        ------+-------+--------------------------------------------------------------
        31:28 | ISF4  | Frame flag status for shared ID 4                            
        ------+-------+--------------------------------------------------------------
        27:24 | ISF3  | Frame flag status for shared ID 3                            
        ------+-------+--------------------------------------------------------------
        23:20 | ISF2  | Frame flag status for shared ID 2                            
        ------+-------+--------------------------------------------------------------
        19:16 | ISF1  | :Frame flag status for shared ID 1                           
              |       | Bit 19: Frame flag received from seg 4 slave, waitng for all 
              |       | Bit 18: Frame flag received from seg 3 slave, waitng for all 
              |       | Bit 17: Frame flag received from seg 2 slave, waitng for all 
              |       | Bit 16: Frame flag received from seg 1 slave, waitng for all 
        ------+-------+--------------------------------------------------------------
        15:12 | ID4   | Frame flag participation mask for shared ID 4                
        ------+-------+--------------------------------------------------------------
        11:08 | ID3   | Frame flag participation mask for shared ID 3                
        ------+-------+--------------------------------------------------------------
        07:04 | ID2   | Frame flag participation mask for shared ID 2                
        ------+-------+--------------------------------------------------------------
        03:00 | ID1   | :Frame flag participation mask for shared ID 1               
              |       | Bit 3: Frame flag expected from seg 4 slave                  
              |       | Bit 2: Frame flag expected from seg 3 slave                  
              |       | Bit 1: Frame flag expected from seg 2 slave                  
              |       | Bit 0: Frame flag expected from seg 1 slave                  
        ------+-------+-------------------------------------------------------------- 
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
registry['help']['reg']['GLBPWRSEG1']='''

    0x0510:    GLBPWRSEG1 - Global Switch control (SEG1 only)


        ------+------------------+---------------------------------------------------------------------
          Bit | Name             | Description                                                         
        ------+------------------+---------------------------------------------------------------------
           08 | K_OS_WE          |                                                                     
        ------+------------------+---------------------------------------------------------------------
        07:04 | K_OS             | Spare                                                               
        ------+------------------+---------------------------------------------------------------------
           03 | MODE_CHANGE_WE   |                                                                     
        ------+------------------+---------------------------------------------------------------------
           02 | MODE_CHANGE      | Informs Power Monitor that a range change is coming or in progress. 
        ------+------------------+---------------------------------------------------------------------
           01 | 25V_RANGE_ENA_WE |                                                                     
        ------+------------------+---------------------------------------------------------------------
           00 | 25V_RANGE_ENA    | Set board power supplies to 0V to 25V range.                        
        ------+------------------+--------------------------------------------------------------------- 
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
registry['help']['reg']['IPP_LOG_CMP0']='''

    0x0308:    IPP_LOG_CMP0 - IPP TLP Log Trigger Compare DW0 (SegZero only)

        This register works in conjunction with IPP_LOG_CSR and IPP_LOG_MSK0 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW0.  For both MRx and CplD packets, this is:               
              |       | {0b, Fmt[1:0], Type[4:0], 0b, TC[2:0], 0000b, TD, EP, Attribute[1:0], 00b, length[9:0]}. 
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_CMP1']='''

    0x030C:    IPP_LOG_CMP1 - IPP TLP Log Trigger Compare DW1 (SegZero only)

        This register works in conjunction with IPP_LOG_CSR and IPP_LOG_MSK1 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW1:                                                        
              |       | For MRx packets: {Requester ID[15:0], Tag[7:0], Last DW Byte Enables[3:0], First DW Byte 
              |       | Enables[3:0]}                                                                            
              |       | For CPLx packets: {Completer ID[15:0], Completion Status[2:0], BCM, Byte Count[11:0]}    
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_CMP2']='''

    0x0310:    IPP_LOG_CMP2 - IPP TLP Log Trigger Compare DW2 (SegZero only)

        This register works in conjunction with IPP_LOG_CSR and IPP_LOG_MSK2 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+--------------------------------------------------------------------
          Bit | Name  | Description                                                        
        ------+-------+--------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW2:                                  
              |       | For MRx packets: {Address[31:2], 00b}                              
              |       | For CPLx packets: {Requester ID[15:0], Tag[7:0], 0b, Address[6:0]} 
        ------+-------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_CMP3']='''

    0x0314:    IPP_LOG_CMP3 - IPP TLP Log Trigger Compare DW3 (SegZero only)

        This register works in conjunction with IPP_LOG_CSR and IPP_LOG_MSK3 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+-------------------------------------------------
          Bit | Name  | Description                                     
        ------+-------+-------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW3:               
              |       | For MRx packets: address[63:32] or data or null 
              |       | For CPLx packets: data or null                  
        ------+-------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_CSR']='''

    0x0300:    IPP_LOG_CSR - IPP TLP Log Capture Setup (SegZero only)

        This register controls the trigger, trigger source, log size and capture enable bits.
        Once capture is enabled, the IPP log RAM is written with headers which conform to the filter settings (see IPP_LOG_FILT).  The trigger control
        in IPP_LOG_CSR only determines the stop condition for logging.  The size field determines how many subsequent headers are logged after the
        trigger occurs.  A completion stamp is always logged as the last entry.  The capture enable bit clears to 0 when a trigger occurs.
        Alternatively, it can be written to 0 to force a trigger.
        The (local) trigger is determined by the IPP_LOG_CSR (BAR_MSK, BAR_CMP, SEL) and the IPP_LOG_CMPx and IPP_LOG_MSKx registers.  The BAR number
        and 4 header dwords can be completely specified to define the trigger.  There is also a global trigger source that ORs together triggers from
        IPP, OPA and Segment, if the GBL bit is set.  The IPP can trigger off this global trigger if the SEL bit it set, otherwise it uses the locally-
        defined trigger.
        The reset value of this register ensures that logging is continuously occurring from reset, since the default BAR_MSK/BAR_CMP settings are
        never met and thus the trigger never occurs.  (The IPP_LOG_FILT reset value also ensures all header types are captured.)

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | BAR_MSK_WE | WE [30:25]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
        29:28 | BAR_MSK34  | Bar chip select mask .  Used on CPIN4, not CPIN.                                                 
              |            | Control bits - 4:3                                                                               
              |            | See BAR_MSK for description                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
        27:25 | BAR_MSK    | BAR chip select mask . This field enables comparing the BAR chip select output                   
              |            | Control bits - 2:0                                                                               
              |            | from the Altera PCIe core to the BAR_CMP field below.  A one in any bit enables the compare of   
              |            | the associated bit in  BAR_CMP.  Reset value allows continuous capture until setup by the host.  
              |            | Note: The PCIe core's BAR chip select output for incoming completions is always 3'b001, since    
              |            | the PCIe core does not know which segments (i.e. BAR) the completion packets are destined for.   
        ------+------------+--------------------------------------------------------------------------------------------------
           24 | BAR_CMP_WE | WE [23:18]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
        22:21 | BAR_CMP34  | BAR chip select comp. Used on CPIN4, not CPIN.                                                   
              |            | Control bits - 4:3                                                                               
              |            | See BAR_CMP for description                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
        20:18 | BAR_CMP    | BAR chip select compare. This field compares against the BAR chip select output                  
              |            | Control bits - 2:0                                                                               
              |            | from the Altera PCIe core.  Only one BAR chip select is active for any MRx transaction.  The     
              |            | value of BAR chip select is 3'b001 for CPLx transactions.  Reset value allows continuous capture 
              |            | until setup by the host                                                                          
        ------+------------+--------------------------------------------------------------------------------------------------
           17 | SIZE_WE    | WE [12:5]                                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
        12:05 | SIZE       | The number of headers to capture after the trigger, not including the capture completion         
              |            | stamp (or the trigger, if it is written into the log).  The completion stamp is always written   
              |            | regardless of this register's setting. A zero captures the completion stamp only, a 255 captures 
              |            | 255 headers plus the completion stamp                                                            
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | TRIG_WE    | WE [3:2]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           03 | GBL        | Determines whether the local trigger is also a global trigger source. Set to 1 to pass the       
              |            | local trigger to the global trigger bus, where it is ORed with global triggers from other        
              |            | segments, ipp and opa modules.                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | SEL        | Determines whether trigger source is global or local. Set to 0 to trigger from the local         
              |            | trigger logic or 1 to trigger from the global trigger source.                                    
        ------+------------+--------------------------------------------------------------------------------------------------
           01 | EN_WE      |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           00 | EN         | This will cause the log to start capturing based on filter selects, and also listen for a        
              |            | trigger. Once the trigger condition is met and the requested number of entries has been          
              |            | captured, this bit will be cleared. If SW clears this bit from a one to a zero, it will cause a  
              |            | single completion log entry to stamp the last capture point. Reset value is one, enabled         
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_FILT']='''

    0x0304:    IPP_LOG_FILT - IPP TLP Log Capture Filter (SegZero only)

        This register determines which header types are captured in the IPP log RAM.  A BAR mask can be set such that multiple BAR's headers can be
        captured.  The reset value captures all types and all BARs.

        ------+------------+--------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                
        ------+------------+--------------------------------------------------------------------------------------------
           15 | BAR_WE     |                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------
        13:12 | BAR34      | BAR chip selects to filter headers on.   Used on CPIN4, not CPIN.  See BAR for full        
              |            | Control bits - 4:3                                                                         
              |            | description.                                                                               
        ------+------------+--------------------------------------------------------------------------------------------
        11:09 | BAR        | BAR chip selects to filter headers on. More than one bit can be enabled.  (Note:  For CplD 
              |            | packets, the BAR is always 3'b001.)                                                        
        ------+------------+--------------------------------------------------------------------------------------------
           08 | TYPE_EN_WE | WE [7:2]                                                                                   
        ------+------------+--------------------------------------------------------------------------------------------
           07 | CPLD_EN    | CPLd capture filter enable                                                                 
        ------+------------+--------------------------------------------------------------------------------------------
           06 | CPL_EN     | CPL capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------
           05 | MW64_EN    | 64bit MRw capture filter enable                                                            
        ------+------------+--------------------------------------------------------------------------------------------
           04 | MW32_EN    | 32bit MRw capture filter enable                                                            
        ------+------------+--------------------------------------------------------------------------------------------
           03 | MR64_EN    | 64bit MRr capture filter enable                                                            
        ------+------------+--------------------------------------------------------------------------------------------
           02 | MR32_EN    | 32bit MRr capture filter enable                                                            
        ------+------------+--------------------------------------------------------------------------------------------
           01 | EN_WE      |                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------
           00 | EN         | Capture filter enable; a low will capture all packets, high will depend on bits of this    
              |            | Control bits - 7:2                                                                         
              |            | register                                                                                   
        ------+------------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_MSK0']='''

    0x0318:    IPP_LOG_MSK0 - IPP TLP Log Trigger Mask DW0 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW0 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | IPP_LOG_CMP0.                                                                               
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_MSK1']='''

    0x031C:    IPP_LOG_MSK1 - IPP TLP Log Trigger Mask DW1 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW1 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | IPP_LOG_CMP1.                                                                               
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_MSK2']='''

    0x0320:    IPP_LOG_MSK2 - IPP TLP Log Trigger Mask DW2 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW2 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | IPP_LOG_CMP2                                                                                
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_MSK3']='''

    0x0324:    IPP_LOG_MSK3 - IPP TLP Log Trigger Mask DW3 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW3 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | IPP_LOG_CMP3                                                                                
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_PTR']='''

    0x0328:    IPP_LOG_PTR - IPP TLP Log Read  and amp; Write Addresses (SegZero only)


        ------+---------+------------------------------------------------------------------------------
          Bit | Name    | Description                                                                  
        ------+---------+------------------------------------------------------------------------------
           31 | WADR_WE |                                                                              
        ------+---------+------------------------------------------------------------------------------
        24:16 | WADR    | Write address for the next entry in the TLP (each entry is 8 dwords)         
        ------+---------+------------------------------------------------------------------------------
           15 | RADR_WE |                                                                              
        ------+---------+------------------------------------------------------------------------------
        10:00 | RADR    | Read address for the next entry to be read from the TLP log in 32-bit words. 
        ------+---------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['IPP_LOG_RDAT']='''

    0x0330:    IPP_LOG_RDAT - IPP TLP Log Read Data (SegZero only)


        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:00 | DATA  | TLP log read back data                                                  
              |       | The two log formats supported are: (cmpln = completion stamp indicator) 
              |       | TLP = { header DW0,                                                     
              |       | header DW1,                                                             
              |       | {0x000000, cmpln, [10:8], BAR[2:0], Err},                               
              |       | 0,                                                                      
              |       | header DW2,                                                             
              |       | header DW3 or null,                                                     
              |       | RTC[7:0],                                                               
              |       | 0}                                                                      
              |       | (NOTE: BAR[4:3] valid for CPIN4, otherwise will be 0x0)                 
              |       | Completion stamp = { RTC[19:0],                                         
              |       | 0,                                                                      
              |       | {0x00000,BAR[4:3], cmpln, RTC[10:8], BAR[2:0], Err},                    
              |       | 0,                                                                      
              |       | 0x000000, trig'd, log_en_status, Err_status[5:0]},                      
              |       | status,                                                                 
              |       | RTC[7:0],                                                               
              |       | 0}                                                                      
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['IPP_PKT_ERR']='''

    0x0334:    IPP_PKT_ERR - IPP Packet Error Status


        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
           05 | BYTE  | Byte enables not set to 32bits              
        ------+-------+---------------------------------------------
           04 | TYPE  | Unsupported type received                   
        ------+-------+---------------------------------------------
           03 | POIS  | Deteced packet with the poision bit set     
        ------+-------+---------------------------------------------
           02 | LEN   | Length of packet received was not correct   
        ------+-------+---------------------------------------------
           01 | FRM   | Error with SOP or EOP, indicated sync issue 
        ------+-------+---------------------------------------------
           00 | PCIE  | PCIe Interface Error Received               
        ------+-------+--------------------------------------------- 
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
registry['help']['reg']['MEASURE_CNT']='''

    0x0210:    MEASURE_CNT - Number of measurements captured for each channel since the last trigger.

        This register can be read to determine the number of measurements taken on each channel since the last time the instrument was ARM'd.  It is reset to 0 the next time the digitizer is ARM'd, or when it is written with 0 by software.  When a successful measurement capture sequence is complete, the number stored in this register should equal the (MEASURE_SIZE register value) X (TRIG_SIZE register value).

        ------+-------+----------------------------------------------------
          Bit | Name  | Description                                        
        ------+-------+----------------------------------------------------
        17:00 | VAL   | Number of measurements captured since the last ARM 
        ------+-------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEASURE_CSR']='''

    0x0200:    MEASURE_CSR - Control and status register for measurement operations

        This is the control and status register for measurement operations.  Each measurement is an average of a number of consecutive raw ADC samples for each channel.  The measurements produced by the PDIG3 FPGA form part of this averaging operation; the summation of a number of raw ADC samples in each channel accumulator.  Dividing the PDIG3 measurements by the number of samples used in each average is performed in software.  The number of raw samples to be used to produce each measurement is specified in the AVG_SIZE register.
        Note that the instrument can be ARM'd and triggered with a single write to this register.

        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | ADC_CH_MODE_WE |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | ADC_CH_MODE    | 0 : 80 Channels enabled per segment                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                | 1 : 40 Channels enabled per segment (ADC chan5-8 disabled)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | ADC_PD_BUSY    | : Indicates that the ADCs are currently being released from a power-down state.  The LTC2358-18 ADC's used in PD3x require a 10ms wake-up time after the ADC PD pin is released before a conversion may be initiated.                                                                                                                                                                                                                                                                                                                                                                                          
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | HWTRIG_EN_WE   |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | HWTRIG_EN      | Enables BP Trigger Events                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | ADC_FRC_CNV_WE |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | ADC_FRC_CNV    | Force a convert pulse to the ADC.  -  FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | ADC_PD_WE      |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | ADC_PD         | Assert the PD (power down) pin on all ADCs. 1  -  Assert PD.  0  -  Deassert PD.  A read-only version of this bit is also in the global Status register.                                                                                                                                                                                                                                                                                                                                                                                                                                                       
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | CNV_ERR        | Set when an ADC_CNV pulse is received before the previous convert cycle (Tconv +Tacq+ Tquiet) has completed. This is a sticky-bit. A read-only version is also included in the MEASURE_CSR register                                                                                                                                                                                                                                                                                                                                                                                                            
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | SS_PEND        | SoftSpan Pending.  After the ADC_CFG register is written, the value is not shifted out to the ADC until the next Convert cycle.  Pending bits for each channel will be set from the time the ADC_CFG register is written until the SoftScan value is shifted to the ADC.  This bit is the logical OR of pending bits for each channel. A mirror of this bit is also in the global Status register.                                                                                                                                                                                                             
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | ADC_RESET      | Generate a reset sequence on the ADC PD pin.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |                | See LTC-2358-18 for reset sequence timing requirements.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
              |                | Note: a 200ms wakeup time must be observed prior to the next CNV cycle.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
              |                | During the ADC Reset sequence, and wake-up time, ADC_PD_BUSY will be asserted.  This is a self-clearing bit.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | CONVERT_EN_WE  |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | CONVERT_EN     | Enable the generation of CNV pulses for the ADCs.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
              |                | Note: after power-on reset, an ADC_RESET or and ADC_PD event, the ADC_PD_BUSY will be asserted.  No ADC_CNV pulses will be sent while ADC_PD_BUSY is asserted.                                                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | TRIG_ERR       | This bit is set when a trigger is received before processing of the previous trigger is complete.  Sticky bit.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        06:05 | TRIG_ST        | 0: Idle, not armed.  1: Armed, awaiting trigger.  3: Armed and running. 4 is an illegal state.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | STOP           | Terminates the current measurement sequence, clearing the ARM and BUSY bits.  Self-clearing bit.  Leaves accumulators, trigger counter, measurement counter, measurement memory in last state before STOP was issued.                                                                                                                                                                                                                                                                                                                                                                                          
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | TRIGGER        | Software trigger stobe to initiate a capture.  This is a self-clearing bit.  Logically OR'd with incoming hardware trigger.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | ARM_WE         |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | ARM            | Clears all channel averaging accumulators, TRIG_CNT register, MEASURE_CNT register, and enables measurement capture based on the TRIG_MODE settings.  Cleared when the number of measurements specified in the MEASURE_SIZE register have been taken, or when the STOP bit is written.  Note, that software can set the ARM bit, but software can only clear it by writing the STOP bit.  Writing 0 to this bit will have no effect.  If the RF_CSR register CLR_ON_ARM bit is asserted high, then a write to the MEASURE_CSR register ARM bit will also clear the Rise/Fall results registers, RF_SEARCH_RES. 
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | BUSY           | Indicates that measurements or ADC capture operations are in-progress.  Asserted high when a trigger is received while armed and deasserted when all measurements have been taken and are available for read back.  To cancel the current measure sequence and reset this BUSY bit to 0, write the STOP bit.  This bit is mirrored in the STATUS register as the MEASURE_BUSY bit.                                                                                                                                                                                                                             
        ------+----------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEASURE_SIZE']='''

    0x020C:    MEASURE_SIZE - Number of measurements to be taken for each channel, for each trigger.

        This register is written with the number of measurements to be captured for each channel.  Each measurement is the sum of a number of consecutive raw ADC samples for each channel.  The number of raw samples to be used to produce each measurement is specified in the AVG_CNT register.  A VAL setting of  0  will result in no samples being captured.
        The internal, on-FPGA measurement memory will always contain the last 64 samples captured.  If  VAL  and gt; 64, then the address pointer will wrap, and the last 64 samples will remain in the internal memory.
        For the external, DDR SDRAM memory, the maximum VAL value is 128K (131,072) measurements per channel.

        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        17:00 | VAL   | Number of measurements (average of a number of raw ADC samples) to be captured.  For each trigger. 
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEMDAT']='''

    0x0224:    MEMDAT - Internal Memory Measurement data read hydrant

        This a debug only data hydrant for reading and writing internal firmware measurement data memory.  There is a separate memory for each of the 10 ADC's:
        Resource 0-7   maps to ADC_1, channels 1-8
        Resource 8-15 maps to ADC_2  channel 9-17 etc.
        Note: Disabled channels will return sample data of 0
        Address 0-63 will contain accumulated sample data. Each sample is 27b but will be sign extended to 32b.
        Each read or write operation to MEMDAT advances the MEMDAT_P register pointer.
        Note, for details on the format of measurements in measurement memory and how this correlates to ADC channel input voltages, refer to the "Measurements" section in the main text of this document.
        Refer to Figure 60 for MEMDAT (aka Internal Memory) organization.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Read measurement and memory write hydrant data.   For read operations, this is the 27b per channel accumulated sample data (sign extended to 32b). 
              |       | [31:0]    -  ADC 27-bit 2s complement                                                                                                              
              |       | accumulated sample value                                                                                                                           
              |       | (sign extended to 32b)                                                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEMDAT_P']='''

    0x0228:    MEMDAT_P - Internal memory MEMDAT hydrant pointer and number of measurement items to be read for each channel.

        MEMDAT_P is the pointer for the MEMDAT hydrant for internal firmware measurement memory.  Refer to Figure 60 for MEMDAT (aka Internal Memory) organization.

        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------
           19 | ADR_WE |                                                                                                                                            
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | ADR    | Starting address for measurement data readback using the MEMDAT hydrant, or for writing from the CPU. MEMDAT_P wraps back to 0 after 1023. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['OPA_LOG_CMP0']='''

    0x0340:    OPA_LOG_CMP0 - OPA TLP Log Trigger Compare DW0 (SegZero only)

        This register works in conjunction with OPA_LOG_CSR and OPA_LOG_MSK0 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+-------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe DW0:                                                                      
              |       | For MRx and CplD packets: {0b, Fmt[1:0], Type[4:0], 0b, TC[2:0], 0000b, TD, EP, Attribute[1:0], 
              |       | 00b, length[9:0]}.                                                                              
        ------+-------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_CMP1']='''

    0x0344:    OPA_LOG_CMP1 - OPA TLP Log Trigger Compare DW1 (SegZero only)

        This register works in conjunction with OPA_LOG_CSR and OPA_LOG_MSK1 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe DW1:                                                              
              |       | for MRx packets:{Requester ID[15:0], Tag[7:0], Last DW Byte Enables[3:0], First DW Byte 
              |       | Enables[3:0]}                                                                           
              |       | For CPLx packets: {Completer ID[15:0], Completion Status[2:0], BCM, Byte Count[11:0]}   
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_CMP2']='''

    0x0348:    OPA_LOG_CMP2 - OPA TLP Log Trigger Compare DW2 (SegZero only)

        This register works in conjunction with OPA_LOG_CSR and OPA_LOG_MSK2 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+--------------------------------------------------------------------
          Bit | Name  | Description                                                        
        ------+-------+--------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe DW2:                                         
              |       | For MRx packets: {Address[31:2], 00b}                              
              |       | For CPLx packets: {Requester ID[15:0], Tag[7:0], 0b, Address[6:0]} 
        ------+-------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_CMP3']='''

    0x034C:    OPA_LOG_CMP3 - OPA TLP Log Trigger Compare DW3 (SegZero only)

        This register works in conjunction with OPA_LOG_CSR and OPA_LOG_MSK3 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+-------------------------------------------------
          Bit | Name  | Description                                     
        ------+-------+-------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe DW3:                      
              |       | For MRx packets: address[63:32] or data or null 
              |       | For CPLx packets: data or null                  
        ------+-------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_CSR']='''

    0x0338:    OPA_LOG_CSR - IPP TLP Log Capture Setup (SegZero only)

        This register controls the trigger, trigger source, log size and capture enable bits.
        Once capture is enabled, the OPA log RAM is written with headers which conform to the filter settings (see OPA_LOG_FILT).  The trigger control
        determines the stop condition for logging.  The size field determines how many subsequent headers are logged after the trigger occurs.  A
        completion stamp is logged as the last entry.  The capture enable bit clears to 0 when a trigger occurs.  Alternatively, it can be forced to 0
        to force a trigger.
        The (local) trigger is determined by the OPA_LOG_CSR (BAR_MSK, BAR_CMP, SEL) and the OPA_LOG_CMPx and OPA_LOG_MSKx registers.  The BAR number
        and 4 header dwords can be completely specified to define the trigger.  There is also a global trigger source that ORs together triggers from
        IPP, OPA and Segment, if the GBL bit is set.  The OPA can trigger off this global trigger if the SEL bit it set, otherwise it uses the locally-
        defined trigger.
        The reset value of this register ensures that logging is continuously occurring from reset, since the default BAR_MSK/BAR_CMP settings are
        never met and thus the trigger never occurs.  (The OPA_LOG_FILT reset value also ensures all header types are captured.)

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | BAR_MSK_WE | WE [30:25]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
        29:28 | BAR_MASK34 | BAR chip select mask . Used on CPIN4 not CPIN.  See BAR_MASK for full                            
              |            | Control bits - 4:3                                                                               
              |            | description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
        27:25 | BAR_MASK   | BAR chip select mask . This field enables comparing the BAR chip select output                   
              |            | Control bits - 2:0                                                                               
              |            | from the Altera PCIe core to the BAR_CMP field below.  A one in any bit enables the compare of   
              |            | the associated bit in  BAR_CMP.  Reset value allows continuous capture until setup by the host.  
        ------+------------+--------------------------------------------------------------------------------------------------
           24 | BAR_CMP_WE | WE [23:18]                                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
        22:21 | BAR_CMP34  | BAR chip select compare. Used on CPIN4 not CPIN.  See BAR_CMP for full                           
              |            | Control bits - 4:3                                                                               
              |            | description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
        20:18 | BAR_CMP    | BAR chip select compare. This field compares against the BAR chip select output                  
              |            | Control bits - 2:0                                                                               
              |            | from the Altera PCIe core.  Only one BAR chip select is active for any MRx transaction.  Reset   
              |            | value allows continuous capture until setup by the host                                          
        ------+------------+--------------------------------------------------------------------------------------------------
           17 | SIZE_WE    |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        12:05 | SIZE       | The number of headers to capture after the trigger, not including the capture completion         
              |            | stamp which is always written regardless of this registers setting. A zero will only capture the 
              |            | completion stamp, a 255 will capture 255 headers plus the completion stamp                       
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | TRIG_WE    | WE [3:2]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           03 | GBL        | Determines whether the local trigger is also a global trigger source. Set to 1 to pass the       
              |            | local trigger to the global trigger bus, where it is ORed with global triggers from other        
              |            | segments, ipp and opa modules.                                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | SEL        | Determines whether trigger source is global or local. Set to 0 to trigger from the local         
              |            | trigger logic or 1 to trigger from the global trigger source.                                    
        ------+------------+--------------------------------------------------------------------------------------------------
           01 | EN_WE      |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           00 | EN         | This will cause the log to start capturing based on filter selects, and also listen for a        
              |            | trigger. Once the trigger condition is met and the requested number of entries has been          
              |            | captured, this bit will be cleared. If SW clears this bit from a one to a zero, it will cause a  
              |            | single completion log entry to stamp the last capture point. Reset value is one, enabled         
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_FILT']='''

    0x033C:    OPA_LOG_FILT - OPA TLP Log Capture Filter (SegZero only)

        This register determines which header types are captured in the OPA log RAM.  A BAR mask can be set such that multiple BAR's headers can be
        captured.  The reset value captures all types and all BARs.

        ------+------------+------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                        
        ------+------------+------------------------------------------------------------------------------------
           15 | BAR_WE     |                                                                                    
        ------+------------+------------------------------------------------------------------------------------
        13:12 | BAR34      | BAR numbers to filter headers on. Used on CPIN4, not CPIN.  Refer to BAR for full  
              |            | Control bits - 4:3                                                                 
              |            | description.                                                                       
        ------+------------+------------------------------------------------------------------------------------
        11:09 | BAR        | BAR numbers to filter headers on. More than one bit can be enabled.                
        ------+------------+------------------------------------------------------------------------------------
           08 | TYPE_EN_WE | WE [7:2]                                                                           
        ------+------------+------------------------------------------------------------------------------------
           07 | CPLD_EN    | CPLd capture filter enable                                                         
        ------+------------+------------------------------------------------------------------------------------
           06 | CPL_EN     | CPL capture filter enable                                                          
        ------+------------+------------------------------------------------------------------------------------
           05 | MW64_EN    | 64bit MRw capture filter enable                                                    
        ------+------------+------------------------------------------------------------------------------------
           04 | MW32_EN    | 32bit MRw capture filter enable                                                    
        ------+------------+------------------------------------------------------------------------------------
           03 | MR64_EN    | 64bit MRr capture filter enable                                                    
        ------+------------+------------------------------------------------------------------------------------
           02 | MR32_EN    | 32bit MRr capture filter enable                                                    
        ------+------------+------------------------------------------------------------------------------------
           01 | CAP_EN_WE  |                                                                                    
        ------+------------+------------------------------------------------------------------------------------
           00 | CAP_EN     | Capture filter enable; a low will capture all packets, high will depend on bits of 
              |            | Control bits - 7:2                                                                 
              |            | this register                                                                      
        ------+------------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_MSK0']='''

    0x0350:    OPA_LOG_MSK0 - OPA TLP Log Trigger Mask DW0 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW0 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | OPA_LOG_CMP0                                                                                
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_MSK1']='''

    0x0354:    OPA_LOG_MSK1 - OPA TLP Log Trigger Mask DW1 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW1 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | OPA_LOG_CMP1                                                                                
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_MSK2']='''

    0x0358:    OPA_LOG_MSK2 - OPA TLP Log Trigger Mask DW2 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW2 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | OPA_LOG_CMP2                                                                                
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_MSK3']='''

    0x035C:    OPA_LOG_MSK3 - OPA TLP Log Trigger Mask DW3 (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW3 trigger compare: A one in any bit enables the compare of the associated bit in 
              |       | OPA_LOG_CMP3                                                                                
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_PTR']='''

    0x0360:    OPA_LOG_PTR - OPA TLP Log Read  and amp; Write Addresses (SegZero only)


        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | WADR_WE |                                                                                
        ------+---------+--------------------------------------------------------------------------------
        24:16 | WADR    | Write address for the next entry in the TLP log. Note: each entry is 8 dwords. 
        ------+---------+--------------------------------------------------------------------------------
           15 | RADR_WE |                                                                                
        ------+---------+--------------------------------------------------------------------------------
        10:00 | RADR    | Read address for the next entry to be read from the TLP log in 32bit words     
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_LOG_RDAT']='''

    0x0368:    OPA_LOG_RDAT - OPA TLP Log Read Data (SegZero only)


        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:00 | DATA  | TLP log readback data                                                   
              |       | The two log formats supported are: (cmpln = completion stamp indicator) 
              |       | TLP = { header DW0,                                                     
              |       | header DW1,                                                             
              |       | {0x000000, cmpln, RTC[10:8], BAR[2:0], Err},                            
              |       | 0,                                                                      
              |       | header DW2,                                                             
              |       | header DW3 or null,                                                     
              |       | RTC[7:0],                                                               
              |       | 0}                                                                      
              |       | (NOTE: BAR[4:3] valid for CPIN4, otherwise will be 0x0)                 
              |       | Completion stamp = { RTC[19:0],                                         
              |       | 0,                                                                      
              |       | {0x00000,BAR[4:3], cmpln, RTC[10:8], BAR[2:0], Err},                    
              |       | 0,                                                                      
              |       | {0x000000, trig'd, log_en_status, Err_status[5:0]},                     
              |       | status,                                                                 
              |       | RTC[7:0],                                                               
              |       | 0}                                                                      
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['OPA_PKT_ERR']='''

    0x036C:    OPA_PKT_ERR - OPA Packet Error Status


        ------+--------+----------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                            
        ------+--------+----------------------------------------------------------------------------------------
        17:08 | CRDCNT | PCIe receive buffer Credits counter. Value is remaining credits available, measured in 
              |        | DWs. Valid values are 0 to 560.                                                        
        ------+--------+----------------------------------------------------------------------------------------
           03 | CRED   | PCIe receive buffer Credit count corrupted due to a completion abort or illegal count  
              |        | value.                                                                                 
        ------+--------+----------------------------------------------------------------------------------------
           02 | LEN    | Error with packet length from Segment                                                  
        ------+--------+----------------------------------------------------------------------------------------
           01 | ARB    | Error with arbitration with Segment                                                    
        ------+--------+----------------------------------------------------------------------------------------
           00 | CMD    | Bad command received from Segment                                                      
        ------+--------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CAL']='''

    0x0738:    PE_CAL - PE Levels Calibration Co-efficient Ram

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted. Coefficients used for PE_XXX_REF calibration are determined by Control.Mode register andPE_ISRC/ISNK_COEFF_THRSH registers.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                          
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | Calibration polynomial coefficients for PMU voltage and current sources. There are 8 sets of calibration coefficients applied to different PE_      _REF registers.                                                                                                                  
              |       | In all cases c0, third-order coefficient is stored at the lowest numbered address, c1, second-order, at next lowest, c2, and so on, e.g., for Forcee Voltage, third-order coefficient is at address 3, second-order at address 2, first-order at address 1, and offset at address 0. 
              |       | Address 0-39 is for PMU mode0 Normal range (in below order)                                                                                                                                                                                                                          
              |       | Addr 0-3: Set 1; Force Voltage; PE_FV_REF {c0,c1,c2,c3}                                                                                                                                                                                                                              
              |       | Addr 4-7: Set 2; Commutation Voltage; PE_VREF_REF                                                                                                                                                                                                                                    
              |       | Addr 8-11: Set 3; Voltage Clamp High, PE_VCH_REF                                                                                                                                                                                                                                     
              |       | Addr 12-15: Set 4; Voltage Clamp Low, PE_VCL_LOW                                                                                                                                                                                                                                     
              |       | Addr 16-19: Set 5; Force Current and ISINK, PE_FI/ISINK_REF                                                                                                                                                                                                                          
              |       | Addr 20-23: Set 6; Force Current and ISOURCE; PE_FI/ISOURCE_REF                                                                                                                                                                                                                      
              |       | Addr 24-27: Set 7; Current Clamp; PE_ICLAMP_REF/PE_RLOADI_REF (if 0 or positive)                                                                                                                                                                                                     
              |       | Addr 28-31: Set 8; Current Clamp; PE_ICLAMP_REF/PE_RLOADI_REF (if negative)                                                                                                                                                                                                          
              |       | Addr 32-35: Set 9; Comparator High PE_CMP_VOH_REF                                                                                                                                                                                                                                    
              |       | Addr 36-39: Set 10; Comparator Low PE_CMP_VOL_REF                                                                                                                                                                                                                                    
              |       | Address 40-79 is for PMU mode0 High Range (in same order)                                                                                                                                                                                                                            
              |       | Address 80-119 is for PMU mode1 Normal Range (in same order)                                                                                                                                                                                                                         
              |       | Address 120-159 ifs for PMU mode1 High Range (in same order)                                                                                                                                                                                                                         
              |       | Note: Only coefficients for FI_REF, ISOURCE_REF, ISINK_REF, and ICLAMP_REF are required for High Range.                                                                                                                                                                              
              |       | c0, c1, c2, and c3 calibration coefficient calculations for current REF register (C0_LSB is RANGE I for current REF registers) calculations:                                                                                                                                         
              |       | C0_LSB      offset                                                                                                                                                                                                                                                                   
              |       | C1_LSB      1/(2^15)                                                                                                                                                                                                                                                                 
              |       | C2_LSB      1/((2^30)*C0_LSB)                                                                                                                                                                                                                                                        
              |       | C3_LSB      1/((2^45)*(C0_LSB^2))                                                                                                                                                                                                                                                    
              |       | The above scaling factors for C2_LSB and C3_LSB calculations are based on scaling to re-align polynomial product terms for Q0.15 current reference registers and Q0.15 calibration factors.                                                                                          
              |       | c0, c1, c2, and c3 calibration coefficient calculations for voltage REF registers (C0_LSB is RANGE V for voltage REF registers):                                                                                                                                                     
              |       | C0_LSB      offset                                                                                                                                                                                                                                                                   
              |       | C1_LSB      1/(2^15)                                                                                                                                                                                                                                                                 
              |       | C2_LSB      1/((2^31)*C0_LSB)                                                                                                                                                                                                                                                        
              |       | C3_LSB      1/((2^47)*(C0_LSB^2))                                                                                                                                                                                                                                                    
              |       | The above scaling factors for C2_LSB and C3_LSB calculations are based on scaling to re-align product terms for Q0.16 voltage reference registers and Q0.15 calibration factors.                                                                                                     
              |       | Last LSB is for Mt. Evans I range                                                                                                                                                                                                                                                    
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CAL_P']='''

    0x073C:    PE_CAL_P - PE Levels Calibration Co-efficient Ram Pointer

        This register contains the ram pointer for PE_PMU_CAL. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+---------------------------
          Bit | Name  | Description               
        ------+-------+---------------------------
        07:00 | ADR   | Pointer to PE_PMU_CAL Ram 
        ------+-------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CMP_VOH_COR']='''

    0x076C:    PE_CMP_VOH_COR - Calibration-Corrected Version of PMU_CMP_VOH

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                   
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                        
              |          | 0 = user value is realized by hardware.                                                                                                       
              |          | 1 = user value is not realized by hardware.                                                                                                   
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                    
              |          | 0 = not valid, not match the REF register                                                                                                     
              |          | 1 = valid, match the REF register                                                                                                             
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 16 bits and saturated at the min or max value. 
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | Calibration-corrected value of the VAL field in register PMU_CMP_VOH_REF.                                                                     
              |          | Same fixed offsets (Mode based) as the PE_FV_COR register.                                                                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CMP_VOH_REF']='''

    0x0768:    PE_CMP_VOH_REF - DUT High Comparator Level

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        16:00 | VAL   | High level comparator voltage level. 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CMP_VOL_COR']='''

    0x0774:    PE_CMP_VOL_COR - Calibration-Corrected Version of PMU_CMP_VOL

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                   
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                        
              |          | 0 = user value is realized by hardware.                                                                                                       
              |          | 1 = user value is not realized by hardware.                                                                                                   
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                    
              |          | 0 = not valid, not match the REF register                                                                                                     
              |          | 1 = valid, match the REF register                                                                                                             
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value. 
        ------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | Calibration-corrected value of the VAL field in register PMU_CMP_VOL_REF.                                                                     
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CMP_VOL_REF']='''

    0x0770:    PE_CMP_VOL_REF - DUT Low Comparator Level

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        16:00 | VAL   | Low-level comparator voltage level. 
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CSR']='''

    0x070C:    PE_CSR - PE control and status

        Changes to the MV_HV_RNG  is is responded to globally by all PE channels within the segment. Prior to executing a MV_HV_RNG change,  SW must ensure that STATUS.PE_BUSY is deasserted.  SW must again poll for PE_BUSY to deassert after a MV_HV_RNG change before any additional changes to the instrument Unison inputs may be performed.

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | SCK_DIS_WE     |                                                                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | SCK_DIS        | Disable the SPI clock to the PMU device. This is for debug only. Setting this to 1 is not normal operation and the PMU DAC levels will not be maintained. This bit is primarily used by DCV and reduces noise during measurement, but since it allows PMU DAC levels to drift, is not as useful outside of DCV.                                                                                                             
              |                | The FPGA now actively suppresses the PE SPI clock around ADC convert pulses whenever a measurement is being taken. This feature can be disabled using SCK_OFF_DIS (below).                                                                                                                                                                                                                                                  
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | SCK_OFF_DIS_WE |                                                                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | SCK_OFF_DIS    | Disable the automatic suppression of SPI clock to the PMU device during measurement. Setting this to 1 will increase noise during measurement.                                                                                                                                                                                                                                                                              
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | PE_DEV_WE      |                                                                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | PE_DEV         | Indicates the PE ASIC device  in use                                                                                                                                                                                                                                                                                                                                                                                        
              |                | 0  -  Triton                                                                                                                                                                                                                                                                                                                                                                                                                
              |                | 1  -  Mt. Evans                                                                                                                                                                                                                                                                                                                                                                                                             
              |                | Determines value of MON_SHIFT programmed to the PE ASIC                                                                                                                                                                                                                                                                                                                                                                     
              |                | Triton : 2.5V is b1111 in MI mode, b1010 in MV mode                                                                                                                                                                                                                                                                                                                                                                         
              |                | Mt. Evans : 2.5V  (b1010) in MV mode, 5V (b1111) in MI mode                                                                                                                                                                                                                                                                                                                                                                 
              |                | Note: The update for Mt Evans to change MON_SHIFT value depending on measure mode breaks backward compatibility with Triton. This is not an issue since there are no Triton chips populated on instruments.                                                                                                                                                                                                                 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | PE_CAL_UNF_OVF | ORed of UNF_OVF field of all PE_    _COR registers. A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value. This bit is sticky.                                                                                                                                                                                                       
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | PE_BUSY        | This bit is asserted high when the Pin Electronics control interface is in the process of updating the Pin Electronics configuration (GND_DGS switch, K_ADC switch, or K_PMU switch states, or PE ASIC registers). It is asserted high from when a PE register is written that results in a PE configuration update and is deasserted low when the configuration update is complete and all switches and DACs have settled. 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | DAC_BUSY       | Reports whether or not DAC updates are complete and settled.                                                                                                                                                                                                                                                                                                                                                                
              |                | 0      No DAC updates are in progress and the DAC outputs have all settled.                                                                                                                                                                                                                                                                                                                                                 
              |                | 1      DAC updates are in progress or DAC output has not settled.                                                                                                                                                                                                                                                                                                                                                           
              |                | Note that the logical OR of this bit and the COMM_BUSY bit is reported in the PDIG_STATUS register as the PE_BUSY bit.                                                                                                                                                                                                                                                                                                      
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | COMM_BUSY      | Reports whether data transfer with the PE is in progress or not.                                                                                                                                                                                                                                                                                                                                                            
              |                | 0      Data transfer with the PE is in progress.                                                                                                                                                                                                                                                                                                                                                                            
              |                | 1      No data transfer with the PE is in progress                                                                                                                                                                                                                                                                                                                                                                          
              |                | Note that the logical OR of this bit and the DAC_BUSY bit is reported in the PDIG_STATUS register as the PE_BUSY bit.                                                                                                                                                                                                                                                                                                       
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | PE_CAL_INH_WE  |                                                                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PE_CAL_INH     | Bypass PE Calibration                                                                                                                                                                                                                                                                                                                                                                                                       
              |                | 0: Calibration enabled; 1: Calibration bypassed                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | MV_HV_RNG_WE   |                                                                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | MV_HV_RNG      | Specifies the measure voltage operation range when the instrument is in the -2V to +25V MODE. Note that the measure voltage operation range is specified in the per-pin PE_PMU_RANGE register when the instrument is in the -12.5V to +12.5V MODE.                                                                                                                                                                          
              |                | 0      -2V to +25V (Low Precision Measurement  -  via PMU MON pin)                                                                                                                                                                                                                                                                                                                                                          
              |                | 1      0V to +25V (High  Precision Measurement  -  via K_ADC switch)                                                                                                                                                                                                                                                                                                                                                        
              |                | Note that this register only has an effect when the CONTROL.MODE bit is set to select instrument MODE 2; -2V to +25V. When the selected CONTROL.MODE is 1 (-12.5V to +12.5V) this register has no effect.                                                                                                                                                                                                                   
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_DEBUG1']='''

    0x0798:    PE_DEBUG1 - Virtual instrument (RL, AL, PMU) debug status

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+------------+-----------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                     
        ------+------------+-----------------------------------------------------------------------------------------------------------------
        09:08 | FOREGROUND | In reference to Table 9, identifies which software virtual instrument is currently Foregroun for this resource. 
              |            | 0      No virtual instrument is Foreground.                                                                     
              |            | 1      RL is Foreground.                                                                                        
              |            | 2      AL is Foreground.                                                                                        
              |            | 3      PMU is Foreground.                                                                                       
        ------+------------+-----------------------------------------------------------------------------------------------------------------
        05:00 | PE_CONFIG  | Identifies the row in Table 9 that this resource is currently configured as.                                    
        ------+------------+----------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_DEBUG2']='''

    0x079C:    PE_DEBUG2 - State machine debug

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+---------------+-----------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                     
        ------+---------------+-----------------------------------------------------------------------------------------------------------------
           31 | PE_SLCQ_AF    | Indicates if the Command queue for the PE_SLC reaches almost full (8).  This is a sticky bit. Write 1 to clear. 
        ------+---------------+-----------------------------------------------------------------------------------------------------------------
        11:08 | DAC_UPD_STATE | Current state of the PE ASIC DAC state machine.                                                                 
              |               | DAC_UPD_IDLE                 = 'd0,                                                                             
              |               | DAC_UPD_CHK_SIGN       = 'd1,                                                                                   
              |               | DAC_UPD_DCON_ACTIVE = 'd2,                                                                                      
              |               | DAC_UPD_NXT_REF          = 'd3,                                                                                 
              |               | DAC_UPD_CAL_REQ         = 'd4,                                                                                  
              |               | DAC_UPD_COR_WT          = 'd5,                                                                                  
              |               | DAC_UPD_PMU_WR          = 'd6,                                                                                  
              |               | DAC_UPD_WT_PMU_BSY  = 'd7,                                                                                      
              |               | DAC_UPD_DAC_WT           = 'd8,                                                                                 
              |               | DAC_UPD_STIME               = 'd9,                                                                              
              |               | DAC_UPD_CLR_WT           = 'd10,                                                                                
              |               | DAC_UPD_WT_DONE        = 'd11;                                                                                  
        ------+---------------+-----------------------------------------------------------------------------------------------------------------
        04:00 | MIX_SM_STATE  | Current state of the PE_ASIC Measure Current range state machine.                                               
              |               | MIX_UPD_IDLE                = 4'd0,                                                                             
              |               | MIX_UPD_LOOKUP        = 4'd1,                                                                                   
              |               | MIX_UPD_SPI_START    = 4'd2,                                                                                    
              |               | MIX_UPD_WT_SPI_BSY  = 4'd3,                                                                                     
              |               | MIX_UPD_SPI_WT           = 4'd4,                                                                                
              |               | MIX_UPD_SPI_DONE      = 4'd5,                                                                                   
              |               | MIX_UPD_SETTLE_LU    = 4'd6,                                                                                    
              |               | MIX_UPD_SETTLE_UPD  = 4'd7,                                                                                     
              |               | MIX_UPD_SETTLE_WT    = 4'd8;                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_DEBUG3']='''

    0x07BC:    PE_DEBUG3 - DCONUPD State machine debug

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------------+-------------------------------------------------
          Bit | Name           | Description                                     
        ------+----------------+-------------------------------------------------
        04:00 | DCON_UPD_STATE | Current state of the DUT Connect state machine. 
              |                | DCON_UPD_IDLE                 = 'd0,            
              |                | DCON_UPD_LOOKUP          = 'd1,                 
              |                | DCON_UPD_SEL_V_PN       = 'd2,                  
              |                | DCON_UPD_CPU_EN_CHK  = 'd3,                     
              |                | DCON_UPD_CPU_EN            = 'd4,               
              |                | DCON_UPD_I_EN                   = 'd5,          
              |                | DCON_UPD_WAIT_SPI_1      = `d6,                 
              |                | DCON_UPD_SW_TRANS       = 'd7,                  
              |                | DCON_UPD_MON_SCALE     = 'd8,                   
              |                | DCON_UPD_MON_SETTLE   = 'd9,                    
              |                | DCON_UPD_CHSW                = 'd10,            
              |                | DCON_UPD_GDGS                = 'd11,            
              |                | DCON_UPD_CHSW_WT        = 'd12,                 
              |                | DCON_UPD_CHSW_SETTLE = 'd13,                    
              |                | DCON_UPD_WAIT_SPI_2       = `d14,               
              |                | DCON_UPD_COMPLETE        = 'd15,                
              |                | DCON_UPD_CHAN_CLR        = 'd16,                
              |                | DCON_UPD_SPI_ARB_WT     = 'd17;                 
        ------+----------------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_DUT_CONNECT']='''

    0x077C:    PE_DUT_CONNECT - DUT Connection and PE Configuration Control

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                  
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | MEASURE_WE     |                                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | MEASURE        | Specified the measurement that is performed when the PMU connection is made using the PMU_CONNECT field.                                                     
              |                | 0      Measure Current (MI)                                                                                                                                  
              |                | 1      Measure Voltage (MV)                                                                                                                                  
              |                | Note that this register does not actually perform a measurement, instead, it is part of the set-up for preparing the PE ASIC ready to perform a measurement. 
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | PMU_EN_WE      |                                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | PMU_EN         | Allows PMU operations to be performed on the DUT pin, when the PMU_CONNECT bit is set to a logic 1                                                           
              |                | 0      Reserved                                                                                                                                              
              |                | 1      FV operation:  Realized when PMU_CONNECT field is set to 1 (default)                                                                                  
              |                | 2      FI  operation:  Realized when PMU_CONNECT field is set to 1                                                                                           
              |                | 3      Reserved                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | DCL_LOAD_WE    |                                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
        06:05 | DCL_LOAD       | Specifies whether and Active Load or a Resistive Load is enabled on the DUT pin.                                                                             
              |                | 0      No load.                                                                                                                                              
              |                | 1      Active Load.                                                                                                                                          
              |                | 2      Resistive Load.                                                                                                                                       
              |                | 3      reserved                                                                                                                                              
              |                | When a Resistive Load is specified, the resistor value used is that specified in the PE_RLOAD register VAL field.                                            
              |                | Note that if the DCL_CONNECT bit is a logic 0 this bit will have no effect.                                                                                  
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | PMU_CONNECT_WE |                                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
        03:02 | PMU_CONNECT    | PMU connection.                                                                                                                                              
              |                | 0      Disconnect the PMU (no force or measure)                                                                                                              
              |                | 1      Connect the PMU in force mode. Either FV or FI is realized depending on the value of the                                                              
              |                | PMU_EN field.                                                                                                                                                
              |                | 2      Connect the PMU in FNMV (Force Nothing, Measure Voltage) mode. Requires the MEASURE field to be set to 1 (MV) by FW                                   
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | DCL_CONNECT_WE |                                                                                                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DCL_CONNECT    | Driver, Comparitor, Load connection.                                                                                                                         
              |                | 0      No DCL connection. Active Load (AL) or Resistive Load (RL) cannot be enabled on the DUT pin.                                                          
              |                | 1      DCL connection made. Active Load or Resistive Load is enabled on the DUT pin as specified in                                                          
              |                | the LOAD field..                                                                                                                                             
        ------+----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FIH_COR']='''

    0x0720:    PE_FIH_COR - PE Force Current High Corrected Value

        This register reports the PMU Force Current Corrected level (after applying calibration) as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The calibration-corrected value of the VAL field in the PE_FI_REF register.                                                                                                      
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FIL_COR']='''

    0x0724:    PE_FIL_COR - PE Force Current Low Corrected Value

        This register reports the PMU Force Current Corrected level (after applying calibration) as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The calibration-corrected value of the VAL filed in the PE_FI_REF register.                                                                                                      
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FI_REF']='''

    0x071C:    PE_FI_REF - PE Force Current Reference Value

        This register specifies the PMU Force Crurrent Reference level.  In order to obtain the desired voltage at the DUT pin, the reference level provided by this register is calibrated using data provided via the ADC_CAL table.  The result from the calibration process is then sent to the DACs in the PE Chip (ISINK and ISOURCE DACs). See PE_FIL_COR and PE_FIH_COR registers for the corrected values realized by the hardware. The value written to register field PE_RNG.MI determines which LSB is used.
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        16:00 | VAL   | The PMU Force Current value. The range of force current values supported is -4mA to +4mA                                                                                                                
              |       | Take the absolute value of VAL and calibrated results go in PE_FIH_COR and PE_FIL_COR (different cal factors for each COR register).                                                                    
              |       | If PE_FI_REF is positive or zero then load the PMU DAC, FV0-#, with the value in the PE_VCH_COR register.                                                                                               
              |       | If PE_FI_REF is negative, then load the PMU DAC, FV0-#, with the value in the PE_VCL_COR register.                                                                                                      
              |       | Note: The full range of the PMU DAC register is 0 to 26mA although the full range is not being used here. This register supports only 0 to 13mA but software will never program it outside of 0 to 4mA. 
              |       | Although the absolute value of this register is used for the FIL_COR and FIH_COR registers the sign bit is used to select the correct voltage clamp register based on this register's polarity.         
              |       | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                                          
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FV0_STIME']='''

    0x07B4:    PE_FV0_STIME - PMU ADIC FV0-# DAC settling times hydrant

        IMPORTANT NOTE: THE VALUES IN THE PE_FV0_STIME TABLE ARE SET BY SOFTWARE DURING INSTRUMENT INITIALIZATION.

        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                                                                                                                                                                                                                 
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | THRESHOLD | Magnitude of the voltage swing that selects between using the value in the GTEQ field or the value in the LT field for the DAC settling time. If the magnitude of the voltage swing is great than, or equal to THRESHOLD, then the GTEQ value is used for the settling time. If the magnitude of the voltage swing is less than THRESHOLD, then the LT value is used for the settling time. 
              |           | There are five different THRESHOLD values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                             
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | THRESHOLD is specified in units of 488uV.                                                                                                                                                                                                                                                                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | GTEQ      | The value of the settling time used when the magnitude of the DAC voltage swing is greater than, or equal to THRESHOLD.                                                                                                                                                                                                                                                                     
              |           | There are five different GTEQ values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                                  
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | GTEQ is specified in units of 10usec.                                                                                                                                                                                                                                                                                                                                                       
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | LT        | The value of the settling time used when the magnitude of the DAC voltage swing is less than THRESHOLD.                                                                                                                                                                                                                                                                                     
              |           | There are five different LT values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                                    
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | LT is specified in units of 10usec.                                                                                                                                                                                                                                                                                                                                                         
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FV0_STIME_P']='''

    0x07B8:    PE_FV0_STIME_P - Address pointer for the PE_FV0_STIME hydrant

        This register contains the ram pointer for PE_FV0_STIME

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        02:00 | ADR   | Pointer to PE_FV0_STIME table. 
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FV_COR']='''

    0x0718:    PE_FV_COR - PE Force Voltage Corrected Value

        This register reads back the PE PMU Force Voltage Corrected level (after applying calibration polynomial) as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                             
              |          | 0 = user value is realized by hardware.                                                                                                            
              |          | 1 = user value is not realized by hardware.                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                         
              |          | 0 = not valid, not match the REF register                                                                                                          
              |          | 1 = valid, match the REF register                                                                                                                  
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The calibration-corrected value of the PE_FV_REF register.                                                                                         
              |          | The fixed-offsets used to translate the PE_FV_REF calibrated value to offset straight for the DAV FV0-# register for the two instrument modes are: 
              |          | M1      Fixed offset = 0x77ff                                                                                                                      
              |          | M2      Fixed offset = 0x17f1                                                                                                                      
              |          | The fixed offset value is added to the calibrated PE_FV_REF value to yield the PE_FV_COR value.                                                    
              |          | In Mode 1, the mid-range voltage for FV0-# is set to +1V so that an offset straight value of 0x8000 corresponds to +1V.                            
              |          | In Mode 2, the mid-range voltage for FV0-# is set to +13V so that an offset straight value of 0x8000 corresponds to +13V.                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FV_REF']='''

    0x0714:    PE_FV_REF - PE Force Voltage Reference Value

        This register specifies the PE PMU Force Voltage level.  In order to obtain the desired voltage at the DUT pin, the reference level provided by this register is calibrated using data provided via the ADC_CAL table  The result from the calibration process is then sent to DAC in the PE Chip. See PE_FV_COR register for the corrected value realized by the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        This register is autogen to provide values to the measurement block.

        ------+-------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------
        16:00 | VAL   | The PMU Force Voltage value.                                                                                      
              |       | Expected maximum positive and negative values for each instrument Mode prior to calibration:                      
              |       | M1      0x19bf1 = -12.5V, 0x640e = +12.5V                                                                         
              |       | M2      0x1effe = -2V, 0xc81e = +25V                                                                              
              |       | Writing this register with a value outside of the valid M1 and M2 ranges may produce saturation after calibration 
        ------+-------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_HW_CFG']='''

    0x074C:    PE_HW_CFG - Mirrors a subset of settings currently implemented in PE

        Shadowed version of a subset of settings currently implemented in the PE hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE

        ------+-----------+-----------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                             
        ------+-----------+-----------------------------------------------------------------------------------------
        25:23 | ISOURCE   | State of the PE ASIC Isource-# register.                                                
              |           | 0      uninitialized                                                                    
              |           | 1      loaded with the contents of PE_FI_COR                                            
              |           | 2      loaded with the contents of PE_ICH_COR                                           
              |           | 3      loaded with the contents of PE_ISOURCE_COR                                       
              |           | 4      loaded with the contents of PE_RLOADI_COR                                        
              |           | 5  -  7      reserved                                                                   
        ------+-----------+-----------------------------------------------------------------------------------------
        22:20 | ISINK     | State of the PE ASIC Isink-# register.                                                  
              |           | 0      uninitialized                                                                    
              |           | 1      loaded with the contents of PE_FI_COR                                            
              |           | 2      loaded with the contents of PE_ICL_COR                                           
              |           | 3      loaded with the contents of PE_ISINK_COR                                         
              |           | 4      loaded with the contents of PE_RLOADI_COR                                        
              |           | 5  -  7      reserved                                                                   
        ------+-----------+-----------------------------------------------------------------------------------------
        19:17 | FV0       | State of the PE ASIC FV0-# register.                                                    
              |           | 0      uninitialized                                                                    
              |           | 1      loaded with the contents of PE_FV_COR                                            
              |           | 2      loaded with the contents of PE_VCH_COR                                           
              |           | 3      loaded with the contents of PE_VCL_COR                                           
              |           | 4      loaded with the contents of PE_VREF_COR                                          
              |           | 5  -  7      reserved                                                                   
        ------+-----------+-----------------------------------------------------------------------------------------
           16 | CPU_EN    | State of the PE ASIC CPU-EN# register.                                                  
              |           | 0      PE is in Hi-Z mode                                                               
              |           | 1      PE is not in Hi-Z mode                                                           
        ------+-----------+-----------------------------------------------------------------------------------------
           15 | I_EN      | State of the PE ASIC enable input to the Isink# and Isource# DACs.                      
              |           | 0      not enabled                                                                      
              |           | 1      enabled                                                                          
        ------+-----------+-----------------------------------------------------------------------------------------
        14:12 | IRX       | Current ranger selection of the PE ASIC based on the PE_RLOAD register setting.         
              |           | 0      IR#{0} (IRx = `b00001)                                                           
              |           | 1      IR#{1} (IRx = `b00010)                                                           
              |           | 2      IR#{2} (IRx = `b00100)                                                           
              |           | 3      IR#{3} (IRx = `b01000)                                                           
              |           | 4      IR#{4} (IRx = `b10000)                                                           
              |           | 5  -  7      reserved                                                                   
        ------+-----------+-----------------------------------------------------------------------------------------
        11:10 | SEL_FB    | State of the PE ASIC op-amp SEL-FB# register.                                           
              |           | 0      FV#                                                                              
              |           | 1    . Load                                                                             
              |           | 2      DOUT_#                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------
        09:08 | SEL_VNEG  | Configured state of the PE ASIC SEL_VNEG-# register.                                    
              |           | 0      unconfigured                                                                     
              |           | 1      01 (which is DOUT-#)                                                             
              |           | 2      reserved                                                                         
              |           | 3      DG                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------
        07:05 | SEL_VPOS  | Configured state of the PE ASIC SEL_VPOS-# register.                                    
              |           | 0      GND                                                                              
              |           | 1      001 (which is DOUT-#)                                                            
              |           | 2      Diag#                                                                            
              |           | 3      MI0# (current range as specified by the PE_RNG register contents)                
              |           | 4      MI1#                                                                             
              |           | 5      MI2#                                                                             
              |           | 6      MI3#                                                                             
              |           | 7      MI4#                                                                             
              |           | Current range is determined by PE_RNG when PMU is in the Foreground with PMU_Measure=MI 
        ------+-----------+-----------------------------------------------------------------------------------------
           04 | MON_SCALE | State of the PE ASIC MON-SCALE-# register.                                              
              |           | 0      011 (which is 0.5)                                                               
              |           | 1      101 (which is 2)                                                                 
        ------+-----------+-----------------------------------------------------------------------------------------
           03 | MON_SHFT  | State of the PE ASIC MON-SHFT-# register.                                               
              |           | 0      1110 (which is +2V)                                                              
              |           | 1      1111 (which is +2.5V)                                                            
        ------+-----------+-----------------------------------------------------------------------------------------
           02 | MON_OE    | State of the PE ASIC MON-OE-# switch.                                                   
        ------+-----------+-----------------------------------------------------------------------------------------
           01 | K_ADC     | State of the board-level K_ADC switch.                                                  
              |           | 0      open                                                                             
              |           | 1      closed                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------
           00 | K_PMU     | State of the board-level K_PMU switch.                                                  
              |           | 0      open                                                                             
              |           | 1      closed                                                                           
        ------+-----------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ICLAMPH_COR']='''

    0x0748:    PE_ICLAMPH_COR - PE Current Clamp (High) Corrected Value

        This register reads back the PMU Force Current Clamp Corrected level (after applying gain and offset) as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The PMU high-level current clamp corrected value.                                                                                                                                
              |          | Range: 0A to +4mA                                                                                                                                                                
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ICLAMPL_COR']='''

    0x0744:    PE_ICLAMPL_COR - PE Current Clamp (Low) Corrected Value

        This register reads back the PMU Force Current Clamp Corrected level as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The PMU low-level current clamp corrected value.                                                                                                                                 
              |          | Range: 0 to +4mA                                                                                                                                                                 
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ICLAMP_REF']='''

    0x0740:    PE_ICLAMP_REF - PE Current Clamp

        This register specifies the PMU Force Current Clamp value.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                   
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | The PMU Current Clamp Corrected value                                                                                                                                                                         
              |       | Range: 0mA to +4mA                                                                                                                                                                                            
              |       | Current clamps are always symmetrical, i.e., the same PE_ICLAMP_REF register is calibrated and reported in the the PE_ICLAMPL_COR and PE_ICLAMPH_COR registers (different cal factors for each COR register). 
              |       | Note for Trition PMU, the MSB in this register field is never set;  For Mt. Evans PMU,  MSB may be set.                                                                                                       
              |       | CAL is always a positive value.                                                                                                                                                                               
              |       | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                                                
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISINK_COR']='''

    0x075C:    PE_ISINK_COR - Calibration-Corrected Version of PMU_ISINK

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 16 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | Calibration-corrected value of the VAL field in register PE_ISINK_REF.                                                                                                           
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISINK_REF']='''

    0x0758:    PE_ISINK_REF - Active Load Sink Current

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+---------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------
        15:00 | VAL   | Active load sink current.                                                                               
              |       | Note for Trition PMU, the MSB in this register field is never set;  For Mt. Evans PMU,  MSB may be set. 
              |       | LSB's for Triton PMU and Mt.Evans respectively                                                          
        ------+-------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISNK_COEFF_THRSH']='''

    0x07CC:    PE_ISNK_COEFF_THRSH - ISINK Coefficient Threshold

        Defines the threshold for using Normal/High range coefficients for calibrating ISINK DAC values used in the PMU. Below threshold: Normal range coefficients; Above threshold: High range coefficients. This ISNK Threshold is used to determing the High/Normal range coefficients for  ICLAMPL, FIL, ISINK and RLOADIL calibration.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                            
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | Threshold value                                                                                                                        
              |       | If PE_XXX_REF value to be calibrated is greater than VAL, then High Range calibration coeffiecients are used.  Default is Normal Range 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISNK_STIME']='''

    0x07AC:    PE_ISNK_STIME - PMU ASIC Isink-# DAC settling times hydrant

        IMPORTANT NOTE: THE VALUES IN THE PE_ISNK_STIME TABLE ARE SET BY SOFTWARE DURING INSTRUMENT INITIALIZATION.

        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                                                                                                                                                                                                                 
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | THRESHOLD | Magnitude of the voltage swing that selects between using the value in the GTEQ field or the value in the LT field for the DAC settling time. If the magnitude of the voltage swing is great than, or equal to THRESHOLD, then the GTEQ value is used for the settling time. If the magnitude of the voltage swing is less than THRESHOLD, then the LT value is used for the settling time. 
              |           | There are five different THRESHOLD values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                             
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | THRESHOLD is specified in units of 488uV.                                                                                                                                                                                                                                                                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | GTEQ      | The value of the settling time used when the magnitude of the DAC voltage swing is greater than, or equal to THRESHOLD.                                                                                                                                                                                                                                                                     
              |           | There are five different GTEQ values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                                  
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | GTEQ is specified in units of 10usec.                                                                                                                                                                                                                                                                                                                                                       
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | LT        | The value of the settling time used when the magnitude of the DAC voltage swing is less than THRESHOLD.                                                                                                                                                                                                                                                                                     
              |           | There are five different LT values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                                    
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | LT is specified in units of 10usec.                                                                                                                                                                                                                                                                                                                                                         
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISNK_STIME_P']='''

    0x07B0:    PE_ISNK_STIME_P - Address pointer for the PE_ISNK_STIME hydrant

        This register contains the ram pointer for PE_ISNK_STIME

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        02:00 | ADR   | Pointer to PE_ISNK_STIME table. 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISOURCE_COR']='''

    0x0764:    PE_ISOURCE_COR - Calibration-Corrected Version of PMU_ISOURCE

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | Calibration-corrected value of the VAL field in register PE_ISOURCE.                                                                                                             
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISOURCE_REF']='''

    0x0760:    PE_ISOURCE_REF - Active Load Source Current

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+---------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------
        15:00 | VAL   | Active load source current.                                                                             
              |       | Note for Trition PMU, the MSB in this register field is never set;  For Mt. Evans PMU,  MSB may be set. 
              |       | LSB's for Triton PMU and Mt.Evans respectively                                                          
        ------+-------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISRC_COEFF_THRSH']='''

    0x07C8:    PE_ISRC_COEFF_THRSH - ISOURCE Coefficient Threshold

        Defines the threshold for using Normal/High range coefficients for calibrating ISOURCE DAC values used in the PMU. Below threshold: Normal range coefficients; Above threshold: High range coefficients. This ISRC Threshold is used to determing the High/Normal range coefficients for  ICLAMPH, FIH, ISOURCE and RLOADIH calibration.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                            
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | Threshold value                                                                                                                        
              |       | If PE_XXX_REF value to be calibrated is greater than VAL, then High Range calibration coeffiecients are used.  Default is Normal Range 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISRC_STIME']='''

    0x07A4:    PE_ISRC_STIME - PMU ASIC Isource-# DAC settling times hydrant

        IMPORTANT NOTE: THE VALUES IN THE PE_ISRC_STIME TABLE ARE SET BY SOFTWARE DURING INSTRUMENT INITIALIZATION.

        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                                                                                                                                                                                                                 
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:16 | THRESHOLD | Magnitude of the voltage swing that selects between using the value in the GTEQ field or the value in the LT field for the DAC settling time. If the magnitude of the voltage swing is great than, or equal to THRESHOLD, then the GTEQ value is used for the settling time. If the magnitude of the voltage swing is less than THRESHOLD, then the LT value is used for the settling time. 
              |           | There are five different THRESHOLD values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                             
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | THRESHOLD is specified in units of 488uV.                                                                                                                                                                                                                                                                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:08 | GTEQ      | The value of the settling time used when the magnitude of the DAC voltage swing is greater than, or equal to THRESHOLD.                                                                                                                                                                                                                                                                     
              |           | There are five different GTEQ values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                                  
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | GTEQ is specified in units of 10usec.                                                                                                                                                                                                                                                                                                                                                       
        ------+-----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | LT        | The value of the settling time used when the magnitude of the DAC voltage swing is less than THRESHOLD.                                                                                                                                                                                                                                                                                     
              |           | There are five different LT values specified in the PE_ISRC_STIME hydrant, one for each address. These map to PMU ASIC IRx register settings as follows:                                                                                                                                                                                                                                    
              |           | Addr 0      MI Range IR0 (4uA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 1      MI Range IR1 (40uA)                                                                                                                                                                                                                                                                                                                                                             
              |           | Addr 2      MI Range IR2 (400uA)                                                                                                                                                                                                                                                                                                                                                            
              |           | Addr 3      MI Range IR3 (4mA)                                                                                                                                                                                                                                                                                                                                                              
              |           | Addr 4      MI Range IR4 (40mA)                                                                                                                                                                                                                                                                                                                                                             
              |           | LT is specified in units of 10usec.                                                                                                                                                                                                                                                                                                                                                         
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_ISRC_STIME_P']='''

    0x07A8:    PE_ISRC_STIME_P - Address pointer for the PE_ISRC_STIME hydrant

        This register contains the ram pointer for PE_ISRC_STIME

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        02:00 | ADR   | Pointer to PE_ISRC_STIME table. 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_MSTR_DAC_LOOKUP']='''

    0x07C0:    PE_MSTR_DAC_LOOKUP - Lookup Table for DAC to adjust for nonlinearity

        IMPORTANT NOTE: THE VALUES IN THE PE_MSTR_DAC_LOOKUP TABLE ARE SET BY     SOFTWARE DURING INSTRUMENT INITIALIZATION.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        10:00 | VAL   | Lookup table value to compensate for nonlinearity in the PE ASIC DAC.                                                                                                                                                                                                                         
              |       | Each Calibration Corrected value from the PMU CAL will index this lookup table using the lower 11 bits from the Corrected value and the returned 11 bit lookup value will replace the lower 11 bits of the Calibration Corrected value. The new value will be stored in the XXX_COR register. 
              |       | This function is only enabled when LU_EN  is set to 1 in the PE_MSTR_DAC_LOOKUP_P register. By default, it is disabled.                                                                                                                                                                       
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_MSTR_DAC_LOOKUP_P']='''

    0x07C4:    PE_MSTR_DAC_LOOKUP_P - Lookup Table address pointer

        This register contains the ram pointer for PE_MSTR_DAC_LOOKUP

        ------+----------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                       
        ------+----------+-------------------------------------------------------------------------------------------------------------------
           31 | LU_EN_WE |                                                                                                                   
        ------+----------+-------------------------------------------------------------------------------------------------------------------
           30 | LU_EN    | When enable, DAC linearity lookup adjustment performed on all PE DAC values after calibration.                    
        ------+----------+-------------------------------------------------------------------------------------------------------------------
           11 | ADR_WE   |                                                                                                                   
        ------+----------+-------------------------------------------------------------------------------------------------------------------
        10:00 | ADR      | Pointer to PE_MASTER_DAC_LOOKUP table.                                                                            
              |          | Auto increments by 1 for each read/write of PE_MSTR_DAC_LOOKUP register. Wraps back to 0 after max address value. 
        ------+----------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_PMU_MEASURE']='''

    0x0780:    PE_PMU_MEASURE - PMU Configuration (GND_DGS_DIRTY)

        Measure function relocated to PE_DUT_CONNECT register.

        ------+---------------+--------------
          Bit | Name          | Description  
        ------+---------------+--------------
           31 | DGS_GND_DIRTY | None         
        ------+---------------+-------------- 
'''

#################################################################################
registry['help']['reg']['PE_RLOAD']='''

    0x0778:    PE_RLOAD - Resistive Load Value

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | VAL_WE |                                                                                                                                                                                                              
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | VAL    | Resistive load value.                                                                                                                                                                                        
              |        | 0      252K ohm (IRx = `b00001)                                                                                                                                                                              
              |        | 1      27K ohm (IRx = `b00010)                                                                                                                                                                               
              |        | 2      3K ohm (IRx = `b00100)                                                                                                                                                                                
              |        | 3      350 ohm (IRx = `b01000)                                                                                                                                                                               
              |        | 4      50 ohm (IRx = `b10000)                                                                                                                                                                                
              |        | 5  -  7      reserved                                                                                                                                                                                        
              |        | Note that after writing the PE_RLOAD register software should poll the STATUS register PE_BUSY bit to determine when any PE updates are complete before performing any other PE-related register operations. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RLOADIH_COR']='''

    0x0788:    PE_RLOADIH_COR - Calibration-corrected High version of PE_RLOADI_REF

        This register reports the calibration-corrected version of the PMU Force Current Clamp value (see PE_RLOADI_REF) when the PE Resistive Load is in the Foreground.
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The calibration-corrected version of the PE_RLOADI_REF value used for the PMU Current Clamp value when the Resistive Load is in the Foreground.                                  
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RLOADIL_COR']='''

    0x078C:    PE_RLOADIL_COR - Calibration-corrected Low version of PE_RLOADI_REF

        This register reports the calibration-corrected version of the PMU Force Current Clamp value (see PE_RLOADI_REF) when the PE Resistive Load is in the Foreground.
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                                                           
              |          | 0 = user value is realized by hardware.                                                                                                                                          
              |          | 1 = user value is not realized by hardware.                                                                                                                                      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                                                       
              |          | 0 = not valid, not match the REF register                                                                                                                                        
              |          | 1 = valid, match the REF register                                                                                                                                                
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                    
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The calibration-corrected version of the PE_RLOADI_REF value used for the PMU Current Clamp value when the Resistive Load is in the Foreground.                                  
              |          | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |          | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RLOADI_REF']='''

    0x0784:    PE_RLOADI_REF - PE Current Clamp when the Resistive Load is FG

        This register specifies the PMU Force Current Clamp value when the PE Resistive Load is in the Foreground. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                      
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | The PMU Current Clamp value when the Resistive Load is in the Foreground.                                                                                                        
              |       | Range: 0 to +4mA                                                                                                                                                                 
              |       | Note that VAL saturates at a max : 0x7fff (Triton), 0xffff (Mt. Evans) and a min of 0x0.  PE_CSR.PE_DEV indicates whether Triton or Mt. Evans max saturation value will be used. 
              |       | LSB's for Triton PMU and Mt.Evans respectively                                                                                                                                   
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RNG']='''

    0x0710:    PE_RNG - PE Measure ranges for current and voltage

        This register specifies the PE PMU measure-voltage range. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                           
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | MV_LV_RNG_WE |                                                                                                                                                                                                                                                       
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | MV_LV_RNG    | The voltage range for measure-voltage operations when the instrument is in the -12.5V to +12.5V MODE. Note that when the instrument is in the -2V to +25V MODE the measure voltage operation ranges are specified in the per-segment PE_CSR register. 
              |              | 0      -12.5V to +12.5V                                                                                                                                                                                                                               
              |              | 1      0V to +6.25V                                                                                                                                                                                                                                   
              |              | Note that this register only has an effect when the CONTROL.MODE bit is set to select instrument MODE 1; -12.5V to +12.5V. When in MODE 1 the measurement is ALWAYS high-precision (via K_ADC relay).                                                 
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | MI_WE        |                                                                                                                                                                                                                                                       
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | MI           | The current range for measure-current operations for both -12.5V to +12.5V MODE and -2V to +25V MODE.                                                                                                                                                 
              |              | 0      4uA (IRx = `b00001)                                                                                                                                                                                                                            
              |              | 1      40uA (IRx = `b00010)                                                                                                                                                                                                                           
              |              | 2      400uA (IRx = `b00100)                                                                                                                                                                                                                          
              |              | 3      4mA (IRx = `b01000)                                                                                                                                                                                                                            
              |              | Note that after writing the MI field software should poll the STATUS register PE_BUSY bit to determine when any PE updates are complete before performing any other PE-related register operations.                                                   
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_SPI_CMD']='''

    0x0700:    PE_SPI_CMD - PE SPI Command

        Raw access to PE SPI command. A write to this register will initiate the SPI transaction. The PE_BUSY in  the global STATUS register  will stay active until the SPI transaction has completed. If the command was a write, then the PE_SPI_DATA register is used to update the PE. For read operations valid data will not be present in the PE_SPI_DATA register until after the PE_SPI_BUSY bit in the global Status register deasserts.

        ------+---------+---------------------
          Bit | Name    | Description         
        ------+---------+---------------------
           24 | RW_WE   |                     
        ------+---------+---------------------
           23 | RW      | 0 = Read, 1 = Write 
        ------+---------+---------------------
           22 | PL_WE   |                     
        ------+---------+---------------------
           21 | PL      | Parallel Load       
        ------+---------+---------------------
           20 | REG_WE  |                     
        ------+---------+---------------------
           19 | REG     | Register bit        
        ------+---------+---------------------
           18 | CENT_WE |                     
        ------+---------+---------------------
           17 | CENT    | Central bit         
        ------+---------+---------------------
           16 | ADDR_WE |                     
        ------+---------+---------------------
        15:09 | ADDR    | Channel address     
        ------+---------+---------------------
           08 | DAC_WE  |                     
        ------+---------+---------------------
        07:06 | DAC     | DAC Function        
        ------+---------+---------------------
           05 | RA_WE   |                     
        ------+---------+---------------------
        04:00 | RA      | Resource address    
        ------+---------+--------------------- 
'''

#################################################################################
registry['help']['reg']['PE_SPI_RDAT']='''

    0x0708:    PE_SPI_RDAT - PE SPI Read data

        Raw access to PE SPI register write and read data. A write to this register will provide write data for next write SPI transaction. The PE_SPI_BUSY in the global STATUS will stay active until the SPI transaction has completed. For read operations valid data will not be present in the PE_SPI_DATA register until after the PE_SPI_BUSY bit in the global Status register deasserts.

        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        15:00 | VAL   | Read data for PE read command.  Read data is valid when STATUS.PE_SPI_BUSY deasserts. 
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_SPI_WDAT']='''

    0x0704:    PE_SPI_WDAT - PE SPI Write data

        Raw access to PE SPI register write and read data. A write to this register will provide write data for next write SPI transaction. The PE_SPI_BUSY in the global STATUS will stay active until the SPI transaction has completed. For read operations valid data will not be present in the PE_SPI_DATA register until after the PE_SPI_BUSY bit in the global Status register deasserts.

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        15:00 | VAL   | Write data for PMU write command.  STATUS.PE_SPI_BUSY bit indicates when PMU write has completed. 
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_STIME1']='''

    0x0790:    PE_STIME1 - Switch settling times


        ------+---------------+-------------------------------------------------------------------------
          Bit | Name          | Description                                                             
        ------+---------------+-------------------------------------------------------------------------
           31 | K_PMU_RISE_WE |                                                                         
        ------+---------------+-------------------------------------------------------------------------
        30:24 | K_PMU_RISE    | Settling time for the K_PMU switches in units of 10usec.                
        ------+---------------+-------------------------------------------------------------------------
           23 | K_PMU_FALL_WE |                                                                         
        ------+---------------+-------------------------------------------------------------------------
        22:16 | K_PMU_FALL    | Settling time for the K_PMU switches in units of 10usec.                
        ------+---------------+-------------------------------------------------------------------------
           15 | K_ADC_RISE_WE |                                                                         
        ------+---------------+-------------------------------------------------------------------------
        14:08 | K_ADC_RISE    | Settling time for the K_ADC switches when turning on. Units of 10usec.  
        ------+---------------+-------------------------------------------------------------------------
           07 | K_ADC_FALL_WE |                                                                         
        ------+---------------+-------------------------------------------------------------------------
        06:00 | K_ADC_FALL    | Settling time for the K_ADC switches when turning off. Units of 10usec. 
        ------+---------------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_STIME_GND_DGS']='''

    0x07A0:    PE_STIME_GND_DGS - GND_DGS switch settling time


        ------+------------+------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                          
        ------+------------+------------------------------------------------------------------------------------------------------
           24 | DACU_WE    |                                                                                                      
        ------+------------+------------------------------------------------------------------------------------------------------
        23:08 | DACU       | Dac update time. Timer executed between PE commands to update DAC values (ISRC-#, ISNK-# and FV0-#). 
        ------+------------+------------------------------------------------------------------------------------------------------
           07 | GND_DGS_WE |                                                                                                      
        ------+------------+------------------------------------------------------------------------------------------------------
        06:00 | GND_DGS    | Settling time for the GND_DGS switch in units of 1usec.                                              
        ------+------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_VCH_COR']='''

    0x072C:    PE_VCH_COR - PE Voltage Clamp High Corrected Value

        This register reports the PMU Force Voltage High Clamp Corrected level (after applying calibration) as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                             
              |          | 0 = user value is realized by hardware.                                                                                                            
              |          | 1 = user value is not realized by hardware.                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                         
              |          | 0 = not valid, not match the REF register                                                                                                          
              |          | 1 = valid, match the REF register                                                                                                                  
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The PMU Voltage Clamp value.                                                                                                                       
              |          | The fixed-offsets used to translate the PE_FV_REF calibrated value to offset straight for the DAV FV0-# register for the two instrument modes are: 
              |          | M1      Fixed offset = 0x77ff                                                                                                                      
              |          | M2      Fixed offset = 0x17f1                                                                                                                      
              |          | The fixed offset value is added to the calibrated PE_FV_REF value to yield the PE_FV_COR value.                                                    
              |          | In Mode 1, the mid-range voltage for FV0-# is set to +1V so that an offset straight value of 0x8000 corresponds to +1V.                            
              |          | In Mode 2, the mid-range voltage for FV0-# is set to +13V so that an offset straight value of 0x8000 corresponds to +13V.                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_VCH_REF']='''

    0x0728:    PE_VCH_REF - PE FI mode Voltage Clamp High Reference Value

        This register specifies the PMU Voltage Clamp High level.  In order to obtain the desired voltage, the reference level provided by this register is calibrated using the PE_CAL register table. The calibration-corrected result is reported in the PE_VCH_COR. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------
        16:00 | VAL   | The PMU High Voltage Clamp value.                                                                                 
              |       | Expected maximum positive and negative values for each instrument Mode prior to calibration:                      
              |       | M1      0x19bf1 = -12.5V, 0x640e = +12.5V                                                                         
              |       | M2      0x1effe = -2V, 0xc81e = +25V                                                                              
              |       | Writing this register with a value outside of the valid M1 and M2 ranges may produce saturation after calibration 
        ------+-------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_VCL_COR']='''

    0x0734:    PE_VCL_COR - PE Voltage Clamp LOW Corrected Value

        This reports the PMU Force Voltage Low Clamp Corrected level (after applying calibration) as applied to the hardware.  It reflects the actual state of the hardware. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.
        The MSB of this register will indicate if the user value is realized by the hardware.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                             
              |          | 0 = user value is realized by hardware.                                                                                                            
              |          | 1 = user value is not realized by hardware.                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                         
              |          | 0 = not valid, not match the REF register                                                                                                          
              |          | 1 = valid, match the REF register                                                                                                                  
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | The PMU Voltage Clamp value.                                                                                                                       
              |          | The fixed-offsets used to translate the PE_FV_REF calibrated value to offset straight for the DAV FV0-# register for the two instrument modes are: 
              |          | M1      Fixed offset = 0x77ff                                                                                                                      
              |          | M2      Fixed offset = 0x17f1                                                                                                                      
              |          | The fixed offset value is added to the calibrated PE_FV_REF value to yield the PE_FV_COR value.                                                    
              |          | In Mode 1, the mid-range voltage for FV0-# is set to +1V so that an offset straight value of 0x8000 corresponds to +1V.                            
              |          | In Mode 2, the mid-range voltage for FV0-# is set to +13V so that an offset straight value of 0x8000 corresponds to +13V.                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_VCL_REF']='''

    0x0730:    PE_VCL_REF - PE FI mode Voltage Clamp Low Reference Value

        This register specifies the PMU Voltage Clamp LOW level.  In order to obtain the desired voltage, the reference level provided by this register is calibrated using the PE_CAL register table. The PE_VCL_COR register reports the calibration-corrected value. Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------
        16:00 | VAL   | The PMU Low Voltage Clamp value.                                                                                  
              |       | Expected maximum positive and negative values for each instrument Mode prior to calibration:                      
              |       | M1      0x19bf1 = -12.5V, 0x640e = +12.5V                                                                         
              |       | M2      0x1effe = -2V, 0xc81e = +25V                                                                              
              |       | Writing this register with a value outside of the valid M1 and M2 ranges may produce saturation after calibration 
        ------+-------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_VREF_COR']='''

    0x0754:    PE_VREF_COR - Calibration-Corrected Version of PMU_VREF

        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware.                                                                             
              |          | 0 = user value is realized by hardware.                                                                                                            
              |          | 1 = user value is not realized by hardware.                                                                                                        
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VLD      | This bit indicates whether the VAL field is valid based on the VAL field of its corresponding REF register                                         
              |          | 0 = not valid, not match the REF register                                                                                                          
              |          | 1 = valid, match the REF register                                                                                                                  
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
           29 | UNF_OVF  | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.      
        ------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL      | Calibration-corrected version of the VAL field in the PE_VREF_REF register.                                                                        
              |          | The fixed-offsets used to translate the PE_FV_REF calibrated value to offset straight for the DAV FV0-# register for the two instrument modes are: 
              |          | M1      Fixed offset = 0x77ff                                                                                                                      
              |          | M2      Fixed offset = 0x17f1                                                                                                                      
              |          | The fixed offset value is added to the calibrated PE_FV_REF value to yield the PE_FV_COR value.                                                    
              |          | In Mode 1, the mid-range voltage for FV0-# is set to +1V so that an offset straight value of 0x8000 corresponds to +1V.                            
              |          | In Mode 2, the mid-range voltage for FV0-# is set to +13V so that an offset straight value of 0x8000 corresponds to +13V.                          
        ------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_VREF_REF']='''

    0x0750:    PE_VREF_REF - Active Load Commutation Voltage

        Calibration-corrected version of this register is reported in the PE_VREF_COR register.
        Readback of register should not be performed until STATUS.PE_BUSY is deasserted.

        ------+-------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------
        16:00 | VAL   | Active load commutation voltage.                                                                                  
              |       | Expected maximum positive and negative values for each instrument Mode prior to calibration:                      
              |       | M1      0x19bf1 = -12.5V, 0x640e = +12.5V                                                                         
              |       | M2      0x1effe = -2V, 0xc81e = +25V                                                                              
              |       | Writing this register with a value outside of the valid M1 and M2 ranges may produce saturation after calibration 
        ------+-------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RTC']='''

    0x026C:    RTC - Readback for Run Time Counter


        ------+-------+--------------------------------------------------------
          Bit | Name  | Description                                            
        ------+-------+--------------------------------------------------------
        19:00 | DAT   | Run Time Counter as recorded in seg log etc. lsb 500ns 
        ------+-------+-------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAMPLE_INT']='''

    0x0220:    SAMPLE_INT - Interval, in core 100MHz clock cycles, between successive raw ADC sample acquisitions during a capture.

        This register can be written with the number of PDIG3 core clock cycles (100MHz) between each raw ADC sample capture operation.  For example, a VAL setting of 500 means 500 core clock cycles, or  a period of 5 usec between conversions
        The SAMPLE_INT register is only relevant when operating with AVG_SIZE  and gt; 1 or MEASURE_SIZE  and gt; 1.
        The minimum value of the VAL field is selected by ADC_CFG as follows:
        40-channel mode (per segment): VAL has a minimum value of 286 (350Ksps)
        80-channel mode (per segment): VAL has a minimum value of 500 (200Ksps)

        ------+--------+--------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                              
        ------+--------+--------------------------------------------------------------------------------------------------------------------------
           17 | VAL_WE |                                                                                                                          
        ------+--------+--------------------------------------------------------------------------------------------------------------------------
        16:00 | VAL    | Number of core clock cycles to be used as the raw ADC sample interval.  Out of reset, default sample interval is 5 usec. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEG0STATS_MAXIOCTR']='''

    0x03FC:    SEG0STATS_MAXIOCTR - Max infifo and ReadAssembler records

        This is the only register in page 3.

        ------+---------------+-------------------------------------------------------------
          Bit | Name          | Description                                                 
        ------+---------------+-------------------------------------------------------------
           31 | SGS_RESET     | 1 - clears all counters                                     
        ------+---------------+-------------------------------------------------------------
        25:16 | SGS_RDAWRDCTR | Read assembler maximum pending word count value encountered 
        ------+---------------+-------------------------------------------------------------
        10:00 | SGS_INFWRDCTR | Cpu input fifo maximum pending word count in command queue  
        ------+---------------+------------------------------------------------------------- 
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
registry['help']['reg']['SQR_BIST_CSR']='''

    0x0370:    SQR_BIST_CSR - Sequencer RAM Built In Self Test Control and Status (SegZero only)


        ------+------------+------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                    
        ------+------------+------------------------------------------------------------------------------------------------
           04 | ERR        | BIST Error Flag. This is cleared upon the start of any BIST sequence.                          
        ------+------------+------------------------------------------------------------------------------------------------
           03 | DAT_SEL_WE |                                                                                                
        ------+------------+------------------------------------------------------------------------------------------------
        02:01 | DAT_SEL    | 0: Alternating Ones and Zeros - most stressful case for SSO                                    
              |            | 1: LFSR32 - random shift register for a low stress test of address uniqueness                  
              |            | 2: All zeros - used to clear the memory                                                        
              |            | 3: All ones - used to check for single bit failures in the memory                              
        ------+------------+------------------------------------------------------------------------------------------------
           00 | START      | Writing a one to this register will start an SDRAM BIST. This bit will auto-clear to zero      
              |            | upon completion, and can be used for polling purposes. While this bit is one, all other access 
              |            | to the SDRAM will be blocked by the BIST engine.                                               
        ------+------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SQR_BIST_DPTH']='''

    0x0374:    SQR_BIST_DPTH - Sequencer RAM Built In Self Test Depth (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        25:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against,       
              |       | in number of bytes, starting from address zero. To test the entire memory, the value should 
              |       | be set to 0x3FFFFFC.                                                                        
              |       | All SDRAM access if 4 bytes, therefore bits[1:0] are ignored and read 0.                    
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SQR_BIST_EADR']='''

    0x0378:    SQR_BIST_EADR - Sequencer RAM Built In Self Test Error Address (SegZero only)


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        25:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid 
              |       | only when the error bit in SQR_BIST_CSR is set.                                            
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SQR_BIST_EDAT']='''

    0x037C:    SQR_BIST_EDAT - Sequencer RAM Built In Self Test Error Bits (SegZero only)


        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        31:00 | BITS  | A value of one for any bit indicates a compare failure with the expected value. A value of   
              |       | zero indicates a good bit. This register is valid only when the error bit in SQR_BIST_CSR is 
              |       | set.                                                                                         
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SQR_CSR_ADR']='''

    0x0384:    SQR_CSR_ADR - Sequencer RAM IP CSR interface address (SegZero only)


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        15:00 | ADDR  | This sets the address for the next read or write transaction via the SQR_CSR_DAT register. 
              |       | See the Altera EMI_DDR_UG-2.1 document for register definitions.                           
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SQR_CSR_DAT']='''

    0x0388:    SQR_CSR_DAT - Sequencer RAM IP CSR interface data (SegZero only)


        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        31:00 | BITS  | A read or a write of this REGISTERED MAIL is passed on to the SDRAM IP using the address 
              |       | specified in SQR_CSR_ADR.                                                                
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SQR_ERR']='''

    0x0380:    SQR_ERR - Sequencer RAM Error Register


        ------+---------+------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                    
        ------+---------+------------------------------------------------------------------------------------------------
           11 | S4_DLY  | CPIN4 ONLY: The Seg 4 data sequencer start pulse was delayed one or more tick periods.         
              |         | This would be okay to occur at the start of a data sequencer mode, and bad if it occurs during 
              |         | the middle.                                                                                    
        ------+---------+------------------------------------------------------------------------------------------------
           10 | S3_DLY  | CPIN4 ONLY: The Seg 3 data sequencer start pulse was delayed one or more tick periods.         
              |         | This would be okay to occur at the start of a data sequencer mode, and bad if it occurs during 
              |         | the middle.                                                                                    
        ------+---------+------------------------------------------------------------------------------------------------
           09 | S4_TIM  | CPIN4 ONLY: A Seg4 start pulse was detected prior to a data valid, this will likely            
              |         | cause the data sequencer to fail                                                               
        ------+---------+------------------------------------------------------------------------------------------------
           08 | S3_TIM  | CPIN4 ONLY: A Seg3 start pulse was detected prior to a data valid, this will likely            
              |         | cause the data sequencer to fail                                                               
        ------+---------+------------------------------------------------------------------------------------------------
           04 | PLL_LCK | Sqram controller PLL loss of lock error detect latch. A high indicates that the PLL            
              |         | lost lock some time after it was locked.                                                       
        ------+---------+------------------------------------------------------------------------------------------------
           03 | S2_DLY  | The Seg 2 data sequencer start pulse was delayed one or more tick periods. This would be       
              |         | okay to occur at the start of a data sequencer mode, and bad if it occurs during the middle.   
        ------+---------+------------------------------------------------------------------------------------------------
           02 | S1_DLY  | The Seg 1 data sequencer start pulse was delayed one or more tick periods. This would be       
              |         | okay to occur at the start of a data sequencer mode, and bad if it occurs during the middle.   
        ------+---------+------------------------------------------------------------------------------------------------
           01 | S2_TIM  | A Seg2 start pulse was detected prior to a data valid, this will likely cause the data         
              |         | sequencer to fail                                                                              
        ------+---------+------------------------------------------------------------------------------------------------
           00 | S1_TIM  | A Seg1 start pulse was detected prior to a data valid, this will likely cause the data         
              |         | sequencer to fail                                                                              
        ------+---------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SQR_SG0_DPADR']='''

    0x03F0:    SQR_SG0_DPADR - Sequencer RAM Data Port Address (SegZero only)


        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        24:00 | ADR   | Dword hydrant address - this is the next address to be accessed via the SQR_SG0_DPDAT 
              |       | register. This register auto-increments +1 with each access to SQR_SG0_DPDAT.         
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SQR_SG0_DPDAT']='''

    0x03F4:    SQR_SG0_DPDAT - Sequencer RAM Data Port Data (SegZero only)


        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        31:00 | DATA  | Hydrant read data from the SDRAM controller. Address is determined by SQR_SG0_DPADR. 
        ------+-------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STATUS']='''

    0x0100:    STATUS - Global status register

        This register provides global indicators of capture status, PLL lock condition, and switch, DAC and ADC status flags.  Note that DAC2 is interchangeable with CDAC used in the hardware schematics and elsewhere in this document.

        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                                                                                                                                                                                                                                  
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | CAP_DONE        | Capture done                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | TGERR           | Timing Generator Error see TG_CSR                                                                                                                                                                                                                                                                                                                                                                                            
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | PSERR           | Pattern System Error see VGEN_CSR                                                                                                                                                                                                                                                                                                                                                                                            
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | CFLG            | Pattern CPU flag state from SEQ_STAT_FLG                                                                                                                                                                                                                                                                                                                                                                                     
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | F3              | Pattern Flag3 from SEQ_STAT_FLG                                                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | F2              | Pattern Flag2 from SEQ_STAT_FLG                                                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | F1              | Pattern Flag1 from SEQ_STAT_FLG                                                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | PDONE           | Pattern run done, from VGEN_CSR                                                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | INIT_SEQ        | Prime in progress, from VGEN_CSR                                                                                                                                                                                                                                                                                                                                                                                             
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | KAP             | Pattern is executing from KAP cache, set on entrance into KAP, from VGEN_CSR                                                                                                                                                                                                                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | BUSY            | Pattern executing from the segment order table, from VGEN_CSR                                                                                                                                                                                                                                                                                                                                                                
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | RUN_EN          | Pattern primed or running, from VGEN_CSR                                                                                                                                                                                                                                                                                                                                                                                     
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | PE_CAL_UNF_OVF  | ORed of UNF_OVF field of all PE_    _COR registers. A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value. This is a mirror of the sticky bit PE_CAL_UNF_OVF in the PE_CSR register.                                                                                                                                                  
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | ADC_CAL_UNF_OVF | ORed of UNF_OVF field of ADC_CAL_MODE register. A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.                                                                                                                                                                                                                                
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | PE_BUSY         | This bit is asserted high when the Pin Electronics control interface is in the process of updating the Pin Electronics configuration (GND_DGS switch, K_ADC switch, or K_PMU switch states, or PE ASIC registers). It is asserted high from when a PE register is written that results in a PE configuration update and is deasserted low when the configuration update is complete and all switches and DACs have settled.  
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SS_PEND         | ScanSoft Pending.  After the ADC_MODE (or ADC_CFG) register is written, the value is not shifted out to the ADC until the next Convert cycle.  Pending bits for each channel will be set from the time the ADC_MODE (or ADC_CFG) register is written until the SoftScan value is shifted to the ADC.  This bit is the logical OR of pending bits for each channel. A mirror of this bit is also in the MEASURE_CSR register. 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | ADC_PD_BUSY     | : Indicates that the ADCs are currently being released from a power-down or reset state.  The LTC2358-18 ADC's used in PD3x require a 10ms wake-up time after the ADC PD pin is released before a conversion may be initiated.This bit is a mirror of the ADC_PD_BUSY in the MEASURE_CSR register.                                                                                                                           
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | ADC_PD          | Indicates that the ADC's are currently in Power-down mode. This bit is a mirror of the ADC_PD in the MEASURE_CSR register                                                                                                                                                                                                                                                                                                    
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | TRIG_ERR        | Set when a trigger is received before processing of the previous trigger is complete.  Sticky bit.  This is a mirror of the TRIG_ERR bit in the MEASURE_CSR register.                                                                                                                                                                                                                                                        
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | DDR_INIT        | DDR initialization is complete and the DDR memory is available for storage operations.                                                                                                                                                                                                                                                                                                                                       
              |                 | 0 : DDR initialization NOT complete                                                                                                                                                                                                                                                                                                                                                                                          
              |                 | 1: DDR initiallzation complete                                                                                                                                                                                                                                                                                                                                                                                               
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | BIST_ERR        | Set to 1 to indicate that the DDR2 BIST engine detected an error when running DDR2 BIST tests.  This is a mirror of the ERR bit in the DDR_BIST_CSR register                                                                                                                                                                                                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | DAC0_RFLAG      | An active low output is asserted from the LTC2756 DAC when there is a power-on reset or clear event. Returns high when an update command is asserted.                                                                                                                                                                                                                                                                        
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | DAC0_CLR        | Asserts an active low asynchronous clear pulse to the LTC2756 DAC.                                                                                                                                                                                                                                                                                                                                                           
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | CNV_ERR         | Set when an ADC_CNV pulse is received before the previous convert cycle (Tconv +Tacq+ Tquiet) has completed. This is a mirror of the CNV_ERR sticky-bit in the MEASURE_CSR register..                                                                                                                                                                                                                                        
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | CHSW_PENDING    | Indicates that the channel switch state registers have been modified but the switch devices themselves have not yet been updated.  This is a mirror of the CHSW_CSR register PENDING bit.                                                                                                                                                                                                                                    
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | CHSW_BUSY       | Indicates that a channel switch update is currently being written to the switch devices and that the switch device state has not yet settled.  This is a mirror of the CHSW_CSR register BUSY bit.                                                                                                                                                                                                                           
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CPSW_PENDING    | Indicates that the calibration/PMU/DCV switch state registers have been modified but the switch devices themselves have not yet been updated.  This is a mirror of the CPSW_CSR register PENDING bit.                                                                                                                                                                                                                        
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | CPSW_BUSY       | Indicates that a calibration switch update is currently being written to the switch devices and that the switch device state has not yet settled.  This is a mirror of the CPSW_CSR register BUSY bit.                                                                                                                                                                                                                       
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DAC0_BUSY       | Set to 1 to indicate that DAC0 is currently being programmed, or that its output level has not yet settled as a result of a write to the DAC0_LVL register.  This is a mirror of the BUSY bit in the DAC0_STIME register.                                                                                                                                                                                                    
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PMU_SPI_BUSY    | Logical OR of all PMU SPI Busy signals. Indicates when PMU SPI operation is in progress.                                                                                                                                                                                                                                                                                                                                     
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | MEASURE_BUSY    | Indicates that measurements and/or raw ADC sample captures are currently in-progress. 0: Capture in progress.  1: No capture in progress.  This is a mirror of the MEASURE_CSR register BUSY bit.                                                                                                                                                                                                                            
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | PLL_ERR         | 100MHz FPGA input clock PLL lock status. 0: PLL has not lost lock locked. 1: PLL lost lock.  Sticky bit.  Can be cleared by software.  IMPORTANT NOTE: THIS BIT WILL ALWAYS READ BACK 0.                                                                                                                                                                                                                                     
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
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
registry['help']['reg']['TRIG_CNT']='''

    0x0208:    TRIG_CNT - Count of the number of triggers since the instrument was ARM'd

        Provides a count of the number of triggers received since the last ARM.  Gets cleared when the ARM bit in the MEASURE_CSR register is set to 1, having been disabled (0).  VAL can also can be cleared by a software write from the CPU.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------
        17:00 | VAL   | Number of triggers received since the last ARM event (when the ARM bit in the MEASURE_CSR is set to 1).  Can be cleared by CPU at any time. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRIG_DLY']='''

    0x021C:    TRIG_DLY - Number of core 100MHz clock cycles inserted between a trigger event and the convert pulse resynchronization interval (as set by the contents of the CNV_RESYNC_INT register) .

        This register can be written with the number of PDIG3 core clock cycles (100MHz) to elapse following a trigger before the first raw ADC sample is taken.  It is limited by software to a maximum of 7.9usec following a trigger.

        ------+--------+-----------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                           
        ------+--------+-----------------------------------------------------------------------------------------------------------------------
           31 | EN_WE  |                                                                                                                       
        ------+--------+-----------------------------------------------------------------------------------------------------------------------
           30 | EN     | Enable post-trigger delay before first sample.                                                                        
              |        | 0: Ignore the VAL value and have no delay.                                                                            
              |        | 1: Insert VAL core clock cycles before the first raw ADC sample is taken                                              
              |        | (does not include the fixed delay for conversion resynchronization.                                                   
        ------+--------+-----------------------------------------------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                                                       
        ------+--------+-----------------------------------------------------------------------------------------------------------------------
        12:00 | VAL    | Number of core clock cycles to be inserted between a trigger being received and the first raw ADC sample being taken. 
        ------+--------+----------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRIG_SIZE']='''

    0x0204:    TRIG_SIZE - Number of triggers to be acted on since the last ARM.

        Specifies the number of triggers to be received in a measurement sequence.  After an ARM event when TRIG_CNT == TRIG_SIZE, and the last measurement or sample has been taken, ARM will be cleared, the MEASURE_CSR BUSY bit will go low, and the FPGA will return to the idle state.

        ------+-------+--------------------------------------------------------------
          Bit | Name  | Description                                                  
        ------+-------+--------------------------------------------------------------
        17:00 | VAL   | Number of triggers to be received in a measurement sequence. 
        ------+-------+-------------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                 |  Address | Description                                                                                                                                                                   
---------------------+ ---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
ADCREF_SW            |  0x050c  | Controls ADC reference                                                                                                                                                        
ADC_CAL              |  0x023c  | Measure ADC Calibration co-efficient  hydrant                                                                                                                                 
ADC_CAL_MODE         |  0x0244  | ADC calibration mode select                                                                                                                                                   
ADC_CAL_P            |  0x0240  | Measure ADC Calibration co-efficient hydrant Pointer                                                                                                                          
ADC_CFG              |  0x0230  | ADC configuration register                                                                                                                                                    
ADC_RAW_DAT          |  0x0248  | Raw ADC data                                                                                                                                                                  
AVG_CNT              |  0x0218  | Number of samples taken for the current measurement.                                                                                                                          
AVG_SIZE             |  0x0214  | Number of raw ADC samples to average, for each channel, to produce each measurement.                                                                                          
CALBUS               |  0x0020  | CSR for CALBUS control and timer                                                                                                                                              
CHSW_CSR             |  0x0500  | Control  and amp; Status for Channel Switch Control                                                                                                                           
CHSW_PREV            |  0x0508  | Previous contents of 160-bit shift chain.                                                                                                                                     
CHSW_STATE           |  0x0504  | Switch Control of 160-bit shift chain to connect ADC or PMU to DUT                                                                                                            
CH_ACC               |  0x0234  | Channel averaging accumulator hydrant memory.                                                                                                                                 
CH_ACC_P             |  0x0238  | Channel averaging accumulator hydrant pointer                                                                                                                                 
CKR_RST              |  0x0018  | Generate global and downstream reset                                                                                                                                          
CNV_RESYNC_INT       |  0x022c  | Delay following a trigger before the next ADC conversion is performed.                                                                                                        
CONTROL              |  0x0104  | Global control register                                                                                                                                                       
CPSW_CSR             |  0x0400  | Initiates configuration of the three, 8-part calibration/PMU switch devices.  Also, provides a busy indicator status bit and a switch state status bit.                       
CPSW_PREV0           |  0x0414  | Switch state read back as a result of the last switch programming operation for CPSW_ST0 and CPSW_ST1 switches.                                                               
CPSW_PREV1           |  0x0418  | Switch state read back as a result of the last switch programming operation for CPSW_ST2 and CPSW_ST3 switches.                                                               
CPSW_ST0             |  0x0404  | Switch state 0 (ADG5414 analog switches).                                                                                                                                     
CPSW_ST1             |  0x0408  | Switch state 1 (ADG5414 switches)                                                                                                                                             
CPSW_ST2             |  0x040c  | Switch state 2 (ADG5414 switches)                                                                                                                                             
CPSW_ST3             |  0x0410  | Switch state 3 (ADG1414 switches)                                                                                                                                             
DAC0_LVL             |  0x0300  | Set DAC0 output level. (LTC2756)                                                                                                                                              
DAC0_READ            |  0x0308  | Contains the code data read back from the DAC0 every time DAC0_LVL is written.                                                                                                
DAC0_STIME           |  0x0304  | Settling time for DAC                                                                                                                                                         
DCSYNC_CLK           |  0x001c  | CLK_DCSYNC Frequency Setting                                                                                                                                                  
DCSYNC_CLK2          |  0x0024  | Dual CLK_DCSYNC Phase and Frequency setting                                                                                                                                   
DDRDAT               |  0x0620  | External Memory Measurement data read hydrant                                                                                                                                 
DDRDAT_P             |  0x0624  | External memory DDRDAT hydrant pointer and number of measurement items to be read for each channel.                                                                           
EFAILRTD             |  0x02f4  | Eent Fail bit round Trip delay                                                                                                                                                
EFAILXP              |  0x02f0  | Event Fail bit crosspoint                                                                                                                                                     
ELOGTRG              |  0x0228  | Event Log trigger control                                                                                                                                                     
ELTRG_HO             |  0x0230  | Event Log Trigger hold off value                                                                                                                                              
EMSYNC_OP            |  0x0208  | Master Sync pulse Operation                                                                                                                                                   
ERTC                 |  0x0270  | Readback of Event Run Time Counter                                                                                                                                            
ERXLOG               |  0x0238  | Event Receiver Log Ram                                                                                                                                                        
ERXLOGFTR            |  0x0240  | Event RX Log Ram write filter                                                                                                                                                 
ERXLOG_P             |  0x023c  | Event RX Log Ram pointer                                                                                                                                                      
ERXLTMSK             |  0x0248  | Event RX Log Ram trigger mask                                                                                                                                                 
ERXLTRG              |  0x0244  | Event RX Log Ram trigger on value                                                                                                                                             
ERX_CSR              |  0x0204  | Event Receiver control                                                                                                                                                        
ERX_ECTR             |  0x0210  | Event Receiver Error Counter                                                                                                                                                  
ERX_EDAT             |  0x0214  | Event Receiver Error Data                                                                                                                                                     
ERX_SOC              |  0x020c  | Event Receiver stop on error count                                                                                                                                            
ETFRCERR             |  0x0220  | Event Transmit PRBS value for error injection                                                                                                                                 
ETFRCXOR             |  0x0224  | Event Transmit PRBS XOR field                                                                                                                                                 
ETPRBS               |  0x021c  | Event Transmit PRBS start value                                                                                                                                               
ETST_CSR             |  0x0218  | Event TX/RX test control                                                                                                                                                      
ETXLOG               |  0x0250  | Event Transmitter Log Ram                                                                                                                                                     
ETXLOGFTR            |  0x0258  | Event TX Log Ram write filter                                                                                                                                                 
ETXLOG_P             |  0x0254  | Event TX Log Ram pointer                                                                                                                                                      
ETXLTMSK             |  0x0260  | Event TX Log Ram trigger mask                                                                                                                                                 
ETXLTRG              |  0x025c  | Event TX Log Ram trigger on value                                                                                                                                             
ETX_CSR              |  0x0200  | Event transmitter control                                                                                                                                                     
EV1DBG               |  0x0264  | Event Interface for Segment 1 Debug                                                                                                                                           
EV1FRMCTR            |  0x027c  | Frame Event Counter for segment 1 slave                                                                                                                                       
EV2DBG               |  0x0268  | Event Interface for Segment 2 Debug                                                                                                                                           
EV2FRMCTR            |  0x0280  | Frame Event Counter for segment 2 slave                                                                                                                                       
EV3DBG               |  0x02f8  | Event Interface for Segment 3 Debug                                                                                                                                           
EV3FRMCTR            |  0x02e8  | Frame Event Counter for segment 3 slave                                                                                                                                       
EV4DBG               |  0x02fc  | Event Interface for Segment 4 Debug                                                                                                                                           
EV4FRMCTR            |  0x02ec  | Frame Event Counter for segment 4 slave                                                                                                                                       
EVDONE_DBG           |  0x0278  | Readback of the segment shared done flags                                                                                                                                     
EVFRM_DBG            |  0x0274  | Readback of the segment shared frame flags                                                                                                                                    
FPGA_REV             |  0x00fc  | FPGA Revision                                                                                                                                                                 
GLBPWRSEG1           |  0x0510  | Global Switch control (SEG1 only)                                                                                                                                             
ILA_CSR              |  0x1f00  | ILA Control and Status                                                                                                                                                        
ILA_DAT              |  0x1f08  | ILA Capture ram data                                                                                                                                                          
ILA_DAT_P            |  0x1f04  | ILA Capture ram Pointer                                                                                                                                                       
ILA_TRG_HO           |  0x1f18  | ILA Trigger Hold Off                                                                                                                                                          
ILA_TRG_LOC          |  0x1f0c  | ILA Trigger Location                                                                                                                                                          
ILA_TRG_MSK          |  0x1f14  | ILA Trigger data Mask                                                                                                                                                         
ILA_TRG_VAL          |  0x1f10  | ILA Trigger data Value                                                                                                                                                        
IPP_LOG_CMP0         |  0x0308  | IPP TLP Log Trigger Compare DW0 (SegZero only)                                                                                                                                
IPP_LOG_CMP1         |  0x030c  | IPP TLP Log Trigger Compare DW1 (SegZero only)                                                                                                                                
IPP_LOG_CMP2         |  0x0310  | IPP TLP Log Trigger Compare DW2 (SegZero only)                                                                                                                                
IPP_LOG_CMP3         |  0x0314  | IPP TLP Log Trigger Compare DW3 (SegZero only)                                                                                                                                
IPP_LOG_CSR          |  0x0300  | IPP TLP Log Capture Setup (SegZero only)                                                                                                                                      
IPP_LOG_FILT         |  0x0304  | IPP TLP Log Capture Filter (SegZero only)                                                                                                                                     
IPP_LOG_MSK0         |  0x0318  | IPP TLP Log Trigger Mask DW0 (SegZero only)                                                                                                                                   
IPP_LOG_MSK1         |  0x031c  | IPP TLP Log Trigger Mask DW1 (SegZero only)                                                                                                                                   
IPP_LOG_MSK2         |  0x0320  | IPP TLP Log Trigger Mask DW2 (SegZero only)                                                                                                                                   
IPP_LOG_MSK3         |  0x0324  | IPP TLP Log Trigger Mask DW3 (SegZero only)                                                                                                                                   
IPP_LOG_PTR          |  0x0328  | IPP TLP Log Read  and amp; Write Addresses (SegZero only)                                                                                                                     
IPP_LOG_RDAT         |  0x0330  | IPP TLP Log Read Data (SegZero only)                                                                                                                                          
IPP_PKT_ERR          |  0x0334  | IPP Packet Error Status                                                                                                                                                       
ITR_CTL              |  0x0144  | Interrupt Control Register                                                                                                                                                    
MEASURE_CNT          |  0x0210  | Number of measurements captured for each channel since the last trigger.                                                                                                      
MEASURE_CSR          |  0x0200  | Control and status register for measurement operations                                                                                                                        
MEASURE_SIZE         |  0x020c  | Number of measurements to be taken for each channel, for each trigger.                                                                                                        
MEMDAT               |  0x0224  | Internal Memory Measurement data read hydrant                                                                                                                                 
MEMDAT_P             |  0x0228  | Internal memory MEMDAT hydrant pointer and number of measurement items to be read for each channel.                                                                           
MIR_CPUL             |  0x0148  | Memory Request Write Address (lower 32-bits)                                                                                                                                  
MIR_CPUU             |  0x014c  | Memory Request Write Address (upper 32-bits)                                                                                                                                  
OPA_LOG_CMP0         |  0x0340  | OPA TLP Log Trigger Compare DW0 (SegZero only)                                                                                                                                
OPA_LOG_CMP1         |  0x0344  | OPA TLP Log Trigger Compare DW1 (SegZero only)                                                                                                                                
OPA_LOG_CMP2         |  0x0348  | OPA TLP Log Trigger Compare DW2 (SegZero only)                                                                                                                                
OPA_LOG_CMP3         |  0x034c  | OPA TLP Log Trigger Compare DW3 (SegZero only)                                                                                                                                
OPA_LOG_CSR          |  0x0338  | IPP TLP Log Capture Setup (SegZero only)                                                                                                                                      
OPA_LOG_FILT         |  0x033c  | OPA TLP Log Capture Filter (SegZero only)                                                                                                                                     
OPA_LOG_MSK0         |  0x0350  | OPA TLP Log Trigger Mask DW0 (SegZero only)                                                                                                                                   
OPA_LOG_MSK1         |  0x0354  | OPA TLP Log Trigger Mask DW1 (SegZero only)                                                                                                                                   
OPA_LOG_MSK2         |  0x0358  | OPA TLP Log Trigger Mask DW2 (SegZero only)                                                                                                                                   
OPA_LOG_MSK3         |  0x035c  | OPA TLP Log Trigger Mask DW3 (SegZero only)                                                                                                                                   
OPA_LOG_PTR          |  0x0360  | OPA TLP Log Read  and amp; Write Addresses (SegZero only)                                                                                                                     
OPA_LOG_RDAT         |  0x0368  | OPA TLP Log Read Data (SegZero only)                                                                                                                                          
OPA_PKT_ERR          |  0x036c  | OPA Packet Error Status                                                                                                                                                       
PE_CAL               |  0x0738  | PE Levels Calibration Co-efficient Ram                                                                                                                                        
PE_CAL_P             |  0x073c  | PE Levels Calibration Co-efficient Ram Pointer                                                                                                                                
PE_CMP_VOH_COR       |  0x076c  | Calibration-Corrected Version of PMU_CMP_VOH                                                                                                                                  
PE_CMP_VOH_REF       |  0x0768  | DUT High Comparator Level                                                                                                                                                     
PE_CMP_VOL_COR       |  0x0774  | Calibration-Corrected Version of PMU_CMP_VOL                                                                                                                                  
PE_CMP_VOL_REF       |  0x0770  | DUT Low Comparator Level                                                                                                                                                      
PE_CSR               |  0x070c  | PE control and status                                                                                                                                                         
PE_DEBUG1            |  0x0798  | Virtual instrument (RL, AL, PMU) debug status                                                                                                                                 
PE_DEBUG2            |  0x079c  | State machine debug                                                                                                                                                           
PE_DEBUG3            |  0x07bc  | DCONUPD State machine debug                                                                                                                                                   
PE_DUT_CONNECT       |  0x077c  | DUT Connection and PE Configuration Control                                                                                                                                   
PE_FIH_COR           |  0x0720  | PE Force Current High Corrected Value                                                                                                                                         
PE_FIL_COR           |  0x0724  | PE Force Current Low Corrected Value                                                                                                                                          
PE_FI_REF            |  0x071c  | PE Force Current Reference Value                                                                                                                                              
PE_FV0_STIME         |  0x07b4  | PMU ADIC FV0-# DAC settling times hydrant                                                                                                                                     
PE_FV0_STIME_P       |  0x07b8  | Address pointer for the PE_FV0_STIME hydrant                                                                                                                                  
PE_FV_COR            |  0x0718  | PE Force Voltage Corrected Value                                                                                                                                              
PE_FV_REF            |  0x0714  | PE Force Voltage Reference Value                                                                                                                                              
PE_HW_CFG            |  0x074c  | Mirrors a subset of settings currently implemented in PE                                                                                                                      
PE_ICLAMPH_COR       |  0x0748  | PE Current Clamp (High) Corrected Value                                                                                                                                       
PE_ICLAMPL_COR       |  0x0744  | PE Current Clamp (Low) Corrected Value                                                                                                                                        
PE_ICLAMP_REF        |  0x0740  | PE Current Clamp                                                                                                                                                              
PE_ISINK_COR         |  0x075c  | Calibration-Corrected Version of PMU_ISINK                                                                                                                                    
PE_ISINK_REF         |  0x0758  | Active Load Sink Current                                                                                                                                                      
PE_ISNK_COEFF_THRSH  |  0x07cc  | ISINK Coefficient Threshold                                                                                                                                                   
PE_ISNK_STIME        |  0x07ac  | PMU ASIC Isink-# DAC settling times hydrant                                                                                                                                   
PE_ISNK_STIME_P      |  0x07b0  | Address pointer for the PE_ISNK_STIME hydrant                                                                                                                                 
PE_ISOURCE_COR       |  0x0764  | Calibration-Corrected Version of PMU_ISOURCE                                                                                                                                  
PE_ISOURCE_REF       |  0x0760  | Active Load Source Current                                                                                                                                                    
PE_ISRC_COEFF_THRSH  |  0x07c8  | ISOURCE Coefficient Threshold                                                                                                                                                 
PE_ISRC_STIME        |  0x07a4  | PMU ASIC Isource-# DAC settling times hydrant                                                                                                                                 
PE_ISRC_STIME_P      |  0x07a8  | Address pointer for the PE_ISRC_STIME hydrant                                                                                                                                 
PE_MSTR_DAC_LOOKUP   |  0x07c0  | Lookup Table for DAC to adjust for nonlinearity                                                                                                                               
PE_MSTR_DAC_LOOKUP_P |  0x07c4  | Lookup Table address pointer                                                                                                                                                  
PE_PMU_MEASURE       |  0x0780  | PMU Configuration (GND_DGS_DIRTY)                                                                                                                                             
PE_RLOAD             |  0x0778  | Resistive Load Value                                                                                                                                                          
PE_RLOADIH_COR       |  0x0788  | Calibration-corrected High version of PE_RLOADI_REF                                                                                                                           
PE_RLOADIL_COR       |  0x078c  | Calibration-corrected Low version of PE_RLOADI_REF                                                                                                                            
PE_RLOADI_REF        |  0x0784  | PE Current Clamp when the Resistive Load is FG                                                                                                                                
PE_RNG               |  0x0710  | PE Measure ranges for current and voltage                                                                                                                                     
PE_SPI_CMD           |  0x0700  | PE SPI Command                                                                                                                                                                
PE_SPI_RDAT          |  0x0708  | PE SPI Read data                                                                                                                                                              
PE_SPI_WDAT          |  0x0704  | PE SPI Write data                                                                                                                                                             
PE_STIME1            |  0x0790  | Switch settling times                                                                                                                                                         
PE_STIME_GND_DGS     |  0x07a0  | GND_DGS switch settling time                                                                                                                                                  
PE_VCH_COR           |  0x072c  | PE Voltage Clamp High Corrected Value                                                                                                                                         
PE_VCH_REF           |  0x0728  | PE FI mode Voltage Clamp High Reference Value                                                                                                                                 
PE_VCL_COR           |  0x0734  | PE Voltage Clamp LOW Corrected Value                                                                                                                                          
PE_VCL_REF           |  0x0730  | PE FI mode Voltage Clamp Low Reference Value                                                                                                                                  
PE_VREF_COR          |  0x0754  | Calibration-Corrected Version of PMU_VREF                                                                                                                                     
PE_VREF_REF          |  0x0750  | Active Load Commutation Voltage                                                                                                                                               
RTC                  |  0x026c  | Readback for Run Time Counter                                                                                                                                                 
SAMPLE_INT           |  0x0220  | Interval, in core 100MHz clock cycles, between successive raw ADC sample acquisitions during a capture.                                                                       
SEG0STATS_MAXIOCTR   |  0x03fc  | Max infifo and ReadAssembler records                                                                                                                                          
SEG0_CTL             |  0x0010  | Segment 0 control register                                                                                                                                                    
SEG0_STATL           |  0x0008  | Segment Status (lower 32-bits)                                                                                                                                                
SEG0_STATU           |  0x000c  | Segment Status (upper 32-bits)                                                                                                                                                
SEG_DIAG             |  0x0000  | Tag and Delay Accum value                                                                                                                                                     
SQR_BIST_CSR         |  0x0370  | Sequencer RAM Built In Self Test Control and Status (SegZero only)                                                                                                            
SQR_BIST_DPTH        |  0x0374  | Sequencer RAM Built In Self Test Depth (SegZero only)                                                                                                                         
SQR_BIST_EADR        |  0x0378  | Sequencer RAM Built In Self Test Error Address (SegZero only)                                                                                                                 
SQR_BIST_EDAT        |  0x037c  | Sequencer RAM Built In Self Test Error Bits (SegZero only)                                                                                                                    
SQR_CSR_ADR          |  0x0384  | Sequencer RAM IP CSR interface address (SegZero only)                                                                                                                         
SQR_CSR_DAT          |  0x0388  | Sequencer RAM IP CSR interface data (SegZero only)                                                                                                                            
SQR_ERR              |  0x0380  | Sequencer RAM Error Register                                                                                                                                                  
SQR_SG0_DPADR        |  0x03f0  | Sequencer RAM Data Port Address (SegZero only)                                                                                                                                
SQR_SG0_DPDAT        |  0x03f4  | Sequencer RAM Data Port Data (SegZero only)                                                                                                                                   
STATUS               |  0x0100  | Global status register                                                                                                                                                        
TAGDELAY             |  0x0004  | Diag 32bit debug register                                                                                                                                                     
TRIG_CNT             |  0x0208  | Count of the number of triggers since the instrument was ARM'd                                                                                                                
TRIG_DLY             |  0x021c  | Number of core 100MHz clock cycles inserted between a trigger event and the convert pulse resynchronization interval (as set by the contents of the CNV_RESYNC_INT register) .
TRIG_SIZE            |  0x0204  | Number of triggers to be acted on since the last ARM.                                                                                                                         
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_PD3x/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
