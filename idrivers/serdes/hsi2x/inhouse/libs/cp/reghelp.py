#!/usr/bin/python3
# Tue May 14 17:51:55 2019
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['ADC_ACCUM']='''

    0x0404:    ADC_ACCUM - PMU ADC accumulator read back

        This register is used to read accumulated PMU voltages/currents measured by the ADC.
        The 18-bit ADC_read field contains the two's complement representation of the measure voltage or current. This field is updated throughout the measurement process and will not be complete until the BUSY field transitions to deasserted.A read of this register will return the partial accumulated value.
        The following are the ADC_read codes for the Voltage Measure using the external ADC.
        0x1FFFF = and gt; 10V
        0x0000 = and gt; 0V
        0x20000 = and gt; -10V
        The Calibration Co-efficient range for C0 will also have the same codes as above.
        For Current Measure, the LSB value for IR0 range is fixed at 762.94pA and any correction will be handled by the Calibration co-efficents C0 and C1.
        The following are the codes for IR0 range.:
        0x1FFFF = and gt; 100uA
        0x0000 = and gt; 0uA
        0x20000 = and gt; -100uA
        The IR0 co-efficient range for C0 will have the same codes as above.
        IRANGE, IR1, IR2, IR3 and IR4 will have similar codes with lsb of 7.6294nA, 76.294nA, 762.94nA and 7.6294uA.

        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF     | A "1" in this field indicates at least one of the individual calibrated values was larger than 18 bits and saturated at the min or max value.         
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | TRIGGERED   | A "1" in this field indicates the requested measurement was collected and stored in the ADC Read field. A Write to this bit field will clear the bit. 
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | ADC_READ_WE | WE [28:0]                                                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
        28:00 | ADC_READ    | Two's complement code representation of measured voltage or current(accumulated result)                                                               
              |             | Measure Value = ADC_read*LSB + VMIN                                                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CAL']='''

    0x0408:    ADC_CAL - PMU ADC Calibration co-efficient Ram

        This register contains the 18-bit coefficients for linearizing the ADC Voltage/Current Measurements. Each level has 4 coefficients which are applied c0 +c1*Ref + c2*REF^2 + c3*REF^3. For the Common mode cal only 1 coefficient(c1) is provided for common mode correction.
        It is used to guarantee the encoding of PMU_ADC MEASURED when measuring a voltage or when measuring a current without regard to errors introduced by the common mode performance of the PMU.
        If ADC_CAL_INH=1 in ADC_CAL_MODE register, the polynomial correction to the measured value will be bypassed.
        PMU_ADC_CAL_CM register is used for setting common mode correction when measuring current.
        If ADC_CAL_CM_INH = 0 in ADC_CAL_MODE register, the Common Mode corrections are applied to the   PMU_ADC_MEASURED value.
        V_C0 : LSB is 20V/(2^18) = 76.294uV.
        0x1FFFF: 10V
        0x0000: 0V
        0x20000: -10V
        IR0_C0: LSB is 762.94pA
        0x1FFFF: 10uA
        0x0000: 0A
        0x20000: -10uA
        IR1_C0: LSB is 7.6294nA
        IR2_C0: LSB is 76.294nA
        IR3_C0: LSB is 762.94nA
        IR4_C0: LSB is 7.6294uA
        C1 : LSB is 1/ 2^(17)
        0x0000 = gain 0
        0x10000 = gain 0.5
        0x20000 = gain 1.0
        0x3FFFF = gain 2.0  -  LSB
        C2 : LSB is 1 / (2^34 * C0_LSB)
        0x1FFFF = gain is +131071*(1/(2^34 * C0_LSB))
        0x00000 = gain is 0
        0x20000 = gain is -131072*(1/(2^34 * C0_LSB))
        C3 : LSB is 1 / (2^51 * C0_LSB^2)
        0x1FFFF = gain is +131071*(1/(2^51 * C0_LSB^2))
        0x00000 = gain is 0
        0x20000 = gain is -131072*(1/(2^51 * C0_LSB^2))
        The calibration formula is as follows
        x1 = reference
        Vcal= c0 + ((c1*x1) and gt; and gt;17)  +  ((c2*x1*X1) and gt; and gt;34) + ((c3*x1*x1*x1) and gt; and gt;51) + ((FV_REF*CMC) and gt; and gt;17)
        The CMC resolution is as follows,
        Range 0 :  Current Meas range +/- 4uA == and gt; LSB = 762.94pA
        FV LSB = 183.1uV
        762.94pA =183.1uV * 131072 * CMC_LSB
        CMC_LSB = 0.0318e-9 A/V
        Range 1 :  Current Meas range +/- 40uA == and gt; LSB = 7.6294nA
        FV LSB = 183.1uV
        7.6294nA =183.1uV * 131072* CMC_LSB
        CMC_LSB = 0.318e-9 A/V
        Range 2 :  Current Meas range +/- 400uA == and gt; LSB = 76.294nA
        FV LSB = 183.1uV
        76.294nA =183.1uV * 131072* CMC_LSB
        CMC_LSB = 3.18e-9 A/V
        Range 3 :  Current Meas range +/- 4mA == and gt; LSB = 762.94nA
        FV LSB = 183.1uV
        762.94nA =183.1uV * 131072* CMC_LSB
        CMC_LSB = 0.0318e-6 A/V
        Range 4 :  Current Meas range +/- 40mA == and gt; LSB = 7.6294uA
        FV LSB = 183.1uV
        7.6294uA =183.1uV * 131072* CMC_LSB
        CMC_LSB = 0.318e-6 A/V

        ------+--------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                       
        ------+--------+-------------------------------------------------------------------------------------------------------------------
        17:00 | CALDAT | Calibration Coefficient                                                                                           
              |        | 0-3: apply to MV (c0,c1,c2,c3)                                                                                    
              |        | 4-7: apply to MI IR0  (c0,c1,c2,c3)                                                                               
              |        | 8-11: apply to MI IR1 (c0,c1,c2,c3)                                                                               
              |        | 12-15: apply to MI IR2 (c0,c1,c2,c3)                                                                              
              |        | 16-19: apply to MI IR3 (c0,c1,c2,c3)                                                                              
              |        | 20:23: apply to MI IR4 (c0,c1,c2,c3)                                                                              
              |        | 24: apply to CM correction MI IR0 (c1)                                                                            
              |        | 25: apply to CM correction MI IR1 (c1)                                                                            
              |        | 26: apply to CM correction MI IR2 (c1)                                                                            
              |        | 27: apply to CM correction MI IR3 (c1)                                                                            
              |        | 28: apply to CM correction MI IR4 (c1)                                                                            
              |        | The MODE, RANGE, and LSB columns list the values for V_C0, IR0_C0, IR1_C0, IR2_C0, IR3_C0, IR4_C0, C1, C2 and C3. 
              |        | The LSB column for higher orders:                                                                                 
              |        | C1: 1/(2**17)                                                                                                     
              |        | C2: 1/((2**34) *C0_LSB)                                                                                           
              |        | C3: 1/((2**51)*C0_LSB**2)                                                                                         
        ------+--------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CAL_MODE']='''

    0x041C:    ADC_CAL_MODE - ADC calibration mode select


        ------+-------------------+------------------------------------------------
          Bit | Name              | Description                                    
        ------+-------------------+------------------------------------------------
           03 | ADC_CAL_INH_WE    |                                                
        ------+-------------------+------------------------------------------------
           02 | ADC_CAL_INH       | Bypass Calibration on ADC measurement          
              |                   | 0: Calibration enabled on PMU_ADC measurement  
              |                   | 1: Calibration bypassed on PMU_ADC measurement 
        ------+-------------------+------------------------------------------------
           01 | ADC_CAL_CM_INH_WE |                                                
        ------+-------------------+------------------------------------------------
           00 | ADC_CAL_CM_INH    | Bypass ADC Common mode correction              
        ------+-------------------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['ADC_CAL_P']='''

    0x040C:    ADC_CAL_P - PMU ADC Calibration co-efficient Ram Pointer

        This register contains the ram pointer for ADC_CAL

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | ADR   | Pointer to ADC_CAL Ram. Auto-incs on each access to ADC_CAL register and wraps back to 0 on last read. Values above 29 will be same as writing 0. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CSR']='''

    0x0400:    ADC_CSR - PMU ADC Control register

        This register is used to control the averaging of ADC data samples. If multiple pin resources are selected, the FPGA will handle sequencing through the pin list and collecting all the ADC measurements. The FPGA state machine is also responsible in routing the correct PE channel to ADC input.

        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                   
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | DBG_RANGE_WE |                                                                                                                                                                                                                               
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | DBG_RANGE    | Debug access to set FPGA output to ADC for range that goes to all ADC. NOT FOR SW USE.                                                                                                                                        
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | DBG_OS_WE    |                                                                                                                                                                                                                               
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        28:26 | DBG_OS       | Debug access to set oversampling output of FPGA that goes to all ADC. NOT FOR SW USE.                                                                                                                                         
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | ABORT        | Abort the current ADC measurement collection process for all pins. The results will be invalid.                                                                                                                               
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | GO           | Start collecting ADC samples and accumulating. Clears current data accumulators. See LVL_STATUS.ADC_BUSY which indicates requested samples have been collected (2.5us *SMPL).                                                 
              |              | Pin resource group must be set to collect the measurement from a single channel or multiple channels, the resource field will be used by the FPGA state machine to sequence through the pin list.                             
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | SMPL_WE      | WE [9:0]                                                                                                                                                                                                                      
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | SMPL         | Number of samples to collect and accumulate over before presenting a result. A value of 0 specifies a single conversion which implies that no accumulation is done; value of 1023 will generate 1024 accumulated conversions. 
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_MEAS']='''

    0x0410:    ADC_MEAS - ADC Raw Measure RAM Data

        ADC_MEAS_P register auto-increments upon every write or read to/from this register.

        ------+-------+-------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                         
        ------+-------+-------------------------------------------------------------------------------------
        17:00 | DAT   | ADC RAW MEASURE RAM Data                                                            
              |       | 20000 Hex:  -10 V (Vmin)                                                            
              |       | 1FFFF Hex: +10 V                                                                    
              |       | Resolution (Res) = 76.294 uV                                                        
              |       | Total Range = 20 V                                                                  
              |       | DAT = DAT(17:0) * Res                                                               
              |       | DAT = DAT(17:0) * 76.294 uV                                                         
              |       | For IR0:                                                                            
              |       | 1FFFF Hex: 10uA                                                                     
              |       | 0000 Hex: 0V                                                                        
              |       | 20000 Hex: -10uA                                                                    
              |       | The MODE, RANGE, and LSB columns list the values for V, IR0, IR1, IR2, IR3 and IR4. 
        ------+-------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_MEAS_P']='''

    0x0414:    ADC_MEAS_P - ADC Raw Measure RAM Index

        This register contains the index for the 1kx18 Block RAM containing the ADC Raw measurement data.
        It auto-increments upon every write or read to/from the ADC_MEAS register.
        It resets to 0 upon start of a new measurement and collects the measurement data based on the total samples listed in PMU_ADC register.
        This is not a runtime pointer. You cannot use this pointer to read back how many samples were captured.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | ADR   | Index to the ADC RAW MEASURE RAM. Auto-incs on each access to ADC_MEAS register and wraps back to 0 on last read. Values above 27 will be same as writing 0. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_MEAS_STIME']='''

    0x0418:    ADC_MEAS_STIME - ADC Measure Settling Time

        Register provides for programmable delay of ADC Measure settling time. The delay specifies the settling time after switching the analog multiplexer, PMU Monitor setup and before starting the next ADC sample.
        The default value is 100uS.
        Software does not set this value  -  it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default will be set for SW use.

        ------+-------+---------------------------------------------------
          Bit | Name  | Description                                       
        ------+-------+---------------------------------------------------
        23:00 | DLY   | Programmable delay for ADC Measure settling time. 
        ------+-------+--------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_0_STIME']='''

    0x0618:    CAL_RLY_0_STIME - Cal and Signal Relay Settling Timer SPI 0

        DC Cal SPI 0 relay settling timer value select.
        Software does not set this value  -  it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default will be set for SW use.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        19:00 | VAL   | Settling timer countdown value, in us 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_1_STIME']='''

    0x061C:    CAL_RLY_1_STIME - Cal and Signal Relay Settling Timer SPI 1

        Current value remaining for relay settling timer value.
        Software does not set this value  -  it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default will be set for SW use.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        19:00 | VAL   | Settling timer countdown value, in us 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_CAL_0']='''

    0x0604:    CAL_RLY_CAL_0 - DCV calibration relays

        This register provides access to cal load relay control SPI chain 0 on PMU module.

        ------+------------+--------------
          Bit | Name       | Description  
        ------+------------+--------------
           31 | EF1_F_WE   |              
        ------+------------+--------------
           30 | EF1_F      | None         
        ------+------------+--------------
           29 | EF2_F_WE   |              
        ------+------------+--------------
           28 | EF2_F      | None         
        ------+------------+--------------
           27 | EF3_F_WE   |              
        ------+------------+--------------
           26 | EF3_F      | None         
        ------+------------+--------------
           25 | EF4_F_WE   |              
        ------+------------+--------------
           24 | EF4_F      | None         
        ------+------------+--------------
           23 | EF5_F_WE   |              
        ------+------------+--------------
           22 | EF5_F      | None         
        ------+------------+--------------
           21 | EF6_F_WE   |              
        ------+------------+--------------
           20 | EF6_F      | None         
        ------+------------+--------------
           19 | EF7_F_WE   |              
        ------+------------+--------------
           18 | EF7_F      | None         
        ------+------------+--------------
           17 | EF8_F_WE   |              
        ------+------------+--------------
           16 | EF8_F      | None         
        ------+------------+--------------
           15 | EF9_F_WE   |              
        ------+------------+--------------
           14 | EF9_F      | None         
        ------+------------+--------------
           13 | EF10_F_WE  |              
        ------+------------+--------------
           12 | EF10_F     | None         
        ------+------------+--------------
           11 | SPARE1_WE  |              
        ------+------------+--------------
           10 | SPARE1     | None         
        ------+------------+--------------
           09 | SPARE2_WE  |              
        ------+------------+--------------
           08 | SPARE2     | None         
        ------+------------+--------------
           07 | R24P9_F_WE |              
        ------+------------+--------------
           06 | R24P9_F    | None         
        ------+------------+--------------
           05 | R100_F_WE  |              
        ------+------------+--------------
           04 | R100_F     | None         
        ------+------------+--------------
           03 | R499_F_WE  |              
        ------+------------+--------------
           02 | R499_F     | None         
        ------+------------+--------------
           01 | R2K37_F_WE |              
        ------+------------+--------------
           00 | R2K37_F    | None         
        ------+------------+-------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_CAL_0_PREV']='''

    0x0610:    CAL_RLY_CAL_0_PREV - Debug ONLY. Previous value of switch  -  shifted out on last `GO'

        Note: THIS IS NOT FOR SW USE, JUST FOR DEBUG
        This register provides access to the previous values for cal load relay control SPI chain 0 on PMU module after the load of new values has completed.

        ------+---------+--------------
          Bit | Name    | Description  
        ------+---------+--------------
           15 | EF1_F   | None         
        ------+---------+--------------
           14 | EF2_F   | None         
        ------+---------+--------------
           13 | EF3_F   | None         
        ------+---------+--------------
           12 | EF4_F   | None         
        ------+---------+--------------
           11 | EF5_F   | None         
        ------+---------+--------------
           10 | EF6_F   | None         
        ------+---------+--------------
           09 | EF7_F   | None         
        ------+---------+--------------
           08 | EF8_F   | None         
        ------+---------+--------------
           07 | EF9_F   | None         
        ------+---------+--------------
           06 | EF10_F  | None         
        ------+---------+--------------
           05 | SPARE1  | None         
        ------+---------+--------------
           04 | SPARE2  | None         
        ------+---------+--------------
           03 | R24P9_F | None         
        ------+---------+--------------
           02 | R100_F  | None         
        ------+---------+--------------
           01 | R499_F  | None         
        ------+---------+--------------
           00 | R2K37_F | None         
        ------+---------+-------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_CAL_1A']='''

    0x0608:    CAL_RLY_CAL_1A - DCV calibration relays. SPI1 LSB.

        This register provides access to first half of cal load relay control SPI chain 1 on PMU module.

        ------+------------------+--------------
          Bit | Name             | Description  
        ------+------------------+--------------
           31 | EF1_S_WE         |              
        ------+------------------+--------------
           30 | EF1_S            | None         
        ------+------------------+--------------
           29 | EF2_S_WE         |              
        ------+------------------+--------------
           28 | EF2_S            | None         
        ------+------------------+--------------
           27 | EF3_S_WE         |              
        ------+------------------+--------------
           26 | EF3_S            | None         
        ------+------------------+--------------
           25 | EF4_S_WE         |              
        ------+------------------+--------------
           24 | EF4_S            | None         
        ------+------------------+--------------
           23 | EF5_S_WE         |              
        ------+------------------+--------------
           22 | EF5_S            | None         
        ------+------------------+--------------
           21 | EF6_S_WE         |              
        ------+------------------+--------------
           20 | EF6_S            | None         
        ------+------------------+--------------
           19 | EF7_S_WE         |              
        ------+------------------+--------------
           18 | EF7_S            | None         
        ------+------------------+--------------
           17 | EF8_S_WE         |              
        ------+------------------+--------------
           16 | EF8_S            | None         
        ------+------------------+--------------
           15 | EF9_S_WE         |              
        ------+------------------+--------------
           14 | EF9_S            | None         
        ------+------------------+--------------
           13 | EF10_S_WE        |              
        ------+------------------+--------------
           12 | EF10_S           | None         
        ------+------------------+--------------
           11 | N2V25_RAW_WE     |              
        ------+------------------+--------------
           10 | N2V25_RAW        | None         
        ------+------------------+--------------
           09 | BDGS_WE          |              
        ------+------------------+--------------
           08 | BDGS             | None         
        ------+------------------+--------------
           07 | CAL_DAC_MUX_WE   |              
        ------+------------------+--------------
           06 | CAL_DAC_MUX      | None         
        ------+------------------+--------------
           05 | V4V75_TEMP_WE    |              
        ------+------------------+--------------
           04 | V4V75_TEMP       | None         
        ------+------------------+--------------
           03 | NEG2V25_TEMP_WE  |              
        ------+------------------+--------------
           02 | NEG2V25_TEMP     | None         
        ------+------------------+--------------
           01 | MONITOR_TO_HF_WE |              
        ------+------------------+--------------
           00 | MONITOR_TO_HF    | None         
        ------+------------------+-------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_CAL_1B']='''

    0x060C:    CAL_RLY_CAL_1B - DCV calibration relays. SPI1 MSB.

        This register provides access to second half of cal load relay control SPI chain 1 on PMU module.

        ------+------------------+--------------
          Bit | Name             | Description  
        ------+------------------+--------------
           31 | VLOW_2V375_WE    |              
        ------+------------------+--------------
           30 | VLOW_2V375       | None         
        ------+------------------+--------------
           29 | VLOW_GND_WE      |              
        ------+------------------+--------------
           28 | VLOW_GND         | None         
        ------+------------------+--------------
           27 | VLOW_NEG1V125_WE |              
        ------+------------------+--------------
           26 | VLOW_NEG1V125    | None         
        ------+------------------+--------------
           25 | GSEN_0V1_WE      |              
        ------+------------------+--------------
           24 | GSEN_0V1         | None         
        ------+------------------+--------------
           23 | R10K2_F_WE       |              
        ------+------------------+--------------
           22 | R10K2_F          | None         
        ------+------------------+--------------
           21 | R47K5_F_WE       |              
        ------+------------------+--------------
           20 | R47K5_F          | None         
        ------+------------------+--------------
           19 | R200K_F_WE       |              
        ------+------------------+--------------
           18 | R200K_F          | None         
        ------+------------------+--------------
           17 | R953K_F_WE       |              
        ------+------------------+--------------
           16 | R953K_F          | None         
        ------+------------------+--------------
           15 | R24P9_S_WE       |              
        ------+------------------+--------------
           14 | R24P9_S          | None         
        ------+------------------+--------------
           13 | R100_S_WE        |              
        ------+------------------+--------------
           12 | R100_S           | None         
        ------+------------------+--------------
           11 | R499_S_WE        |              
        ------+------------------+--------------
           10 | R499_S           | None         
        ------+------------------+--------------
           09 | R2K37_S_WE       |              
        ------+------------------+--------------
           08 | R2K37_S          | None         
        ------+------------------+--------------
           07 | R10K2_S_WE       |              
        ------+------------------+--------------
           06 | R10K2_S          | None         
        ------+------------------+--------------
           05 | R47K5_S_WE       |              
        ------+------------------+--------------
           04 | R47K5_S          | None         
        ------+------------------+--------------
           03 | R200K_S_WE       |              
        ------+------------------+--------------
           02 | R200K_S          | None         
        ------+------------------+--------------
           01 | R953K_S_WE       |              
        ------+------------------+--------------
           00 | R953K_S          | None         
        ------+------------------+-------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_CAL_1_PREV']='''

    0x0614:    CAL_RLY_CAL_1_PREV - Debug ONLY. Previous value of switch  -  shifted out on last `GO'

        Note: THIS IS NOT FOR SW USE, JUST FOR DEBUG
        This register provides access to the previous values for cal load relay control SPI chain 1 on PMU module after the load of new values has completed.

        ------+---------------+--------------
          Bit | Name          | Description  
        ------+---------------+--------------
           31 | EF1_S         | None         
        ------+---------------+--------------
           30 | EF2_S         | None         
        ------+---------------+--------------
           29 | EF3_S         | None         
        ------+---------------+--------------
           28 | EF4_S         | None         
        ------+---------------+--------------
           27 | EF5_S         | None         
        ------+---------------+--------------
           26 | EF6_S         | None         
        ------+---------------+--------------
           25 | EF7_S         | None         
        ------+---------------+--------------
           24 | EF8_S         | None         
        ------+---------------+--------------
           23 | EF9_S         | None         
        ------+---------------+--------------
           22 | EF10_S        | None         
        ------+---------------+--------------
           21 | N2V25_RAW     | None         
        ------+---------------+--------------
           20 | BDGS          | None         
        ------+---------------+--------------
           19 | CAL_DAC_MUX   | None         
        ------+---------------+--------------
           18 | V4V75_TEMP    | None         
        ------+---------------+--------------
           17 | NEG2V25_TEMP  | None         
        ------+---------------+--------------
           16 | MONITOR_TO_HF | None         
        ------+---------------+--------------
           15 | VLOW_2V375    | None         
        ------+---------------+--------------
           14 | VLOW_GND      | None         
        ------+---------------+--------------
           13 | VLOW_NEG1V125 | None         
        ------+---------------+--------------
           12 | GSEN_0V1      | None         
        ------+---------------+--------------
           11 | R10K2_F       | None         
        ------+---------------+--------------
           10 | R47K5_F       | None         
        ------+---------------+--------------
           09 | R200K_F       | None         
        ------+---------------+--------------
           08 | R953K_F       | None         
        ------+---------------+--------------
           07 | R24P9_S       | None         
        ------+---------------+--------------
           06 | R100_S        | None         
        ------+---------------+--------------
           05 | R499_S        | None         
        ------+---------------+--------------
           04 | R2K37_S       | None         
        ------+---------------+--------------
           03 | R10K2_S       | None         
        ------+---------------+--------------
           02 | R47K5_S       | None         
        ------+---------------+--------------
           01 | R200K_S       | None         
        ------+---------------+--------------
           00 | R953K_S       | None         
        ------+---------------+-------------- 
'''

#################################################################################
registry['help']['reg']['CAL_RLY_CTL']='''

    0x0600:    CAL_RLY_CTL - Global Relay Matrix control register with GO, INVALID, and BUSY bits for each SPI interface.

        This register provides control and status for updates to cal path relay matrixcontrol, DUT Safe switch and signal path relay control on the PMU module board and the DUT Connect relays of the main board.

        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                                                                                                                                                                                                                                    
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | CAL_0_BUSY    | Asserted high if CAL_0 SPI operation is in-progress and has not yet completed. Deasserted low when no SPI operation is in-progress.                                                                                                                                                                                                                                                                                                            
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | CAL_0_UPD_INV | Write `1' to this bit to update the state of the CAL_0 relays to the current state of the CAL_RLY_CAL_0 register.  Read this bit to determine if the current state of this register may be invalid due to writes to the CAL_RLY_CAL_0 register. This bit is self clearing after write.  If this bit is written to `1' when the CAL_0_BUSY is high, the write will be ignored and no SPI update will occur.                                     
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CAL_1_BUSY    | Asserted high if CAL_1 SPI operation is in-progress and has not yet completed. Deasserted low when no SPI operation is in-progress.                                                                                                                                                                                                                                                                                                            
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CAL_1_UPD_INV | Write `1' to this bit to update the state of the CAL_1 relays to the current state of the CAL_RLY_CAL_1A/ CAL_RLY_CAL_1B registers.  Read this bit to determine if the current state of this register may be invalid due to writes to the CAL_RLY_CAL_1A/ CAL_RLY_CAL_1B registers. This bit is self clearing after write.  If this bit is written to `1' when the CAL_1_BUSY is high, the write will be ignored and no SPI update will occur. 
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CM_DAC_COR']='''

    0x051C:    CM_DAC_COR - calibration corrected DAC value

        Per-pin WFMS calibrated DAC value register. Note that calibration uses the gain and offset values in the calibration registers (CM_VCAL_GAIN/OFFSET).

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                              
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred during calibration. Cleared to 0 if no saturation occurred.                                                                                                                         
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL     | This field always contains the version of the value written to the device after a write to the CM_DAC_REF register. It is the calibrated value if the CM_DAC_CAL_INH is 0 or the same as the CM_DAC_REF if the CM_CSR register CM_DAC_CAL_INH bit is 1.  
              |         | IMPORTANT NOTE: The Linear Technology LTC2668 DAC device has a straight binary DAC code format.  The 2s complement number written to this register is translated to straight binary by inverting the MSB before transferring the code to the DAC device. 
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_DAC_CSR']='''

    0x0500:    CM_DAC_CSR - Control and status

        The global STATUS register CM_DAC_BUSY bit is asserted high when the CM_DAC_CSR register DBUSY bit is asserted high.

        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                                                                                                                                                                                                        
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | CM_DAC_CAL_INH_WE |                                                                                                                                                                                                                                                                                                                    
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CM_DAC_CAL_INH    | Set to 1 to disable CM DAC calibration when writing CM_DAC_REF. Clear to 0 to enable CM DAC calibration. This bypasses offset and gain calculation and since the value is written directly to the COR register and the DAC, it uses the LSB of the COR register (which corresponds to the actual DAC LSB).         
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DBUSY             | Asserted high when the CM DAC voltage is updated by writing CM_DAC_REF register.  Deasserted when the CM DAC voltage update is complete and the CM_DAC_STIME interval has elapsed. This bit is mirrored in the STATUS register as the CM_DAC_BUSY bit.  0 : No DAC update in progress. 1 : DAC update in progress. 
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_DAC_NOM']='''

    0x0520:    CM_DAC_NOM - CM Nominal (0 current flow) voltage

        The CM DAC nominal value is used when the connect FSM needs to open or close MEMs relays. This is the raw value used by the DAC that will set the DAC output to the same voltage as the module output voltage so that no current flows through the relay during an open or close. The reset value is +675mV

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                               
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | DAC nominal voltage. Is set at reset to the spec value (+675mV is +8847 or 0x228F and per note below 0xA28F is sent to DAC) for the module output, but a calibrated value will be loaded during init for each channel to match the actual output voltage. 
              |       | IMPORTANT NOTE: The Linear Technology LTC2668 DAC device has a straight binary DAC code format.  The 2s complement number written to this register is translated to straight binary by inverting the MSB before transferring the code to the DAC device.  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_DAC_REF']='''

    0x0504:    CM_DAC_REF - DAC ref voltage

        This is a resource-based, per-pin register.  The contents of this register specify the common mode voltage update for the DAC device for the associated P/N pin pair.  Writing to this register initiates programming of the associated CM DAC.  The CM_DAC_CSR register DBUSY bit is asserted high from when this register is written until the CM DAC voltage has been updated and the DAC settling time, specified by the contents of the CM_DAC_STIME register, has elapsed.  Calibration correction is applied to the contents of this register before transferring to the actual DAC device and the CM_DAC_COR register if CM_DAC_INH is 0.
        The VAL field supports voltages in the range -1.25V to +1.25V.
        When in common mode, calibration takes into account the effect the lane driver offset (around 700mv) and the approximate 2x multiple needed to compensate for the voltage divider. See CM_DAC_COR register for the corrected value the hardware uses to get the value specified here.
        Note that although the resources and N_RSRC attributes of the register suggest that only the tx_p resources can control the DAC_REF, the tx_n resource maps to the same register as the tx_p in the same TX lane.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC common mode voltage value. A write to this register will initiate programming of the associated CM DAC.  The CM_DAC_CSR register DBUSY bit is asserted from when this register is written and deasserted when the settling time for the DAC has elapsed.                                                                                                                                                                                                                                                                                                                   
              |       | Note that writing this register initiates a SPI transaction with the DAC device.  While the SPI transaction is in progress, back pressure on the segbus interface will stall any read or write accesses to registers on the CM DAC page until the SPI transaction is complete.  Any stalled read or write accesses will complete successfully following the SPI transaction. Note that if a multi-resource write of all 32 CM_DAC_REF registers is performed, this will result in 16 sequential SPI transactions - meaning the segbus interface will block for approximately 32 usec. 
              |       | IMPORTANT NOTE: The Linear Technology LTC2668 DAC device has a straight binary DAC code format.  The 2s complement number written to this register is translated to straight binary by inverting the MSB before transferring the code to the DAC device.                                                                                                                                                                                                                                                                                                                              
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_DAC_STIME']='''

    0x0508:    CM_DAC_STIME - Common Mode DAC settling time

        Single-resource register.  Specifies the settling time for the CM DAC for writes to per-pin CM_DAC_REF registers.
        Software does not set this value  -  it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default will be set for SW use.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        09:00 | VAL   | DAC settling time in units of 1usec. 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_VCAL_GAIN']='''

    0x0518:    CM_VCAL_GAIN - DAC voltage calibration gain

        The CM calibration arithmetic uses a first order polynomial, (offset + (gain*uncalibrated_value).  This register is used to specify the per-pin CM DAC calibration gain.  The gain is treated as an unsigned Q1.15 number during calibration.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        15:00 | VAL   | DAC calibration gain specification. 
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_VCAL_OFFSET']='''

    0x0514:    CM_VCAL_OFFSET - DAC voltage calibration offset

        The CM DAC calibration arithmetic uses a first order polynomial, (offset + (gain*uncalibrated_value). This per-pin register specifies the CM sample calibration offset.  The value of the offset is treated as a signed Q0.15 number during calibration. The reset value is -675mV.

        ------+-------+---------------------------------------------------------
          Bit | Name  | Description                                             
        ------+-------+---------------------------------------------------------
        15:00 | VAL   | DAC reference voltage calibration offset specification. 
        ------+-------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC_F0_OVERLAP']='''

    0x0348:    DAC_F0_OVERLAP - Number of DAC F0 Overlap bits

        This register contains the number of overlap bits in the DAC transfer function, used for converting the Virtual DAC code to Real DAC code.

        ------+-------+----------------
          Bit | Name  | Description    
        ------+-------+----------------
        07:00 | VAL   | F0 DAC overlap 
        ------+-------+---------------- 
'''

#################################################################################
registry['help']['reg']['DAC_F1_OVERLAP']='''

    0x034C:    DAC_F1_OVERLAP - Number of DAC F1 Overlap bits

        This register contains the number of overlap bits in the DAC transfer function, used for converting the Virtual DAC code to Real DAC code.

        ------+-------+----------------
          Bit | Name  | Description    
        ------+-------+----------------
        07:00 | VAL   | F1 DAC overlap 
        ------+-------+---------------- 
'''

#################################################################################
registry['help']['reg']['DAC_F2_OVERLAP']='''

    0x0350:    DAC_F2_OVERLAP - Number of DAC F2 Overlap bits

        This register contains the number of overlap bits in the DAC transfer function, used for converting the Virtual DAC code to Real DAC code.

        ------+-------+----------------
          Bit | Name  | Description    
        ------+-------+----------------
        07:00 | VAL   | F2 DAC overlap 
        ------+-------+---------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CM_DAC_RD']='''

    0x0510:    DBG_CM_DAC_RD - Common Mode DAC read register

        Single-resource register. A read of this register returns the data read back from the DAC device during the last SPI transaction. This could be the data returned from the DAC the last time the CM_DAC_COR, DBG_CM_DAC_WR, or CM_DAC_NOM register was written to CM DAC.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | 32 bits read from the DAC device during the last SPI transaction using the DBG_CM_DAC_WR register.  See DBG_CM_DAC_WR register for more details. 
              |       | [31:24] 8 MSBs from last SPI transaction using the DBG_CM_DAC_WR register.                                                                       
              |       | [23:20] DAC Command field from last SPI transaction using DBG_CM_DAC_WR, C[3:0]                                                                  
              |       | [19:16] DAC Address field from last SPI transaction using DBG_CM_DAC_WR, A[3:0]                                                                  
              |       | [15:0] DAC Data field from last SPI transaction using DBG_CM_DAC_WR                                                                              
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CM_DAC_WR']='''

    0x050C:    DBG_CM_DAC_WR - Common Mode DAC write register

        This register mirrors the input register in the target DAC device (the Linear Technology LTC2668).  The target DAC device is a 16-channel DAC with a single SPI interface.  A write to this register will initiate an update of the target DAC device.  The CM_DAC_CSR.DBUSY bit is asserted when this register is written and deasserted when the DAC settling time (CM_DAC_STIME) has elapsed.
        A write to this register results in a 32-bit SPI transaction with the DAC device.  This is in order to capture the 32-bit data SDO output from the DAC in the DBG_CM_DAC_RD register at the same time the DAC is written.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Note that the resource vector has both tx_p and tx_n in each set of 12 resources, so N_RSRC_PER=32 will combine all the tx_p and tx_n for the first 16 TX lanes. The GLOBAL attribute will put this register in the clm top instead of the per-pmu instances of clm.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | 32-bit data to transfer to CM DAC.  Writing this register will initiate a 32-bit SPI transaction with the CM DAC.  When written, the CM_DAC_CSR register DBUSY bit is immediately asserted high.  When the SPI transaction is complete, and the settling time specified in the CM_DAC_STIME register has elapsed, the DBUSY bit is deasserted low.  While the SPI transaction is in progress, back pressure on CM DAC page accesses will stall any reads or writes to the page until the SPI transaction is complete. 
              |       | Note that the SPI transaction will result in the data from the previous SPI transaction being loaded from the DAC device to the DBG_CM_DAC_RD register.                                                                                                                                                                                                                                                                                                                                                               
              |       | [31:24] Don't Care Bits                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
              |       | [23:20] DAC Command Field, C[3:0]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     
              |       | [19:16] DAC Address Field, A[3:0]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     
              |       | [15:0] DAC Data Field                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DUT_CONNECT']='''

    0x0308:    DBG_DUT_CONNECT - Per-pin direct access to connect relays and DUT Safe switches

        Per-resource channel connection relay and DUT Safe switch state register.  Writing a bit in this register immediately results in initiation of a change in state of the target relay/switch device on the HSI2X instrument.
        In addition to CPU writes to this register, channel relay/switch states can also be modified by internal firmware operations.
        The DBG_DUT_CONNECT register will always accurately reflect the actual switch status regardless if the switch status changes due to a CPU write operation or an internal firmware operation.  However, the DUT_CONNECT register value may become invalid due to writes to DBG_DUT_CONNECT.  The UPD_INV bit in DUT_CONNECT indicates if its value may be invalid and allows it to restore the DUT_CONNECT state to actual hardware upon writing the UPD_INV bit.
        Refer to Figure 8 and Figure 9 for clarification.  For each relay/switch connect bit, 0=open, 1=closed.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE

        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                                                                                                                                                                   
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | DUT_SAFE_BUSY      | Asserted high if DUT Safe SPI operation is in-progress and has not yet completed. Deasserted low when no SPI operation is in-progress. DUT_SAFE value when read reflects the actual state of the switch only when not busy.                                   
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | SE_BUSY            | Asserted high if SPI operation for SE FPGA associated with this resource is in-progress and has not yet completed. Deasserted low when no SPI operation is in-progress. Connection values when read reflect the actual state of the relay only when not busy. 
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | DUT_SAFE_WE        |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | DUT_SAFE           | 1 = Close switch on PMU module to connect resistor to ground to PMU path (PMU_CTRL must be set to 1 for load to affect pin), 0 = Open switch between resistor and PMU path                                                                                    
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | SP_DRV_RCV_CTRL_WE |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | SP_DRV_RCV_CTRL    | Direct digital control of the SP_DRV_CTRL and SP_RCV_CTRL relays, for TX and RX pins, respectively                                                                                                                                                            
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | PMU_CTRL_WE        |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | PMU_CTRL           | Direct digital control of the PMU connection relay. This control bit applies to both TX and RX pins.                                                                                                                                                          
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | CM_DUT_CTRL_WE     |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | CM_DUT_CTRL        | Direct digital control of the common mode DUT-side relay on TX pins.  Direct digital control of the DS_DUT_CTRL spare relay on RX pins.                                                                                                                       
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CM_DRV_CTRL_WE     |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | CM_DRV_CTRL        | Direct digital control of the common mode driver-side relay on TX pins.  Direct digital control of the DS_RCV_CTRL spare relay on RX pins.                                                                                                                    
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DC_CTRL_WE         |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DC_CTRL            | Direct digital control of the two DC-coupled connection relays.                                                                                                                                                                                               
              |                    | This control bit applies to both drive and dut connections for the pin.                                                                                                                                                                                       
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | AC_CTRL_WE         |                                                                                                                                                                                                                                                               
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | AC_CTRL            | Direct digital control of the two AC-coupled connection relays.  This control bit applies to both drive and DUT connections for the pin.                                                                                                                      
        ------+--------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_PE_SPI_CMD']='''

    0x039C:    DBG_PE_SPI_CMD - DEBUG ONLY: Raw SPI CMD to send to MTP

        Raw access to MTP SPI command. A write to this register will initiate the SPI transaction. The PMU_BUSY in LVL_STATUS (also in global status) will stay active until the SPI transaction has completed. If the command was a write, then the DBG_PE_SPI_DATA register is used to update the MTP register. On a read, it is updated with the read data. The data register will return read data to Segbus after busy drops.
        THIS IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
           20 | RW    | 0 = Read, 1 = Write              
        ------+-------+----------------------------------
        19:12 | ADDR  | Register address                 
        ------+-------+----------------------------------
        11:00 | CH    | Channel field of SPI transaction 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_PE_SPI_DATA']='''

    0x03A0:    DBG_PE_SPI_DATA - DEBUG ONLY: Raw SPI write/read to/from MTP

        Raw access to MTP SPI register write and read data. A write to this register will provide write data for next write SPI transaction. The PMU_BUSY in LVL_STATUS (also in global status) will stay active until the SPI transaction has completed. If the command was a read, then the DATA field is updated with the read data and will return read data to Segbus after busy drops.
        THIS IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE.

        ------+-------+----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                      
        ------+-------+----------------------------------------------------------------------------------
        15:00 | DATA  | Write data for register write command or valid read data after busy is inactive. 
        ------+-------+---------------------------------------------------------------------------------- 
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

    0x0304:    DUT_CONNECT - Per-pin, DUT pin connect/disconnect

        This resource-based, per-pin register is used to connect or disconnect DUT pins from the different subsystems on the HSI2X instrument.  This is the register that is used by software to control the connection to the DUT pin.
        The DBG_DUT_CONNECT register is used to directly control the relays which provide the connect/disconnect capability, and should only be used for debug or DCV purposes.  When the DBG_DUT_CONNECT register is written, the state of the DUT_CONNECT register may become stale/invalid, and the UPD_INV bit reflects that condition.  Writing the UPD_INV bit causes the drive relays and DUT Safe switches to become consistent with the state of the DUT_CONNECT register.
        If a new state is requested when the status shows it is invalid, the connect FSM will follow the normal process of transitioning from the previous known state to the requested state, regardless of whether this is a valid or safe state transition. DCV must put relays and switches in safe state for transition before requesting mode change.

        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                                                                                                                                    
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | BUSY         | Asserted high if a connect or disconnect operation is in-progress and has not yet completed. Deasserted low when no connect or disconnect operation is in-progress. Although the register is per-resource, this status is global, so the same value will be returned, regardless of which resource is selected.                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | UPD_INV      | Read this bit to determine if the current state of this register may be invalid due to writes to the DBG_DUT_CONNECT register. Although the register is per-resource, the status and update is global, so reading or writing the value will update all, regardless of which resource is selected.                                                              
              |              | When cleared, the PMU will be moved to `Force None' state (if required), then all switches will be opened (all connection relays and the DUT Safe switches), without following the normal sequences or steps. Although the PMU_CON field implies updates to the MTP PMU connect switches in PE_* registers, PE register writes will NOT set the UPD_INV field. 
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | DUT_SAFE_WE  |                                                                                                                                                                                                                                                                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | DUT_SAFE     | 0: DUT safe mode disabled                                                                                                                                                                                                                                                                                                                                      
              |              | 1: DUT safe mode enabled                                                                                                                                                                                                                                                                                                                                       
              |              | Note: DUT Safe mode is only realized when both PMU_CON and DRV_CON are disconnected from the DUT pin, and DUT Safe mode is enabled.                                                                                                                                                                                                                            
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | VCOM_MODE_WE |                                                                                                                                                                                                                                                                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | VCOM_MODE    | Common mode only applies to TX pins.  This bit is ignored for RX pins.                                                                                                                                                                                                                                                                                         
              |              | 0: Fixed common mode                                                                                                                                                                                                                                                                                                                                           
              |              | 1: Programmable common mode                                                                                                                                                                                                                                                                                                                                    
              |              | Note: Programmable common mode is only realized if the driver has a DC-coupled connection.                                                                                                                                                                                                                                                                     
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | PMU_CON_WE   |                                                                                                                                                                                                                                                                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:03 | PMU_CON      | 0: PMU disconnected                                                                                                                                                                                                                                                                                                                                            
              |              | 1: PMU connected VM (Voltmeter or FNMV)                                                                                                                                                                                                                                                                                                                        
              |              | 2: PMU connected Local                                                                                                                                                                                                                                                                                                                                         
              |              | 3: PMU connected Remote (same as Local with MTP PMU)                                                                                                                                                                                                                                                                                                           
              |              | Note: PMU path connection is independent from driver connection                                                                                                                                                                                                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DRV_CON_WE   |                                                                                                                                                                                                                                                                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | DRV_CON      | 00: Driver disconnected                                                                                                                                                                                                                                                                                                                                        
              |              | 01: Driver AC-Coupled                                                                                                                                                                                                                                                                                                                                          
              |              | 10: Driver DC-Coupled (see VCOM_MODE)                                                                                                                                                                                                                                                                                                                          
              |              | 11: Reserved (driver disconnected)                                                                                                                                                                                                                                                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DUT_CONNECT_STIME']='''

    0x0340:    DUT_CONNECT_STIME - DUT Connection Relay Settle Time

        DUT Connection Relay Matrix (MEM switches) settling timer value select.
        Software does not set this value  -  it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default will be set for SW use.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        19:00 | VAL   | Settling timer countdown value, in us 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DUT_SAFE_STIME']='''

    0x0344:    DUT_SAFE_STIME - DUT Safe Switches Settle Time

        DUT Safe Switches settling timer value select.
        Software does not set this value  -  it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default will be set for SW use.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        19:00 | VAL   | Settling timer countdown value, in us 
        ------+-------+--------------------------------------- 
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

    0x0204:    GPIO - General Purpose IOs

        General Purpose IO register that not all CPIs have connected to actual IOs.  IO can be configured as an input or an output.  Voltage levels may be different on different CPI devices and is not programmable.

        ------+------------+-------------------------------------------------
          Bit | Name       | Description                                     
        ------+------------+-------------------------------------------------
           31 | GPIO8_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           30 | GPIO8_WE   | WE [29:28]                                      
        ------+------------+-------------------------------------------------
           29 | GPIO8_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           28 | GPIO8_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           27 | GPIO7_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           26 | GPIO7_WE   | WE [25:24]                                      
        ------+------------+-------------------------------------------------
           25 | GPIO7_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           24 | GPIO7_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           23 | GPIO6_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           22 | GPIO6_WE   | WE [21:20]                                      
        ------+------------+-------------------------------------------------
           21 | GPIO6_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           20 | GPIO6_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           19 | GPIO5_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           18 | GPIO5_WE   | WE [17:16]                                      
        ------+------------+-------------------------------------------------
           17 | GPIO5_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           16 | GPIO5_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           15 | GPIO4_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           14 | GPIO4_WE   | WE [13:12]                                      
        ------+------------+-------------------------------------------------
           13 | GPIO4_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           12 | GPIO4_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           11 | GPIO3_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           10 | GPIO3_WE   | WE [9:8]                                        
        ------+------------+-------------------------------------------------
           09 | GPIO3_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           08 | GPIO3_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           07 | GPIO2_RDAT | See Description for GPIO1_RDAT                  
        ------+------------+-------------------------------------------------
           06 | GPIO2_WE   | WE [5:4]                                        
        ------+------------+-------------------------------------------------
           05 | GPIO2_RX   | See Description for GPIO1_RX                    
        ------+------------+-------------------------------------------------
           04 | GPIO2_WDAT | See Description for GPIO1_WDAT                  
        ------+------------+-------------------------------------------------
           03 | GPIO1_RDAT | Read Data for GPIO1                             
        ------+------------+-------------------------------------------------
           02 | GPIO1_WE   | WE [1:0]                                        
        ------+------------+-------------------------------------------------
           01 | GPIO1_RX   | 0-Receive Mode, 1-Transmit Mode                 
              |            | If GPIO not available, RW reg may not function. 
        ------+------------+-------------------------------------------------
           00 | GPIO1_WDAT | Write Data.                                     
        ------+------------+------------------------------------------------- 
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
registry['help']['reg']['LVL_STATUS']='''

    0x0300:    LVL_STATUS - Levels, ADC, PMU Busy

        This register provides general Level status information for ADC/DAC/PMU Interface.
        The PMU_LVL_BUSY status indicates the busy status for the DACs in the PMU. The levels block has settling times as follows hard-coded into the FPGA:
        PMU FV settling = 5ms (4uA range), 500us (40uA range), 50us (400uA range), 10us (4mA and 25mA ranges)
        PMU FI settling =10us (4mA and 25mA ranges) (we only support 4mA and 25mA ranges)

        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | PMU_BERR     | PMU Bus error. This bit is set when PMU register read/write is executed during ADC Measurement. Note. During ADC measurement, the FPGA sequencer has access to the PMU Bus and any CPU read access to PE registers will return 0xdeadbad5 as the readback value. This bit is global  -  if any PMU is accessed during an ADC measurement, this bit will be set in all LVL_STATUS registers.                                                                                               
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | RLY_BUSY     | This field indicates the relay settling timer is not finished counting down to 0.                                                                                                                                                                                                                                                                                                                                                                                                         
              |              | 0 =  relay switching timer expired.                                                                                                                                                                                                                                                                                                                                                                                                                                                       
              |              | 1 =  relay switching timer active (busy).                                                                                                                                                                                                                                                                                                                                                                                                                                                 
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PMU_SPI_BUSY | The Busy condition of the serial communication between the HS2 FPGA and the PMU device.                                                                                                                                                                                                                                                                                                                                                                                                   
              |              | 0 =  Communications not busy                                                                                                                                                                                                                                                                                                                                                                                                                                                              
              |              | 1 =  Communications busy                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | ADC_BUSY     | This field indicates the ADC measurement process is active.                                                                                                                                                                                                                                                                                                                                                                                                                               
              |              | 0: ADC measurement process not active                                                                                                                                                                                                                                                                                                                                                                                                                                                     
              |              | 1: ADC measurement process active                                                                                                                                                                                                                                                                                                                                                                                                                                                         
        ------+--------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | PMU_LVL_BUSY | This field indicates whether DAC levels are presently being updated.  The levels generation logic inside the FPGA only requires a few hundred nanoseconds to calculate the value that must be transmitted to the associated DAC.  However, the serial transmission link to the PMU, the DAC's internal updating process, and the settling time for the DUT pin are all slow.  This field is provided to determine when the new level is actually reflected at the DAC output and the DUT. 
              |              | 0: DAC level(s) update not active                                                                                                                                                                                                                                                                                                                                                                                                                                                         
              |              | 1: DAC level(s) update active (busy)                                                                                                                                                                                                                                                                                                                                                                                                                                                      
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CEN_CHIP_ID']='''

    0x0354:    PE_CEN_CHIP_ID - Chip Identification

        Product identification and die revision information from PE chip.

        ------+---------+----------------------------
          Bit | Name    | Description                
        ------+---------+----------------------------
        15:08 | DIE_REV | PE Die Revision of Silicon 
        ------+---------+----------------------------
        07:00 | CHIP_ID | PE Chip identification     
        ------+---------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CEN_INT_ALARM']='''

    0x0398:    PE_CEN_INT_ALARM - Internal Alarm

        The PE internal alarm used to protect the chip by placing it into HiZ. The register setup enables the internal alarm.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
        11:00 | INT_ALM | Internal Alarm                                
              |         | Each bit represents the corresponding channel 
              |         | Ex: Bit[0]  -  Int-Alarm[0] and so on         
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CEN_MON_CTL']='''

    0x035C:    PE_CEN_MON_CTL - Monitor Control

        Monitor Control

        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | AUX_MON_BP_WE    |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | AUX_MON_ON_WE    |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | CON_INT_EF_EF_WE |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | SEL_AUX_MON_WE   |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | AUX_MON_OE_WE    |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | MON_BP_WE        |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | MON_ON_WE        |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | CON_INT_ES_ES_WE |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | SEL_MON_WE       |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | MON_OE_WE        |                                                                                                                                                               
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | AUX_MON_BP       | Auxiliary Monitor Bypass                                                                                                                                      
              |                  | 0: Aux Monitor Bypass Switches (Open)                                                                                                                         
              |                  | 1: Aux Monitor Bypass Switches (Connected)                                                                                                                    
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | AUX_MON_ON       | Auxiliary Monitor power enable , used for power savings                                                                                                       
              |                  | 0 = power down                                                                                                                                                
              |                  | 1 = power up                                                                                                                                                  
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | CON_INT_EF_EF    | Connects the internal force and sense signals to the external force and sense pins                                                                            
              |                  | 0: Int-EF to E_F (Open)                                                                                                                                       
              |                  | 1: Int-EF to E_F (Connected)                                                                                                                                  
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:09 | SEL_AUX_MON      | Auxiliary Monitor Control Selection                                                                                                                           
              |                  | 0000: Auxiliary Monitor Input (Channel 0)                                                                                                                     
              |                  | 0001: Auxiliary Monitor Input (Channel 1)                                                                                                                     
              |                  | 1011: Auxiliary Monitor Input (Channel 11)                                                                                                                    
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | AUX_MON_OE       | Auxiliary Monitor Output Enable.                                                                                                                              
              |                  | 0: Auxiliary Monitor (HiZ)                                                                                                                                    
              |                  | 1: Auxiliary Monitor (Active)                                                                                                                                 
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | MON_BP           | Monitor Bypass , This bitfield can bypass the monitor output buffers and the output enable switches in order to provide raw access to the internal test nodes 
              |                  | 0: Monitor Bypass Switches  -  Open                                                                                                                           
              |                  | 1: Monitor Bypass Switches  -  Connected                                                                                                                      
              |                  | In Bypass Mode MON_OE must be turned OFF                                                                                                                      
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | MON_ON           | Monitor power enable, used for power savings                                                                                                                  
              |                  | 0 = power down                                                                                                                                                
              |                  | 1 = power up                                                                                                                                                  
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CON_INT_ES_ES    | Connects the internal force and sense signals to the external force and sense pins                                                                            
              |                  | 0: Int-ES to E_S (Open)                                                                                                                                       
              |                  | 1: Int-ES to E_S (Connected)                                                                                                                                  
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:01 | SEL_MON          | Monitor Channel Selection. This bitfield determines which channel drives the monitor                                                                          
              |                  | 0000: Monitor Input  -  Channel 0                                                                                                                             
              |                  | 0001: Monitor Input  -  Channel 1                                                                                                                             
              |                  | 0010: Monitor Input  -  Channel 2                                                                                                                             
              |                  | 1010: Monitor Input  -  Channel 10                                                                                                                            
              |                  | 1011: Monitor Input  -  Channel 11                                                                                                                            
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | MON_OE           | Monitor Output Enable. When turned off the monitor maintains extremely low leakage current as long as E_F and E_S remain within the supply rails VCC and VEE. 
              |                  | 0: Monitor  -  HiZ                                                                                                                                            
              |                  | 1: Monitor  -  Active                                                                                                                                         
        ------+------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CEN_PWR_CTL']='''

    0x0358:    PE_CEN_PWR_CTL - PLL control, Termination Control, Power Down Options

        PLL control, Termination Control and Power Down Options

        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                           
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | R_CK_TERM_WE     |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | IO_ON_WE         |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | ALT_T_CK_TERM_WE |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | CEN_BIAS_ON_WE   |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | PLL_T_MAX_ON_WE  |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | PLL_T_MIN_ON_WE  |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | T_CK_TERM_WE     |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | AL_PU_WE         |                                                                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | R_CK_TERM        | Receive-CK Termination                                                                                                                                
              |                  | 0: Open (no termination)                                                                                                                              
              |                  | 1: 100 ohm across the pins                                                                                                                            
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | IO_ON            | CML IO Buffers power enable, used for power savings.                                                                                                  
              |                  | 0 = power down                                                                                                                                        
              |                  | 1 = power up                                                                                                                                          
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | ALT_T_CK_TERM    | Alternate Transmit Clock Termination.                                                                                                                 
              |                  | This bitfield can establish a termination across the two input pins.                                                                                  
              |                  | 0 : Open (No termination)                                                                                                                             
              |                  | 1: 100ohms across the pins                                                                                                                            
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | CEN_BIAS_ON      | Chip Bias Currents, used for power savings                                                                                                            
              |                  | 0 = power down                                                                                                                                        
              |                  | 1 = power up                                                                                                                                          
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | PLL_T_MAX_ON     | T-Max PLL power enable, used for power savings                                                                                                        
              |                  | 0 = power down                                                                                                                                        
              |                  | 1 = power up                                                                                                                                          
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | PLL_T_MIN_ON     | T-Min PLL power enable, used for power savings                                                                                                        
              |                  | 0 = power down                                                                                                                                        
              |                  | 1 = power up                                                                                                                                          
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | T_CK_TERM        | Transmit Clock Termination, This bitfield can establish a termination across the two input pins.                                                      
              |                  | 0 : Open (No termination)                                                                                                                             
              |                  | 1: 100ohms across the pins                                                                                                                            
        ------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | AL_PU            | The pull up resistor on the ALARM_N signal can be an external resistor or an internal resistor. This bitfield can activate a pull up resistor to VDD. 
              |                  | 0: ALARM_N to VDD  -  Open                                                                                                                            
              |                  | 1: ALARM_N to VDD  -  10K ohms                                                                                                                        
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CEN_PWR_DN1']='''

    0x0360:    PE_CEN_PWR_DN1 - Power Down Options 1

        Power Down Options

        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                 
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | UNUSED4_WE    |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | SEL_OT_TH_WE  |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | UNUSED3_WE    |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | SP_CEN_RST_WE |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | CEN_TJ_ON_WE  |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | UNUSED2_WE    |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | V_REF_ON_WE   |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | UNUSED1_WE    |                                                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:14 | UNUSED4       | These bits must be programmed to "0" for proper chip operation                                                                                                                                                              
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:11 | SEL_OT_TH     | Central Over Temperature Threshold                                                                                                                                                                                          
              |               | This bitfield establishes approximate junction temperature used as the threshold for over-temperature detection. OT-Threshold is a central signal that is common across all channels. Default threshold is 130 deg. Celcius 
              |               | 000: OT-Threshold  -  130 deg.C                                                                                                                                                                                             
              |               | 001: OT-Threshold  -  135 deg.C                                                                                                                                                                                             
              |               | 010: OT-Threshold  -  140 deg.C                                                                                                                                                                                             
              |               | 011: OT-Threshold  -  145 deg.C                                                                                                                                                                                             
              |               | 100: OT-Threshold  -  125 deg.C                                                                                                                                                                                             
              |               | 101: OT-Threshold  -  120 deg.C                                                                                                                                                                                             
              |               | 110: OT-Threshold  -  115 deg.C                                                                                                                                                                                             
              |               | 111: OT-Threshold  -  110 deg.C                                                                                                                                                                                             
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | UNUSED3       | These bits must be programmed to "0" for proper chip operation                                                                                                                                                              
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | SP_CEN_RST    | Central Reset                                                                                                                                                                                                               
              |               | A "1" will execute a chip-wide hardware reset to all PE Central register bits and to all Channel registers bits. It is a self-clearing register bit.                                                                        
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CEN_TJ_ON     | Central Thermal Monitor power enable, used for power savings                                                                                                                                                                
              |               | 0 = power down                                                                                                                                                                                                              
              |               | 1 = power up                                                                                                                                                                                                                
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        03:02 | UNUSED2       | These bits must be programmed to "0" for proper chip operation                                                                                                                                                              
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | V_REF_ON      | Voltage Reference buffers power enable, used for power savings                                                                                                                                                              
              |               | 0 = power down                                                                                                                                                                                                              
              |               | 1 = power up                                                                                                                                                                                                                
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | UNUSED1       | These bits must be programmed to "0" for proper chip operation                                                                                                                                                              
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_ANALOG_CTL']='''

    0x0368:    PE_CH_ANALOG_CTL - Analog Control

        Current Range Select

        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | IM_WE         |                                                                                                                                                                            
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | SEL_S_GND_WE  |                                                                                                                                                                            
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | SEL_F_GND_WE  |                                                                                                                                                                            
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | R_OUT_ADJ_WE  |                                                                                                                                                                            
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SEL_MI_0_4_WE |                                                                                                                                                                            
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:11 | IM            | Current Ranges                                                                                                                                                             
              |               | The PMU supports 5 current ranges                                                                                                                                          
              |               | 00001: IRANGE  -  IR0 , Rsense  -  100 Kohms, Imax: +/- 4.096 uA                                                                                                           
              |               | 00010: IRANGE  -  IR1 , Rsense  -  10 Kohms, Imax: +/- 40.96 uA                                                                                                            
              |               | 00100: IRANGE  -  IR2 , Rsense  -  1 Kohms, Imax: +/- 409.6 uA                                                                                                             
              |               | 01000: IRANGE  -  IR3 , Rsense  -  100 ohms, Imax: +/- 4.096 mA                                                                                                            
              |               | 10000: IRANGE  -  IR4 , Rsense  -  10 ohms, Imax: +/- 40.96 mA                                                                                                             
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | SEL_S_GND     | This bit selects one of two DUT ground signals to be added to comparator threshold levels                                                                                  
              |               | 0: Sense GND (Chip Ground)                                                                                                                                                 
              |               | 1: Sense GND (DG)                                                                                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SEL_F_GND     | DG is an input signal that corrects for any difference in ground between the chip and the DUT. This bit selects whether or not DUT ground is added into the forcing levels 
              |               | 0: Force Ground (Chip Ground)                                                                                                                                              
              |               | 1: Force Ground (DG)                                                                                                                                                       
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:03 | R_OUT_ADJ     | Output Impedance Adjust                                                                                                                                                    
              |               | Adjustment Range = +3.0 ohms/ -3.2 ohms                                                                                                                                    
              |               | Adjustment Resolution = 200 mohms                                                                                                                                          
              |               | 00000: Output Impedance (Nominal)                                                                                                                                          
              |               | 00001: Output Impedance  (+1 LSB)                                                                                                                                          
              |               | 00010: Output Impedance (+2 LSB)                                                                                                                                           
              |               | 01111: Output Impedance (+15 LSB)                                                                                                                                          
              |               | 11111: Output Impedance (-1 LSB)                                                                                                                                           
              |               | 11110: Output Impedance (-2 LSB)                                                                                                                                           
              |               | 10001: Output Impedance (-15 LSB)                                                                                                                                          
              |               | 10000: Output Impedance (-16 LSB)                                                                                                                                          
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | SEL_MI_0_4    | This bitfield selects the source of Measure Current MI0-4                                                                                                                  
              |               | 000: MI0-4 (MI0)                                                                                                                                                           
              |               | 001: MI0-4 (MI1)                                                                                                                                                           
              |               | 010: MI0-4 (MI2)                                                                                                                                                           
              |               | 011: MI0-4 (MI3)                                                                                                                                                           
              |               | 100: MI0-4 (MI4)                                                                                                                                                           
              |               | 101: N/A                                                                                                                                                                   
              |               | 110: N/A                                                                                                                                                                   
              |               | 111: N/A                                                                                                                                                                   
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_DA_PATH_CTL']='''

    0x0378:    PE_CH_DA_PATH_CTL - Data Path Control

        Data Path Control
        PE_CH_DA_PATH_CTL register access is controlled by the state of PE_DRV_CTL register.
        In Disconnect state (PE_DRV_CTL = 0x0), the PE driver will be programmed to Hi-Z mode as follows by the FPGA.
        PE_CH_DA_PATH_CTL = 16'h0
        PE_CH_EN_PATH_CTL = 16'h0
        The Driver state prior to Disconnect will be cached; any updates to the above registers will also be cached in FPGA and the last update is realized upon Connect state.
        In Connect state (PE_DRV_CTL = 0x1), The PE Driver will be setup to the configured/cached state.

        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | 1_2_POL_WE        |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | HIZ_MD_WE         |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | HOLD_DATA_WE      |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | HOLD_EN_WE        |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | SEL_FEA_DA_WE     |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | SEL_FD_DA_WE      |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | SEL_SYNC_D_SRC_WE |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | SEL_PAT_FB_WE     |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | SEL_PE_BP_FB_WE   |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | SEL_ASYNC_DA_WE   |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | SEL_T_CK_WE       |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | SEL_PAT_DA_WE     |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | SEL_DIAG_D_WE     |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SP_D_WE           |                                                                                                                                                                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | 1_2_POL           | 1:2  -  Polarity                                                                                                                                                                                            
              |                   | (Note: SEL_SYNC_D_SRC bitfield needs to be also setup in 1:2-Synch-D mode for the Polarity mode bit to be active.)                                                                                          
              |                   | 0: Mode  -  1:2 fanout                                                                                                                                                                                      
              |                   | 1: Mode  -  Differential                                                                                                                                                                                    
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | HIZ_MD            | HiZ-Mode                                                                                                                                                                                                    
              |                   | 0: F/S_No  -  HiZ                                                                                                                                                                                           
              |                   | 1: F/S_No  -  VTT                                                                                                                                                                                           
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | HOLD_DATA         | Hold the last state of the Driver. This allows the driver state to be preserved while the bypass mode is used.                                                                                              
              |                   | 0 = Data Transparent mode                                                                                                                                                                                   
              |                   | 1 = Latched mode                                                                                                                                                                                            
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | HOLD_EN           | Hold the last state of the Enable.                                                                                                                                                                          
              |                   | 0 = Enable Transparent mode                                                                                                                                                                                 
              |                   | 1 = Latched mode                                                                                                                                                                                            
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | SEL_FEA_DA        | Falling Edge Adjust Data. This bitfield selects whether or not falling edge adjust is added                                                                                                                 
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | SEL_FD_DA         | Fine Delay Data, This bitfield selects whether or not fine delay is added                                                                                                                                   
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | SEL_SYNC_D_SRC    | Synchronous channel data                                                                                                                                                                                    
              |                   | 00: Resynch-D-Source  -  1:1-Synch-D                                                                                                                                                                        
              |                   | 01: Resynch-D-Source  -  1:2-Synch-D (See 1_2_POL bitfield)                                                                                                                                                 
              |                   | 10: Resynch-D-Source  -  N/A                                                                                                                                                                                
              |                   | 11: Resynch-D-Source  -  TREF                                                                                                                                                                               
              |                   | When 01 selected, the value provided in 1_2_POL is XORed with 1:1-Synch-D from other channel in odd/even pair (e.g. chan 0 uses data input for chan 1, chan 1 uses data input for chan 0)                   
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | SEL_PAT_FB        | Pattern Feedback                                                                                                                                                                                            
              |                   | 0: Resynch-D-Source                                                                                                                                                                                         
              |                   | 1: Synch-Chan-En                                                                                                                                                                                            
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | SEL_PE_BP_FB      | Pin Electronics Bypass                                                                                                                                                                                      
              |                   | This bitfield can bypass the pin electronics and create a ring oscillator without the signal flowing through the driver or the comparator. The data or enable signal may be selected as the feedback signal 
              |                   | 0: PE_BP_FB  -  Data                                                                                                                                                                                        
              |                   | 1: PE_BP_FB  -  En                                                                                                                                                                                          
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | SEL_ASYNC_DA      | Asynchronous channel data                                                                                                                                                                                   
              |                   | 00: Asynch-Data  -  Diag-D                                                                                                                                                                                  
              |                   | 01: Asynch-Data  -  1:1-Asynch-D                                                                                                                                                                            
              |                   | 10: Asynch-Data  -  N/A                                                                                                                                                                                     
              |                   | 11: Asynch-Data  -  T-Ref (Cal Mode)                                                                                                                                                                        
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | SEL_T_CK          | Driver Transmit Clock Source                                                                                                                                                                                
              |                   | 0: T_CK_P/N is the clock source                                                                                                                                                                             
              |                   | 1: ALT_T_CK_P/N is the clock source (only available for differential clock PE channels 10 and 11, for normal data PE channels 0 to 9, this is set to low)                                                   
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SEL_PAT_DA        | Pattern Data path                                                                                                                                                                                           
              |                   | 0: Asynch-Data path                                                                                                                                                                                         
              |                   | 1: Synch-Data path                                                                                                                                                                                          
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | SEL_DIAG_D        | Diagnostics Data                                                                                                                                                                                            
              |                   | 0: Mode  -  Select Diagnostic Drive Data                                                                                                                                                                    
              |                   | 1: Mode  -  Select Ring oscillator Data                                                                                                                                                                     
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | SP_D              | Diagnostic mode Drive data                                                                                                                                                                                  
              |                   | 0 = Set Drive Low                                                                                                                                                                                           
              |                   | 1 = Set Drive High                                                                                                                                                                                          
        ------+-------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_DIAG']='''

    0x0394:    PE_CH_DIAG - Diagnostics

        Diagnostics

        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                                                                                                                                                                      
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | CON_PMU_INT_ES_WE |                                                                                                                                                                                                                                                                                  
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | CON_PMU_INT_EF_WE |                                                                                                                                                                                                                                                                                  
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | I_CL_FILTER_WE    |                                                                                                                                                                                                                                                                                  
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SEL_AD_WE         |                                                                                                                                                                                                                                                                                  
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | CON_PMU_INT_ES    | Internal Sense                                                                                                                                                                                                                                                                   
              |                   | This bitfield can connect each channel to an internal sense                                                                                                                                                                                                                      
              |                   | 0: PMU to Int-ES  -  Open                                                                                                                                                                                                                                                        
              |                   | 1: PMU to Int-ES  -  Connected                                                                                                                                                                                                                                                   
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | CON_PMU_INT_EF    | Internal Force                                                                                                                                                                                                                                                                   
              |                   | This bitfield can connect each channel to an internal force                                                                                                                                                                                                                      
              |                   | 0: PMU to Int-EF  -  Open                                                                                                                                                                                                                                                        
              |                   | 1: PMU to Int-EF  -  Connected                                                                                                                                                                                                                                                   
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | I_CL_FILTER       | Current clamp filter.                                                                                                                                                                                                                                                            
              |                   | This filter provides the ability to trade off response time vs. stability.                                                                                                                                                                                                       
              |                   | 0: Fast                                                                                                                                                                                                                                                                          
              |                   | 1: Slow  -  Decreases the bandwidth of the current clamp by ~10x.                                                                                                                                                                                                                
        ------+-------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:00 | SEL_AD            | Analog Diagnostics                                                                                                                                                                                                                                                               
              |                   | Channel Diagnostics: An internal multiplexer provides access to numerous internal analog nodes. This bitfield selects the source of the analog diagnostic node, which can be viewed by the analog monitor. See the PE Spec for the internal analog signals connected to the Mux. 
        ------+-------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_EN_PATH_CTL']='''

    0x0374:    PE_CH_EN_PATH_CTL - Enable Path Control

        Enable Path Control
        PE_CH_EN_PATH_CTL register access is controlled by the state of PE_DRV_CTL register.
        In Disconnect state (PE_DRV_CTL = 0x0), the PE driver will be programmed to Hi-Z mode as follows by the FPGA.
        PE_CH_DA_PATH_CTL = 16'h0
        PE_CH_EN_PATH_CTL = 16'h0
        The Driver state prior to Disconnect will be cached; any updates to the above registers will also be cached in FPGA and the last update is realized upon Connect state.
        In Connect state (PE_DRV_CTL = 0x1), The PE Driver will be setup to the configured/cached state.

        ------+-----------------+--------------------------------------------
          Bit | Name            | Description                                
        ------+-----------------+--------------------------------------------
           27 | SEL_FEA_EN_WE   |                                            
        ------+-----------------+--------------------------------------------
           26 | SEL_FD_EN_WE    |                                            
        ------+-----------------+--------------------------------------------
           23 | SEL_SYNC_EN_WE  |                                            
        ------+-----------------+--------------------------------------------
           22 | SEL_ASYNC_EN_WE |                                            
        ------+-----------------+--------------------------------------------
           19 | SEL_RT_CA_WE    |                                            
        ------+-----------------+--------------------------------------------
           18 | SEL_PAT_EN_WE   |                                            
        ------+-----------------+--------------------------------------------
           17 | SEL_DIAG_EN_WE  |                                            
        ------+-----------------+--------------------------------------------
           16 | SP_EN_WE        |                                            
        ------+-----------------+--------------------------------------------
           11 | SEL_FEA_EN      | Falling Edge Adjust Delay Enable           
              |                 | 0: FEA-EN-In  -  Pattern-En (FEA Bypassed) 
              |                 | 1: FEA-EN-In  -  FEA (FEA added)           
        ------+-----------------+--------------------------------------------
           10 | SEL_FD_EN       | Fine Delay Enable                          
              |                 | 0: FD-En-In (FD Bypassed)                  
              |                 | 1: FD-En (FD Added)                        
        ------+-----------------+--------------------------------------------
           07 | SEL_SYNC_EN     | Synchronous enable                         
              |                 | 0: Synch-Chan-En                           
              |                 | 1: Synch-Central-En                        
        ------+-----------------+--------------------------------------------
           06 | SEL_ASYNC_EN    | Asynchronous enable                        
              |                 | 0: Diag-En                                 
              |                 | 1: Asynch-Central-En                       
        ------+-----------------+--------------------------------------------
           03 | SEL_RT_CA       | Compare loop path select                   
              |                 | 0: Select compare path                     
              |                 | 1: Select drive path loop back             
        ------+-----------------+--------------------------------------------
           02 | SEL_PAT_EN      | Pattern Enable path select                 
              |                 | 0: Asynch-En path                          
              |                 | 1: Synch-En path                           
        ------+-----------------+--------------------------------------------
           01 | SEL_DIAG_EN     | Diagnostics Enable                         
              |                 | 0: Mode  -  Select Diagnostics Enable path 
              |                 | 1: Mode  -  Select Ring oscillator path    
        ------+-----------------+--------------------------------------------
           00 | SP_EN           | Diagnostic mode Enable data.               
              |                 | 0 : Set Enable low                         
              |                 | 1 : Set Enable high                        
        ------+-----------------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_FLG_STAT']='''

    0x0364:    PE_CH_FLG_STAT - Flag Status

        Flag Status

        ------+------------+-------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                     
        ------+------------+-------------------------------------------------------------------------------------------------
           13 | L_OT       | Read back the status of the internal node L-OT (Latched Over Temperature.)                      
        ------+------------+-------------------------------------------------------------------------------------------------
           12 | RT_OT      | Read back the status of the internal node RT-OT(Real Time Over Temperature)                     
        ------+------------+-------------------------------------------------------------------------------------------------
           10 | RAW_DIFF_C | Read back Raw-Diff-C, Differential Comparator value                                             
        ------+------------+-------------------------------------------------------------------------------------------------
           08 | RAW_CA     | Read back of comparator value                                                                   
        ------+------------+-------------------------------------------------------------------------------------------------
           03 | L_ICL_SRC  | Read back the status of the internal node L-ICL-Source (Latched Current Clamp Source Signal)    
        ------+------------+-------------------------------------------------------------------------------------------------
           02 | L_ICL_SK   | Read back the status of the internal node L-ICL-Sink (Latched Current Clamp Sink Signal)        
        ------+------------+-------------------------------------------------------------------------------------------------
           01 | RT_ICL_SRC | Read back the status of the internal node RT-ICL-Source (Real Time Current Clamp Source Signal) 
        ------+------------+-------------------------------------------------------------------------------------------------
           00 | RT_ICL_SK  | Read back the status of the internal node RT-ICL-Sink (Real Time Current Clamp Sink Signal)     
        ------+------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_ICLAMP_DPC_CTL']='''

    0x0380:    PE_CH_ICLAMP_DPC_CTL - F3 Current Clamp DAC Level

        Current Clamp DPC control

        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                                          
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | DPC_FL_EN_WE |                                                                                                                                                                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | DPC_RS_EN_WE |                                                                                                                                                                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | DPC_FL_WE    |                                                                                                                                                                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | DPC_RS_WE    |                                                                                                                                                                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | ICLMP_WE     |                                                                                                                                                                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | DPC_FL_EN    | DPC-Fall Enable                                                                                                                                                                                                                                                      
              |              | 0 = Disable DPC for the falling edge.                                                                                                                                                                                                                                
              |              | 1 = Enable DPC for the falling edge                                                                                                                                                                                                                                  
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | DPC_RS_EN    | DPC-Rise Enable                                                                                                                                                                                                                                                      
              |              | 0 = Disable DPC for the rising edge.                                                                                                                                                                                                                                 
              |              | 1 = Enable DPC for the rising edge                                                                                                                                                                                                                                   
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:12 | DPC_FL       | DPC-Fall                                                                                                                                                                                                                                                             
              |              | Driver Precompensation: This bitfield can impose some peaking on the driver in order to compensate the roll off at the DUT due to capacitive loads at the end of the transmission line. There is an independent compensation for the rising edge vs the falling edge 
              |              | 00: Precompensation Duration  -  0 (DPC Off)                                                                                                                                                                                                                         
              |              | 01: Precompensation Duration  -  50 ps                                                                                                                                                                                                                               
              |              | 10: Precompensation Duration  -  100 ps                                                                                                                                                                                                                              
              |              | 11: Precompensation Duration  -  150 ps                                                                                                                                                                                                                              
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | DPC_RS       | DPC-Rise                                                                                                                                                                                                                                                             
              |              | Driver Precompensation: This bitfield can impose some peaking on the driver in order to compensate the roll off at the DUT due to capacitive loads at the end of the transmission line. There is an independent compensation for the rising edge vs the falling edge 
              |              | 00: Precompensation Duration  -  0 (DPC Off)                                                                                                                                                                                                                         
              |              | 01: Precompensation Duration  -  50 ps                                                                                                                                                                                                                               
              |              | 10: Precompensation Duration  -  100 ps                                                                                                                                                                                                                              
              |              | 11: Precompensation Duration  -  150 ps                                                                                                                                                                                                                              
        ------+--------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | ICLMP        | Current Clamp                                                                                                                                                                                                                                                        
              |              | Resolution = Imax/256                                                                                                                                                                                                                                                
              |              | 00 Hex: Imax (Source): 0                                                                                                                                                                                                                                             
              |              | FF Hex: Imax (Source): +Imax  - LSB                                                                                                                                                                                                                                  
              |              | 00 Hex: Imax (Sink): 0                                                                                                                                                                                                                                               
              |              | FF Hex: Imax (Sink): -Imax +LSB                                                                                                                                                                                                                                      
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_LVL_SEL_PMU_CTL']='''

    0x0370:    PE_CH_LVL_SEL_PMU_CTL - Level Selection/PMU control

        Level Selection/PMU control

        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | CON_C_INT_1_WE      |                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | CON_PMU_COMP_CAP_WE |                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | SEL_MI_ICL_WE       |                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | I_CL_FILT_WE        |                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | SEL_VTT_WE          |                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SEL_CVA_WE          |                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | CON_C_INT_1         | Stability/Compensation                                                                                                                                                                                                                                                                                                                                
              |                     | This bitfield with CON_C_INT_0 bitfield from PE_CH_PMU_CTL register controls different compensation capacitors that can be independently connected or disconnected to optimize PMU stability vs response and settling time. These compensation options only affect performance and loop stability when the channel is in a closed loop configuration. 
              |                     | Con-C-Int-0, Con-C-Int-1:                                                                                                                                                                                                                                                                                                                             
              |                     | 0,0: C-Comp = Cmin , Max Cload (100 pF)                                                                                                                                                                                                                                                                                                               
              |                     | 1,0: C-Comp = C-Int-0, Max Cload (1 nF)                                                                                                                                                                                                                                                                                                               
              |                     | 0,1: C-Comp = C-Int-1, Max Cload (10 nF)                                                                                                                                                                                                                                                                                                              
              |                     | 1,1: C-Comp = C-Int-0+C-int-1, Max Cload (11 nF)                                                                                                                                                                                                                                                                                                      
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | CON_PMU_COMP_CAP    | The PMU Output stage has an additional compensation capacitor than can be enabled by this bitfield.                                                                                                                                                                                                                                                   
              |                     | 0 = Disconnected                                                                                                                                                                                                                                                                                                                                      
              |                     | 1 = Connected                                                                                                                                                                                                                                                                                                                                         
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | SEL_MI_ICL          | Current Clamp Range Select                                                                                                                                                                                                                                                                                                                            
              |                     | 0: MI4                                                                                                                                                                                                                                                                                                                                                
              |                     | 1: MI0-4                                                                                                                                                                                                                                                                                                                                              
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | I_CL_FILT           | Current Clamp Filter Enable                                                                                                                                                                                                                                                                                                                           
              |                     | 0: No filter                                                                                                                                                                                                                                                                                                                                          
              |                     | 1: Filter enabled                                                                                                                                                                                                                                                                                                                                     
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | SEL_VTT             | VTT is a DC forcing level that is typically used to terminate the transmission line when the DUT is driving the line. This bitfield selects the source of the VTT level                                                                                                                                                                               
              |                     | 00: (F0 + F1)/2                                                                                                                                                                                                                                                                                                                                       
              |                     | 01: F2                                                                                                                                                                                                                                                                                                                                                
              |                     | 10: F-Gnd                                                                                                                                                                                                                                                                                                                                             
              |                     | 11: AN_IN                                                                                                                                                                                                                                                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | SEL_CVA             | Selects the comparator A thresholds                                                                                                                                                                                                                                                                                                                   
              |                     | 00: F2 level                                                                                                                                                                                                                                                                                                                                          
              |                     | 01: (F0 + F1)/2                                                                                                                                                                                                                                                                                                                                       
              |                     | 10: F1                                                                                                                                                                                                                                                                                                                                                
              |                     | 11: AN_IN                                                                                                                                                                                                                                                                                                                                             
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_MON_CTL']='''

    0x0390:    PE_CH_MON_CTL - Monitor Control

        Monitor Control

        ------+------------------+---------------------------------------------------------------------
          Bit | Name             | Description                                                         
        ------+------------------+---------------------------------------------------------------------
           28 | SEL_AUX_MON_N_WE |                                                                     
        ------+------------------+---------------------------------------------------------------------
           24 | SEL_AUX_MON_P_WE |                                                                     
        ------+------------------+---------------------------------------------------------------------
           20 | SEL_MON_N_WE     |                                                                     
        ------+------------------+---------------------------------------------------------------------
           16 | SEL_MON_P_WE     |                                                                     
        ------+------------------+---------------------------------------------------------------------
        14:12 | SEL_AUX_MON_N    | This bitfield selects the auxiliary monitor source for each channel 
              |                  | 000: Mon-N  -  DG                                                   
              |                  | 001: Mon-N  -  An-V-Ref                                             
              |                  | 010: Mon-N  -  An-V-Ref                                             
              |                  | 011: Mon-N  -  MI-0-04-Raw-N                                        
              |                  | 100: Mon-N  -  S-Gnd                                                
              |                  | 101: Mon-N  -  F-Gnd                                                
              |                  | 110: Mon-N  -  Int-ES                                               
              |                  | 111: Mon-N  -  Ref-Gnd                                              
        ------+------------------+---------------------------------------------------------------------
        10:08 | SEL_AUX_MON_P    | This bitfield selects the auxiliary monitor source for each channel 
              |                  | 000: Mon-P - Sense                                                  
              |                  | 001: Mon-P - MI4                                                    
              |                  | 010: Mon-P  -  MI-0-4                                               
              |                  | 011: Mon-P  -  MI-0-4-Raw-P                                         
              |                  | 100: Mon-P  -  N/A                                                  
              |                  | 101: Mon-P  -  N/A                                                  
              |                  | 110: Mon-P  -  Int-EF                                               
              |                  | 111: Mon-P  -  An-Diag                                              
        ------+------------------+---------------------------------------------------------------------
        06:04 | SEL_MON_N        | This bitfield selects the monitor source for each channel           
              |                  | 000: Mon-N  -  DG                                                   
              |                  | 001: Mon-N  -  An-V-Ref                                             
              |                  | 010: Mon-N  -  An-V-Ref                                             
              |                  | 011: Mon-N  -  MI-0-04-Raw-N                                        
              |                  | 100: Mon-N  -  S-Gnd                                                
              |                  | 101: Mon-N  -  F-Gnd                                                
              |                  | 110: Mon-N  -  Int-ES                                               
              |                  | 111: Mon-N  -  Ref-Gnd                                              
        ------+------------------+---------------------------------------------------------------------
        02:00 | SEL_MON_P        | This bitfield selects the monitor source for each channel           
              |                  | 000: Mon-P - Sense                                                  
              |                  | 001: Mon-P - MI4                                                    
              |                  | 010: Mon-P  -  MI-0-4                                               
              |                  | 011: Mon-P  -  MI-0-4-Raw-P                                         
              |                  | 100: Mon-P  -  N/A                                                  
              |                  | 101: Mon-P  -  N/A                                                  
              |                  | 110: Mon-P  -  Int-EF                                               
              |                  | 111: Mon-P  -  An-Diag                                              
        ------+------------------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_PMU_CTL']='''

    0x036C:    PE_CH_PMU_CTL - PMU Control

        PMU Control

        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                                                                                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | SEL_PMU_FV_WE   |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | CON_C_INT_0_WE  |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | PMU_GM_WE       |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | PMU_AV_WE       |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | SEL_ICL_SINK_WE |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | SEL_ICL_SRC_WE  |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | CON_PMU_FS_WE   |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | CON_FS_S_WE     |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SEL_PMU_FB_WE   |                                                                                                                                                                                                                                                                                                                                                              
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:13 | SEL_PMU_FV      | Forcing Voltage Options                                                                                                                                                                                                                                                                                                                                      
              |                 | Selects source of the input forcing voltage to the PMU                                                                                                                                                                                                                                                                                                       
              |                 | 000: F-Gnd                                                                                                                                                                                                                                                                                                                                                   
              |                 | 001: F0                                                                                                                                                                                                                                                                                                                                                      
              |                 | 010: F1                                                                                                                                                                                                                                                                                                                                                      
              |                 | 011: CV                                                                                                                                                                                                                                                                                                                                                      
              |                 | 100: Sense                                                                                                                                                                                                                                                                                                                                                   
              |                 | 101: Clamp-N                                                                                                                                                                                                                                                                                                                                                 
              |                 | 110: Clamp-P                                                                                                                                                                                                                                                                                                                                                 
              |                 | 111: AN_IN                                                                                                                                                                                                                                                                                                                                                   
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | CON_C_INT_0     | Stability/Compensation                                                                                                                                                                                                                                                                                                                                       
              |                 | This bitfield with CON_C_INT_1bitfield from PE_CH_LVL_SEL_PMU_CTL register controls different compensation capacitors that can be independently connected or disconnected to optimize PMU stability vs response and settling time. These compensation options only affect performance and loop stability when the channel is in a closed loop configuration. 
              |                 | Con-C-Int-0, Con-C-Int-1:                                                                                                                                                                                                                                                                                                                                    
              |                 | 0,0: C-Comp = Cmin , Max Cload (100 pF)                                                                                                                                                                                                                                                                                                                      
              |                 | 1,0: C-Comp = C-Int-0, Max Cload (1 nF)                                                                                                                                                                                                                                                                                                                      
              |                 | 0,1: C-Comp = C-Int-1, Max Cload (10 nF)                                                                                                                                                                                                                                                                                                                     
              |                 | 1,1: C-Comp = C-Int-0+C-int-1, Max Cload (11 nF)                                                                                                                                                                                                                                                                                                             
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:10 | PMU_GM          | PMU Gm mux select                                                                                                                                                                                                                                                                                                                                            
              |                 | This bit field selects the PMU Gm                                                                                                                                                                                                                                                                                                                            
              |                 | 00: Default Gm                                                                                                                                                                                                                                                                                                                                               
              |                 | 01: Default Gm / 3                                                                                                                                                                                                                                                                                                                                           
              |                 | 10: Default Gm / 8                                                                                                                                                                                                                                                                                                                                           
              |                 | 11: Default Gm / 24                                                                                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:08 | PMU_AV          | PMU Gain mux select                                                                                                                                                                                                                                                                                                                                          
              |                 | This bit field selects the PMU gain                                                                                                                                                                                                                                                                                                                          
              |                 | 00: gain 1                                                                                                                                                                                                                                                                                                                                                   
              |                 | 01: gain 2                                                                                                                                                                                                                                                                                                                                                   
              |                 | 10: gain 4                                                                                                                                                                                                                                                                                                                                                   
              |                 | 11: gain 8                                                                                                                                                                                                                                                                                                                                                   
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:06 | SEL_ICL_SINK    | Sink Current Clamp Level mux select                                                                                                                                                                                                                                                                                                                          
              |                 | This bit field selects the source of the clamp levels                                                                                                                                                                                                                                                                                                        
              |                 | 00: Clamp-N                                                                                                                                                                                                                                                                                                                                                  
              |                 | 01: CV (F2)                                                                                                                                                                                                                                                                                                                                                  
              |                 | 10: FI-Zero (Clamp = 0)                                                                                                                                                                                                                                                                                                                                      
              |                 | 11: VCC (Clamp off)                                                                                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | SEL_ICL_SRC     | Source Current Clamp Level mux select                                                                                                                                                                                                                                                                                                                        
              |                 | This bitfield selects the source of the clamp levels                                                                                                                                                                                                                                                                                                         
              |                 | 00: Clamp-P                                                                                                                                                                                                                                                                                                                                                  
              |                 | 01: CV (F2)                                                                                                                                                                                                                                                                                                                                                  
              |                 | 10: FI-Zero (Clamp = 0)                                                                                                                                                                                                                                                                                                                                      
              |                 | 11: VCC (Clamp off)                                                                                                                                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | CON_PMU_FS      | PMU Isolation  -  This bit field can connect or dis1 the PMU from the F/S pin                                                                                                                                                                                                                                                                                
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | CON_FS_S        | Measure Voltage Connect                                                                                                                                                                                                                                                                                                                                      
              |                 | This bitfield connects the F/S pin to the MV feedback voltage. This switch allows for isolating the capacitance associated with MV for high speed pin electronics applications                                                                                                                                                                               
              |                 | 0: MV to Sense(Disconnected)  -  Sense (HiZ)                                                                                                                                                                                                                                                                                                                 
              |                 | 1: MV to Sense(Connected)  -  Sense (F/S_#)                                                                                                                                                                                                                                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | SEL_PMU_FB      | If there is no alarm and at least one current range is active, This bitfield selects the feedback configuration                                                                                                                                                                                                                                              
              |                 | 00: Tight Loop (Configuration)                                                                                                                                                                                                                                                                                                                               
              |                 | 01: Local Sense (Configuration)                                                                                                                                                                                                                                                                                                                              
              |                 | 10: Remote Sense (Configuration)                                                                                                                                                                                                                                                                                                                             
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_PWR_DN1']='''

    0x0384:    PE_CH_PWR_DN1 - Channel Power Down Options1

        Channel Power Down Options1

        ------+-----------------+-----------------------------------------------------------------------------------
          Bit | Name            | Description                                                                       
        ------+-----------------+-----------------------------------------------------------------------------------
           31 | TJ_ON_WE        |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           30 | MI_ILC_ON_WE    |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           29 | ILC_ON_WE       |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           28 | S_GND_ON_WE     |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           27 | F_GND_ON_WE     |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           26 | F2_LVL_ON_WE    |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           25 | CLMP_LVL_ON_WE  |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           24 | VTT_LVL_ON_WE   |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           23 | F1_LVL_ON_WE    |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           22 | F0_LVL_ON_WE    |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           21 | MI_FI_ICI_ON_WE |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           20 | ICL_ON_WE       |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           19 | PMU_ON_WE       |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           18 | DRV_ON_WE       |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           17 | CH_BIAS_ON_WE   |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           16 | DAC_CEN_ON_WE   |                                                                                   
        ------+-----------------+-----------------------------------------------------------------------------------
           15 | TJ_ON           | Thermal monitor On, used for Power down                                           
        ------+-----------------+-----------------------------------------------------------------------------------
           14 | MI_ILC_ON       | Monitor Current-Current Load Compensation-On, *must always be written with a zero 
        ------+-----------------+-----------------------------------------------------------------------------------
           13 | ILC_ON          | Current Load Compensation-On, *must always be written with a zero                 
        ------+-----------------+-----------------------------------------------------------------------------------
           12 | S_GND_ON        | Sense Ground On, used for Power down                                              
        ------+-----------------+-----------------------------------------------------------------------------------
           11 | F_GND_ON        | Force Ground On, used for Power down                                              
        ------+-----------------+-----------------------------------------------------------------------------------
           10 | F2_LVL_ON       | F2 Level On, used for Power down                                                  
        ------+-----------------+-----------------------------------------------------------------------------------
           09 | CLMP_LVL_ON     | Clamp Level On, used for Power down                                               
        ------+-----------------+-----------------------------------------------------------------------------------
           08 | VTT_LVL_ON      | VTT Level On, used for Power down                                                 
        ------+-----------------+-----------------------------------------------------------------------------------
           07 | F1_LVL_ON       | Force level F1 on, used for Power down                                            
        ------+-----------------+-----------------------------------------------------------------------------------
           06 | F0_LVL_ON       | Force level F0 on, used for Power down                                            
        ------+-----------------+-----------------------------------------------------------------------------------
           05 | MI_FI_ICI_ON    | Monitor Current and Force current On, used for Power down                         
        ------+-----------------+-----------------------------------------------------------------------------------
           04 | ICL_ON          | Current CIamp On, used for Power down                                             
        ------+-----------------+-----------------------------------------------------------------------------------
           03 | PMU_ON          | Parametric measuring unit On, used for Power down                                 
        ------+-----------------+-----------------------------------------------------------------------------------
           02 | DRV_ON          | Driver On, used for Power down                                                    
        ------+-----------------+-----------------------------------------------------------------------------------
           01 | CH_BIAS_ON      | Channel Bias On, used for Power down                                              
        ------+-----------------+-----------------------------------------------------------------------------------
           00 | DAC_CEN_ON      | DAC Central On, used for Power down                                               
              |                 | 0 = power down                                                                    
              |                 | 1 = power up                                                                      
        ------+-----------------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_PWR_DN2']='''

    0x0388:    PE_CH_PWR_DN2 - Channel Power Down Options2

        Channel Power Down Options2

        ------+------------------------+-----------------------------------------------------------------
          Bit | Name                   | Description                                                     
        ------+------------------------+-----------------------------------------------------------------
           30 | FD_FEA_SG_WE           |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           29 | EN_FD_FEA_ON_WE        |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           28 | DA_FD_FEA_ON_WE        |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           22 | RTIO_EN_ASYNC_MD_ON_WE |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           21 | RTIO_EN_SYNC_MD_ON_WE  |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           20 | RTIO_EN_BASE_ON_WE     |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           19 | RTIO_DA_FO_MD_ON_WE    |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           18 | RTIO_DA_ASYNC_MD_ON_WE |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           17 | RTIO_DA_SYNC_MD_ON_WE  |                                                                 
        ------+------------------------+-----------------------------------------------------------------
           16 | RTIO_DA_BASE_ON_WE     |                                                                 
        ------+------------------------+-----------------------------------------------------------------
        15:14 | FD_FEA_SG              | Fine Delay Falling edge adjust swing, used for Power down       
        ------+------------------------+-----------------------------------------------------------------
           13 | EN_FD_FEA_ON           | Enable Fine Delay and Falling Edge Adjust, used for Power down  
        ------+------------------------+-----------------------------------------------------------------
           12 | DA_FD_FEA_ON           | Data Fine Delay and Falling Edge Adjust On, used for Power down 
        ------+------------------------+-----------------------------------------------------------------
           06 | RTIO_EN_ASYNC_MD_ON    | RTIO-En-Asynch-Mode-On, used for Power down                     
        ------+------------------------+-----------------------------------------------------------------
           05 | RTIO_EN_SYNC_MD_ON     | RTIO-En-Synch-Mode-On, used for Power down                      
        ------+------------------------+-----------------------------------------------------------------
           04 | RTIO_EN_BASE_ON        | RTIO-En-base-On, used for Power down                            
        ------+------------------------+-----------------------------------------------------------------
           03 | RTIO_DA_FO_MD_ON       | RTIO-Data-Fanout-Mode-On, used for Power down                   
        ------+------------------------+-----------------------------------------------------------------
           02 | RTIO_DA_ASYNC_MD_ON    | RTIO-Data-Asynch-Mode-On, used for Power down                   
        ------+------------------------+-----------------------------------------------------------------
           01 | RTIO_DA_SYNC_MD_ON     | RTIO-Data-Synch-Mode-On, used for Power down                    
        ------+------------------------+-----------------------------------------------------------------
           00 | RTIO_DA_BASE_ON        | RTIO-Data-base-On, used for Power down                          
              |                        | 0 = power down                                                  
              |                        | 1 = power up                                                    
        ------+------------------------+----------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_PWR_DN3']='''

    0x038C:    PE_CH_PWR_DN3 - Channel Power Down Options3

        Channel Power Down Options3

        ------+----------------------+-------------------------------------------------------------------------
          Bit | Name                 | Description                                                             
        ------+----------------------+-------------------------------------------------------------------------
           28 | CA_FD_FEA_ON_WE      |                                                                         
        ------+----------------------+-------------------------------------------------------------------------
           20 | RTIO_COMP_PH_2_ON_WE |                                                                         
        ------+----------------------+-------------------------------------------------------------------------
           19 | RTIO_COMP_BASE_ON_WE |                                                                         
        ------+----------------------+-------------------------------------------------------------------------
           18 | DIFF_COMP_ON_WE      |                                                                         
        ------+----------------------+-------------------------------------------------------------------------
           16 | COMP_A_ON_WE         |                                                                         
        ------+----------------------+-------------------------------------------------------------------------
           12 | CA_FD_FEA_ON         | Comparator A Fine Delay and Falling Edge Adjust On, used for Power down 
        ------+----------------------+-------------------------------------------------------------------------
           04 | RTIO_COMP_PH_2_ON    | RTIO-Comp-path-2-On, used for Power down                                
        ------+----------------------+-------------------------------------------------------------------------
           03 | RTIO_COMP_BASE_ON    | RTIO-Comp-Base-On, used for Power down                                  
        ------+----------------------+-------------------------------------------------------------------------
           02 | DIFF_COMP_ON         | Differential Comparator On, used for Power down                         
        ------+----------------------+-------------------------------------------------------------------------
           00 | COMP_A_ON            | Comp-A-On, used for Power down                                          
        ------+----------------------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_CH_RAF_CTL']='''

    0x037C:    PE_CH_RAF_CTL - Reset, Alarm and Flag Control

        Reset, Alarm and Flag Control

        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                                                                   
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | SP_OT_WE      |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | SEL_OT_WE     |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | OT_EN_WE      |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | SEL_ICL_WE    |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | ICL_FLG_EN_WE |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | EXT_ALM_EN_WE |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | INT_ALM_EN_WE |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | SP_FLG_WE     |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | OT_RST_WE     |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | ICL_RST_WE    |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SP_CH_RST_WE  |                                                                                                                                                                                                                                                                               
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | SP_OT         | Diagnostic mode Over Temperature                                                                                                                                                                                                                                              
              |               | A "1" in this field can force an over temperature latch to be set, it is used only for diagnostic mode.                                                                                                                                                                       
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | SEL_OT        | Select Over Temperature                                                                                                                                                                                                                                                       
              |               | The real time OT signal is latched to record if an OT condition ever happened. This bitfield then selects desired OT signal                                                                                                                                                   
              |               | 0: OT  -  RT-OT                                                                                                                                                                                                                                                               
              |               | 1: OT  -  L-OT                                                                                                                                                                                                                                                                
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | OT_EN         | Over Temperature Flag Enable                                                                                                                                                                                                                                                  
              |               | This bitfield can enable or disable OT flag.                                                                                                                                                                                                                                  
              |               | 0: OT-Flag  -  0 (Disabled)                                                                                                                                                                                                                                                   
              |               | 1: OT-Flag  -  OT (Active)                                                                                                                                                                                                                                                    
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | SEL_ICL       | Current Clamp Flag Signal Selection                                                                                                                                                                                                                                           
              |               | Real time source and sink clamp violations are latched and then combined into one real time current clamp signal. Similarly, both latched signals are combined into one latched clamp signal. This bitfield then selects the desired clamp signal.                            
              |               | 0: ICL  -  RT-ICL                                                                                                                                                                                                                                                             
              |               | 1: ICL  -  L-ICL                                                                                                                                                                                                                                                              
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | ICL_FLG_EN    | Current Clamp Alarm Flag Enable                                                                                                                                                                                                                                               
              |               | This bitfield can enable or disable a current clamp alarm flag                                                                                                                                                                                                                
              |               | 0: ICL-Flag  -  0 (disabled)                                                                                                                                                                                                                                                  
              |               | 1: ICL-Flag  -  ICL (Active)                                                                                                                                                                                                                                                  
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | EXT_ALM_EN    | External Alarm Enable                                                                                                                                                                                                                                                         
              |               | The ALARM_n pin is an open drain output with an optional internal pull up that indicates that a flag has been raised. This bitfield enables the external ALARM_n pin routed to FPGA.                                                                                          
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | INT_ALM_EN    | Internal Alarm Flag                                                                                                                                                                                                                                                           
              |               | The internal alarm may be used to protect the chip by placing it into HiZ. This bitfield enables the internal alarm.                                                                                                                                                          
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | SP_FLG        | Fault Enable                                                                                                                                                                                                                                                                  
              |               | One of the conditions that will raise a channel flag                                                                                                                                                                                                                          
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | OT_RST        | Over Temperature Flag Reset                                                                                                                                                                                                                                                   
              |               | A "1" in this field will reset the latched PE over-temperature signal. It is also reset upon Chip-Reset or when a power up reset (PU-Reset) occurs. It is self-clearing register bit that will always be read back as 0.                                                      
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | ICL_RST       | Current Clamp Flag Reset                                                                                                                                                                                                                                                      
              |               | A "1" in this field will reset the latched source and sink clamp fault signals. It is also reset upon Chip-Reset or when a power up reset (PU-Reset) occurs. It is self-clearing register bit that will always be read back as 0.                                             
        ------+---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | SP_CH_RST     | Cha                                                                                                                                                                                                                                                                           
              |               | A "1" in this field can execute a PE channel wide hardware reset, clearing all of the PE register bits for particular channel. It allows one channel to be reset while not disturbing any other channel. It is self-clearing register bit that will always be read back as 0. 
        ------+---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_FAULT']='''

    0x0108:    PE_FAULT - PE fault status

        This register provides status of PE Alarm signals. HSI2x combines all of the TX PE alarm signals into one and all the RX PE alarm signals into a second one. Both of these shared alarm lines are the only signals available to HS2 FPGA.

        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                     
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | AL_FLAG | Each bit represents the PE Alarm signal status. A "1" in the bit position indicates the corresponding PE Alarm was raised on the board with a pulse width greater than 1ms. Software will need to write a "1" to clear the bit. 
              |         | 0: PE TX Alarm Flag                                                                                                                                                                                                             
              |         | 1: PE RX Alarm Flag                                                                                                                                                                                                             
              |         | Each PE needs to be configured for external alarm monitoring. The following conditions can be enabled in PE to raise a flag.                                                                                                    
              |         | a) Over temperature fault                                                                                                                                                                                                       
              |         | b) Current clamp fault                                                                                                                                                                                                          
              |         | c) Serial port communication fault                                                                                                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PLL_STAT']='''

    0x0104:    PLL_STAT - PLL status register


        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                        
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | PLL_CLK100_ERR  | 100MHz FPGA input clock PLL lock error. 0: PLL Locks. 1: PLL has lost lock.  It is a sticky bit whenever PLL has lost lock.  Can be cleared by software via writing 1 to this bit. 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | PLL_CLK100_LOCK | 100MHz FPGA input clock PLL lock status; 1 indicates lock and 0 indicates not lock. This is the real time lock status bit                                                          
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PMU_CAL']='''

    0x0328:    PMU_CAL - PMU Levels Calibration co-efficient Ram

        This register contains the 16-bit coefficients for linearizing the PMU DACs in the pin electronics. Each level has 4 coefficients which are applied c0 +c1*Ref + c2*REF^2 + c3*REF^3
        The PMU supports 5 current ranges
        IRANGE  -  IR0 , Rsense  -  100 Kohms, Imax: +/- 4.096 uA
        IRANGE  -  IR1 , Rsense  -  10 Kohms, Imax: +/- 40.96 uA
        IRANGE  -  IR2 , Rsense  -  1 Kohms, Imax: +/- 409.6 uA
        IRANGE  -  IR3 , Rsense  -  100 ohms, Imax: +/- 4.096 mA
        IRANGE  -  IR4 , Rsense  -  10 ohms, Imax: +/- 40.96 mA
        C0 : LSB is 183.1uV.
        0x7FFF: +6V  -  LSB
        0x0000: 0V
        0x8000: -6.0V
        C1 : LSB is 1/ 2^(15)
        0x0000 = gain 0
        0x4000 = gain 0.5
        0x8000 = gain 1.0
        0xFFFF = gain 2.0  -  LSB
        C2 : LSB is 1 / 2^(30)
        0x7FFF = gain is +32767*(1/2^30)
        0x0000 = gain is 0
        0x8000 = gain is -32768*(1/2^30)
        C3 : LSB is 1 / 2^(45)
        0x7FFF = gain is +32767*(1/2^45)
        0x0000 = gain is 0
        0x8000 = gain is -32768*(1/2^45)
        The calibration formula for PMU_FV and PMU_FI is as follows, Note the reference is twos complement
        x1 = reference
        Vcal= c0 + ((c1*x1) and gt; and gt;15)  +  ((c2*x1*x1) and gt; and gt;30) + ((c3*x1*x1*x1) and gt; and gt;45)
        The calibration formula for PMU_IC is as follows, Note the reference is straight binary
        x1 = reference[7:0] // straight binary 0 to 0xff
        c0[7:0] : 2's compliment , bit[7] is sign bit
        c1[15:0] : LSB is 1/ 2^(15), 0x8000 = gain 1
        c2[15:0] : LSB is 1 / 2^(30)
        c3[15:0] : LSB is 1 / 2^(45)
        Vcal= c0 + ((c1*x1) and gt; and gt;15)  +  ((c2*x1*x1) and gt; and gt;30) + ((c3*x1*x1*x1) and gt; and gt;45)
        The calibration formula for PMU_VC is as follows, Note the reference is twos complement
        If PMU_FI_REF[15] == 0:
        x1 =  PMU_VC_REF.VCH[8:0] (where  bit 8 is sign bit)
        else:
        x1 = PMU_VC_REF.VCL[8:0] (where bit 8 is sign bit)
        c0[15:0] : LSB is 244.531uV (15.65e-3/64), 2's compliment , bit[15] is sign bit
        c1[15:0] : LSB is 1/ 2^(15), 0x8000 = gain 1
        c2[15:0] : LSB is 1 / 2^(30)
        c3[15:0] : LSB is 1 / 2^(45)
        Vcal= c0 + ((c1*x1) and gt; and gt;15)  +  ((c2*x1*x1) and gt; and gt;30) + ((c3*x1*x1*x1) and gt; and gt;45)
        Note: In the FPGA, x1 is multiplied by 64 prior to calculating Vcal.  This simplifies the calculation done in the FPGA.  The VC_C0 LSB is divided by 64 to account for the larger x1 value.  The VC C1, C2 and C3 LSB weights do not change.

        ------+--------+----------------------------------------------
          Bit | Name   | Description                                  
        ------+--------+----------------------------------------------
        15:00 | CALDAT | Calibration Coefficient                      
              |        | 0-3: apply to FV (c0, c1, c2, c3)            
              |        | 4-7: apply to FI IR0 Src (c0, c1, c2, c3)    
              |        | 8-11: apply to FI IR1 Src (c0, c1, c2, c3)   
              |        | 12-15: apply to FI IR2 Src (c0, c1, c2, c3)  
              |        | 16-19: apply to FI IR3 Src(c0, c1, c2, c3)   
              |        | 20-23: apply to FI IR4 Src (c0, c1, c2, c3)  
              |        | 24-27: apply to FI IR0 Sink (c0, c1, c2, c3) 
              |        | 28-31: apply to FI IR1 Sink (c0, c1, c2, c3) 
              |        | 32-35: apply to FI IR2 Sink (c0, c1, c2, c3) 
              |        | 36-39: apply to FI IR3 Sink (c0, c1, c2, c3) 
              |        | 40-43: apply to FI IR4 Sink (c0, c1, c2, c3) 
              |        | 44-47: apply to V Clamp (c0, c1, c2, c3)     
              |        | 48-51: apply to I Clamp IR0 (c0, c1, c2, c3) 
              |        | 52-55: apply to I Clamp IR1 (c0, c1, c2, c3) 
              |        | 56-59: apply to I Clamp IR2 (c0, c1, c2, c3) 
              |        | 60-63: apply to I Clamp IR3 (c0, c1, c2, c3) 
              |        | 64-67: apply to I Clamp IR4 (c0, c1, c2, c3) 
        ------+--------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_CAL_P']='''

    0x032C:    PMU_CAL_P - PMU Levels Calibration co-efficient Ram Pointer

        This register contains the ram pointer for PMU_CAL

        ------+-------+-----------------------------------------------------------------------
          Bit | Name  | Description                                                           
        ------+-------+-----------------------------------------------------------------------
        07:00 | ADR   | Pointer to PMU_CAL Ram. Auto-incs on each access to PMU_CAL register. 
        ------+-------+----------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_CFG']='''

    0x0314:    PMU_CFG - PMU Configuration

        PMU Configuration register.
        This register is used in FPGA Levels module, to send the corrected levels to the Force V/I and Clamp DACs based on the PMU configuration. This register is the API for SW to change Force V/I and Clamp DAC modes as well as enable measurement. DUT_CONNECT will control whether the PMU is connected and this will control what mode is enabled within the PMU when connected as VM, Local, or Remote (although remote not supported with MTP PMU).

        ------+---------+------------------------------------------
          Bit | Name    | Description                              
        ------+---------+------------------------------------------
           03 | MVMI_WE |                                          
        ------+---------+------------------------------------------
           02 | MVMI    | 0 = Measure Voltage, 1 = Measure Current 
        ------+---------+------------------------------------------
           01 | FVFI_WE | WE [0]                                   
        ------+---------+------------------------------------------
           00 | FVFI    | 0 = Force Voltage, 1 = Force Current     
        ------+---------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PMU_FI_COR']='''

    0x0334:    PMU_FI_COR - PMU Force Current Corrected value

        This register reads back the PMU Force Current Corrected level (after applying polynomial correction) as applied to the hardware.  It reflects the actual state of the hardware. This is updated when PMU_FI_REF is written. Note that writing to PMU_CAL will not cause an update of this corrected value or cause the PMU DAC to get a new value written.
        The voltage range of the F2 DAC is the same as the F0 DAC: {-2.91925V,+6.9115V}, and the voltage LSB is 150 uV.  Force zero current is achieved at the 1.0V level: (1.0/150uV) + 0x4C06 (offset) = 26128 (0x6610).
        Nominal +FS Force Current = +2.56V higher than Force zero current = +2.56V + 1.0V = +3.56V = 2.56/150uV + 0x6610 = 0xA8BB
        Nominal -FS Force Current = -2.56V lower than Force zero current = 1.0V - 2.56V = 0x6610 -2.56/150uV = 0x2365

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                      
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred during calibration. Cleared to 0 if no saturation occurred. 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL     | The PMU Force Current Corrected value                                                                                            
              |         | 0xFFFF: +6.9115V (Vmax)                                                                                                          
              |         | 0xA8BB: +FS Force current                                                                                                        
              |         | 0x6610:  1.0V = Force zero current                                                                                               
              |         | 0x2365:  -FS Force current                                                                                                       
              |         | 0x0000: -2.91925 V (Vmin)                                                                                                        
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FI_REF']='''

    0x031C:    PMU_FI_REF - PMU Force Current reference value

        This register specifies the PMU Force Current Reference level.  In order to obtain the desired current at the DUT pin, the reference level provided by this register is calibrated using data provided via the PMU_CAL register.  The result from the calibration process is then sent to DAC in the PMU Chip. See PMU_FI_COR register for the corrected value the hardware uses to get the value specified here.
        HSI2x uses the F2 DAC for FI.

        ------+-------+-----------------------------
          Bit | Name  | Description                 
        ------+-------+-----------------------------
        15:00 | VAL   | The PMU Force Current value 
        ------+-------+----------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FV_COR']='''

    0x0330:    PMU_FV_COR - PMU Force Voltage Corrected value

        This register reads back the PMU Force Voltage Corrected level (after applying polynomial correction) as applied to the hardware.  It reflects the actual state of the hardware. This is updated when PMU_FV_REF is written. Note that writing to PMU_CAL will not cause an update of this corrected value or cause the PMU DAC to get a new value written.
        Any corrected value above 0xBAB0 will be considered an overflow. The UNF_OVF bit will be set and the value 0xBAB0 will be written to the VAL field.

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                      
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred during calibration. Cleared to 0 if no saturation occurred. 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL     | The PMU Force Voltage corrected value                                                                                            
              |         | 0000 Hex: DC Level: -2.91925 V (Vmin)                                                                                            
              |         | BAB0 Hex: DC level: +4.25 V (max allowed)                                                                                        
              |         | Resolution (Res) = 150 uV                                                                                                        
              |         | Total DC Level Range = 9.8304 V                                                                                                  
              |         | VAL = Vmin + VAL(15:0) * Res                                                                                                     
              |         | VAL = -2.91925V + VAL(15:0) * 150 uV                                                                                             
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FV_REF']='''

    0x0318:    PMU_FV_REF - PMU Force Voltage reference value

        This register specifies the PMU Force Voltage level.  In order to obtain the desired voltage at the DUT pin, the reference level provided by this register is calibrated using data provided via the PMU_CAL register.  The result from the calibration process is then sent to DAC in the PE Chip. See PMU_FV_COR register for the corrected value the hardware uses to get the value specified here.
        HSI2x uses the F0 DAC for FV.

        ------+-------+-----------------------------
          Bit | Name  | Description                 
        ------+-------+-----------------------------
        15:00 | VAL   | The PMU Force Voltage value 
              |       | 7FFF Hex: +6V  -  LSB       
              |       | 0000 Hex: 0V                
              |       | 8000 Hex: -6.0V             
        ------+-------+----------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_IC_COR']='''

    0x033C:    PMU_IC_COR - PMU Clamp Current Corrected value

        This register reads back the PMU Force Current Clamp Corrected level (after applying polynomial correction) as applied to the hardware.  It reflects the actual state of the hardware. This is updated when PMU_IC_REF is written. Note that writing to PMU_CAL will not cause an update of this corrected value or cause the PMU DAC to get a new value written.

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                      
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred during calibration. Cleared to 0 if no saturation occurred. 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
        07:00 | VAL     | The PMU Current Clamp Corrected value                                                                                            
              |         | 0xFF: +FS value                                                                                                                  
              |         | 0x00:  0                                                                                                                         
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_IC_REF']='''

    0x0324:    PMU_IC_REF - Current Clamp reference value

        This register specifies the PMU Current Clamp level.  In order to obtain the desired current, the reference level provided by this register is calibrated using the PMU_CAL registers. The result from the calibration process is then sent to DAC in the PMU Chip. See PMU_IC_COR register for the corrected value the hardware uses to get the value specified here.
        There are two symmetrical Current Clamp levels. The source value comes directly from this register while the sink value inverts this value before using. HSI2x uses F3 DAC for IC.

        ------+-------+-----------------------------
          Bit | Name  | Description                 
        ------+-------+-----------------------------
        07:00 | VAL   | The PMU Current Clamp value 
              |       | Positive clamp range :      
              |       | 00 : 0                      
              |       | FF :  +IMAX  -  LSB         
              |       | Negative clamp range:       
              |       | 00: 0                       
              |       | FF : -IMAX + LSB            
        ------+-------+----------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_VC_COR']='''

    0x0338:    PMU_VC_COR - PMU Clamp Voltage Corrected value

        This register reads back the PMU Force Voltage Clamp Corrected level (after applying polynomial correction) as applied to the hardware.  It reflects the actual state of the hardware.
        Correction is applied when either PMU_VC_REF or PMU_FI_REF is written. Note that writing to PMU_CAL will not cause an update of this corrected value or cause the PMU DAC to get a new value written.

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                      
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred during calibration. Cleared to 0 if no saturation occurred. 
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL     | The PMU Voltage Clamp value                                                                                                      
              |         | 0000 Hex: DC Level: -2.91925 V (Vmin)                                                                                            
              |         | 69C0 Hex: DC Level: +4.0 V                                                                                                       
              |         | FFFF Hex: DC Level: +6.9115 V                                                                                                    
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_VC_REF']='''

    0x0320:    PMU_VC_REF - Voltage Clamp reference value

        This register specifies the PMU Voltage Clamp level.  In order to obtain the desired voltage, the reference level provided by this register is calibrated using the PMU_CAL registers. The result from the calibration process is then sent to DAC in the PMU Chip. See PMU_VC_COR register for the corrected value the hardware uses to get the value specified here.
        There is only one Voltage Clamp level in HSI2x and it uses the F1 DAC. The FW applies either the VCL or VCH clamp setting depending on force current value. VCL is used as the clamp value when forcing  and lt; 0mA (PMU_FI_REF.VAL[15] == 1); VCH is used as the clamp value when forcing  and gt;= 0mA (PMU_FI_REF.VAL[15] == 0)

        ------+--------+------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                  
        ------+--------+------------------------------------------------------------------------------------------------------------------------------
           19 | VCH_WE | WE [18:10]                                                                                                                   
        ------+--------+------------------------------------------------------------------------------------------------------------------------------
        18:10 | VCH    | The PMU Voltage Clamp High value used for FI. Note the hardware is capable of supporting only  -1.55V to +3.55V Clamp range. 
              |        | 0FF Hex: +4V  -  LSB                                                                                                         
              |        | 000 Hex: 0V                                                                                                                  
              |        | 100 Hex: -4.0V                                                                                                               
        ------+--------+------------------------------------------------------------------------------------------------------------------------------
           09 | VCL_WE | WE [8:0]                                                                                                                     
        ------+--------+------------------------------------------------------------------------------------------------------------------------------
        08:00 | VCL    | The PMU Voltage Clamp Low value used for FI. Note the hardware is capable of supporting only  -1.55V to +3.55V Clamp range.  
              |        | 0FF Hex: +4V  -  LSB                                                                                                         
              |        | 000 Hex: 0V                                                                                                                  
              |        | 100 Hex: -4.0V                                                                                                               
        ------+--------+------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PREV_DUT_CONNECT']='''

    0x030C:    PREV_DUT_CONNECT - Hydrant for reading previous SPI bitstream sent to SE and DUT Connect Switches

        ONLY used for HW checks. Not for SW use.
        This provides the values in SPI chain from previous state of switches.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | DATA  | SPI bitstream values returned from last SPI update of SE or DUT Safe switch as hydrant interface. Each SE has 16 sets of 12 bits to control P/N pairs for each channel (first set is TX0): 
              |       | [11:0] = {Spare DRV N, Spare DR P, CM DRV N, CM DRV P, CM DUT N, CM DUT P, AC N, AC P, DC N, DC P, PMU DUT N, PMU DUT P}                                                                   
              |       | For address 0, the switch bits are as defined above, with the RX bits shifted by 16:                                                                                                       
              |       | Bits        Definition                                                                                                                                                                     
              |       | [31:28]  0                                                                                                                                                                                 
              |       | [27:16]  RX 1_P/0_N bits as defined above                                                                                                                                                  
              |       | [15:12]  0                                                                                                                                                                                 
              |       | [11:0]    TX 1_P/0_N bits as defined above                                                                                                                                                 
              |       | Address mapping:                                                                                                                                                                           
              |       | 0-15: SE FPGA 3 RX Relay Control (as [11+16:16]), SE FPGA 1 TX (as [11:0])                                                                                                                 
              |       | 16-31: SE FPGA 4 RX Relay Control (as [11+16:16]), SE FPGA 2 TX (as [11:0])                                                                                                                
              |       | 32-33: DUT Safe TX (Addr 33, bit 31 is TX31 N, Addr 32, bit0 is TX0 P)                                                                                                                     
              |       | 34-35: DUT Safe RX (Addr 35, bit 23 is RX30 N, Addr 34, bit0 is RX0 P)                                                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PREV_DUT_CONNECT_P']='''

    0x0310:    PREV_DUT_CONNECT_P - Pointer for PREV_DUT_CONNECT hydrant


        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                        
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | ADR_WE |                                                                                                                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:00 | ADR    | Pointer to next 32bit section to access from PREV_DUT_CONNECT register.  Auto-incs on each access to PREV_DUT_CONNECT and wraps back to 0 on last read. Values above 27 will be same as writing 0. 
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['SE_RLY_PWR']='''

    0x010C:    SE_RLY_PWR - SE FPGA Relay Power Control

        DUT connections should start open until software enables the relay power for the switches controlled by the SE FPGAs. TX and RX switches are disabled at power up by a pullup when the SE and HS2 FPGAs have not been programmed. Once the HS2 FPGA has been programmed, FPGA init value and the FPGA reset will ensure the disable will be active. Software must program this register to 0 for both fields before enabling normal operation  -  no changes to DUT_CONNECT will be able to close a relay until the power disable has been removed.

        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                               
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | RX_DIS | Disable power to all relays controlling the DUT paths for RX pins controlled by the two RX SE FPGAs. Software must write this register before using DUT_CONNECT or relays will not close. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | TX_DIS | Disable power to all relays controlling the DUT paths for TX pins controlled by the two TX SE FPGAs. Software must write this register before using DUT_CONNECT or relays will not close. 
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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


        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | LVL_BUSY       | The Levels module is busy. This is the OR of all the bits in the LVL_STATUS register. This includes the status from PMU_DAC/ADC/PMU_SPI/RLY_TMR busy bits. 
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | SPI_RLY_BUSY   | Drive connection, SPI0, SPI1, or DUT_SAFE relay/switch matrices busy.                                                                                      
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
        20:19 | AL_FLAG        | Mirror of PE_FAULT.AL_FLAG                                                                                                                                 
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | PMU_BERR       | Mirror of LVL_STATUS.PMU_BERR                                                                                                                              
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | LVL_RLY_BUSY   | Mirror of LVL_STATUS.RLY_BUSY                                                                                                                              
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | PMU_BUSY       | Mirror of LVL_STATUS.PMU_BUSY                                                                                                                              
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | ADC_BUSY       | Mirror of LVL_STATUS.ADC_BUSY                                                                                                                              
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | DAC_BUSY       | Mirror of LVL_STATUS.DAC_BUSY                                                                                                                              
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | CM_DAC_BUSY    | Mirror of CM_DAC_CSR.DBUSY                                                                                                                                 
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | TRIG_ERR_2     | This is a mirror of TRIG_ERR_2 of TRIG_CSR register                                                                                                        
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | TRIG_ERR_1     | This is a mirror of TRIG_ERR_1 of TRIG_CSR register                                                                                                        
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | TRIG_CSR_ARM_2 | This is a mirror of the TRIG_CSR register ARM_2 bit.                                                                                                       
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | TRIG_CSR_ARM_1 | This is a mirror of the TRIG_CSR register ARM_1 bit.                                                                                                       
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | SV_CSR_OF      | This is a mirror of the SV3D_CSR register OF bit.                                                                                                          
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SV_CSR_SV_BSY  | This is a mirror of the SV3D_CSR register SV_BSY bit                                                                                                       
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | SV_CSR_DB_RDYB | This is a mirror of the SV3D_CSR register DB_RDYB bit.                                                                                                     
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | SV_CSR_DB_RDYA | This is a mirror of the SV3D_CSR register DB_RDYA bit.                                                                                                     
        ------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------ 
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
registry['help']['reg']['SV_CSR']='''

    0x0200:    SV_CSR - Control/Status of Introspect SV3D


        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                     
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | RST        | Writing a `1' to this bit generates a reset pulse to SV3D module. This is a self-clearing bit.                                                                  
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | OF         | After more than 4K data are received from SV3D module and written to internal memory, this overflow flag will assert. This bit is cleared by writing `1' to it. 
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SPI_SEL_WE |                                                                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | SPI_SEL    | Select between one of the two SPI_CS from CPIN SPI controller; 0: SPI_CS0; 1: SPI_CS1                                                                           
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SV_BSY     | Indicates that the SV3D module is busy. This bit is mirrored in the STATUS register                                                                             
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | DB_RDYB    | Indicates that the SV3D databus is ready. (Busy when 0) This bit is mirrored in the STATUS register.                                                            
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DB_RDYA    | Indicates that the SV3D databus is ready. (Busy when 0) This bit is mirrored in the STATUS register.                                                            
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SV_DAT']='''

    0x0208:    SV_DAT - SV3D data read hydrant

        This is the data hydrant for host reading data from internal memory that stores data from SV3D module.

        ------+-------+------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                          
        ------+-------+------------------------------------------------------------------------------------------------------
        31:00 | DAT   | 32-bit data from Introspect SV3D. The register can be write by the host for diagnostic purpose only. 
        ------+-------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SV_DAT_P']='''

    0x020C:    SV_DAT_P - SV3D data read hydrant pointer

        SV_DAT_P is the read pointer for the SV_DAT hydrant. It auto-increments by one on read or write (only for diagnostic purpose) of SV_DAT from the host.

        ------+--------+---------------------------------------------------
          Bit | Name   | Description                                       
        ------+--------+---------------------------------------------------
           12 | PTR_WE |                                                   
        ------+--------+---------------------------------------------------
        11:00 | PTR    | Indicated data read from internal memory by host. 
        ------+--------+--------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SV_PTI_CNT']='''

    0x0214:    SV_PTI_CNT - Counter for data captured from SV3D

        This register is the counter that indicates how many data captured from SV3D module. SW can write zero to clear it.

        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | EN_WE  |                                                                                                                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | EN     | Enable the counter                                                                                                                                                                                          
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | VAL_WE |                                                                                                                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:00 | VAL    | Indicated how many data captured from SV3D module. The max value is 4096. If more than 4K data is captured, the VAL field remains at its max value 4K and the overflow flag in SV_CSR register will assert. 
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SV_PTI_P']='''

    0x0210:    SV_PTI_P - SV3D data write pointer

        SV_DAT_P is the write pointer to the internal memory that stores data from SV3D module. It auto-increments by one on write to the FPGA internal memory. SW can write zero to clear it.

        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                                                                                                                       
        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | PTR_WE |                                                                                                                                                                                                                                                                                                                                   
        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:00 | PTR    | Write pointer position to internal memory. The max value is 4095. After the write pointer reaches its max value, if more data are received from SV3D module, this write pointer wraps around and new data overwrites previous data in the internal FPGA memory. If this occurs, the overflow flag in SV_CSR register will assert. 
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['TRIG_CSR']='''

    0x0218:    TRIG_CSR - Trigger Control

        Event and trigger control

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                                                                                                                                                                                                                                   
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | EV_RB_2        | Event/trigger 2 read back                                                                                                                                                                                                                                                                                                                     
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | EV_RB_1        | Event/trigger 1 read back                                                                                                                                                                                                                                                                                                                     
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | TRIG_ERR_2     | This bit is set when a trigger is received before processing of the previous trigger is complete for trigger/event 2. In these cases, the trigger is ignored, and this bit is set to `1'. Sticky bit can be cleared by writing a `1' to it.                                                                                                   
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | TRIG_ERR_1     | This bit is set when a trigger is received before processing of the previous trigger is complete for trigger/event 1. In these cases, the trigger is ignored, and this bit is set to `1'. Sticky bit can be cleared by writing a `1' to it.                                                                                                   
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | HWTRIG_EN_2_WE |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | HWTRIG_EN_2    | When this bit is set to `1', it enables the HW trigger (backplane segbus event) for event out 2                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | HWTRIG_EN_1_WE |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | HWTRIG_EN_1    | When this bit is set to `1', it enables the HW trigger (backplane segbus event) for event out 1                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | SW_TRIG_2      | Software trigger for event/trigger2. This is a self-clearing bit. Logically OR'd with incoming segbus event (hardware) trigger.                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SW_TRIG_1      | Software trigger for event/trigger1. This is a self-clearing bit. Logically OR'd with incoming segbus event (hardware) trigger.                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | ARM_2_WE       |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | ARM_2          | Arm for event/trigger 2. See description for ARM_1.                                                                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | ARM_1_WE       |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | ARM_1          | Arm for event/trigger 1. Written by software to `1' to indicate the FPGA should start monitoring for incoming event. It is cleared when a trigger is received. This bit can be written at the same time as other register bits in this register, and they will be applied prior to enabling arm. This bit is mirrored in the STATUS register. 
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | TRIG_SEL_2_WE  |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | TRIG_SEL_2     | Selects trigger 2 to SV3D between FPGA event out 2 and DUT event out 2; 0: FPGA event, 1: DUT event                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | TRIG_SEL_1_WE  |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | TRIG_SEL_1     | Selects trigger 1 to SV3D between FPGA event out 1 and DUT event out 1; 0: FPGA event, 1: DUT event                                                                                                                                                                                                                                           
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | EV_SEL_2_WE    |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        06:04 | EV_SEL_2       | Selects 1 of 8 event signals for FPGA event out 2                                                                                                                                                                                                                                                                                             
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | EV_SEL_1_WE    |                                                                                                                                                                                                                                                                                                                                               
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | EV_SEL_1       | Selects 1 of 8 event signals for FPGA event out 1                                                                                                                                                                                                                                                                                             
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRIG_DLY_1']='''

    0x021C:    TRIG_DLY_1 - Trigger Delay for trigger 1

        Trigger delay for event/trigger 1.
        Note that there is a restriction that the interval between triggers will never be less that the trigger delay setting, i.e., a trigger will never arrive while a previous trigger delay is still in-progress. Otherwise, the trigger will be ignored and the TRIG_ERR bit will be assert in TRIG_CSR register to indicate error condition

        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                           
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | DVAL_1_WE |                                                                                                                                                                                                       
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        14:00 | DVAL_1    | Number of core clock cycles to be inserted between a event being received and the trigger/event going out for event out 1. Range from 0ns (DVAL_1 0x0) to 655340ns (DVAL_1 0x7fff) in step size 20ns. 
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRIG_DLY_2']='''

    0x0220:    TRIG_DLY_2 - Trigger Delay for trigger 2

        Trigger delay for event/trigger 2.
        Note that there is a restriction that the interval between triggers will never be less that the trigger delay setting, i.e., a trigger will never arrive while a previous trigger delay is still in-progress. Otherwise, the trigger will be ignored and the TRIG_ERR bit will be assert in TRIG_CSR register to indicate error condition

        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                           
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | DVAL_2_WE |                                                                                                                                                                                                       
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        14:00 | DVAL_2    | Number of core clock cycles to be inserted between a event being received and the trigger/event going out for event out 2. Range from 0ns (DVAL_2 0x0) to 655340ns (DVAL_2 0x7fff) in step size 20ns. 
        ------+-----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                  |  Address | Description                                                                                 
----------------------+ ---------+---------------------------------------------------------------------------------------------
ADC_ACCUM             |  0x0404  | PMU ADC accumulator read back                                                               
ADC_CAL               |  0x0408  | PMU ADC Calibration co-efficient Ram                                                        
ADC_CAL_MODE          |  0x041c  | ADC calibration mode select                                                                 
ADC_CAL_P             |  0x040c  | PMU ADC Calibration co-efficient Ram Pointer                                                
ADC_CSR               |  0x0400  | PMU ADC Control register                                                                    
ADC_MEAS              |  0x0410  | ADC Raw Measure RAM Data                                                                    
ADC_MEAS_P            |  0x0414  | ADC Raw Measure RAM Index                                                                   
ADC_MEAS_STIME        |  0x0418  | ADC Measure Settling Time                                                                   
CAL_RLY_0_STIME       |  0x0618  | Cal and Signal Relay Settling Timer SPI 0                                                   
CAL_RLY_1_STIME       |  0x061c  | Cal and Signal Relay Settling Timer SPI 1                                                   
CAL_RLY_CAL_0         |  0x0604  | DCV calibration relays                                                                      
CAL_RLY_CAL_0_PREV    |  0x0610  | Debug ONLY. Previous value of switch  -  shifted out on last `GO'                           
CAL_RLY_CAL_1A        |  0x0608  | DCV calibration relays. SPI1 LSB.                                                           
CAL_RLY_CAL_1B        |  0x060c  | DCV calibration relays. SPI1 MSB.                                                           
CAL_RLY_CAL_1_PREV    |  0x0614  | Debug ONLY. Previous value of switch  -  shifted out on last `GO'                           
CAL_RLY_CTL           |  0x0600  | Global Relay Matrix control register with GO, INVALID, and BUSY bits for each SPI interface.
CM_DAC_COR            |  0x051c  | calibration corrected DAC value                                                             
CM_DAC_CSR            |  0x0500  | Control and status                                                                          
CM_DAC_NOM            |  0x0520  | CM Nominal (0 current flow) voltage                                                         
CM_DAC_REF            |  0x0504  | DAC ref voltage                                                                             
CM_DAC_STIME          |  0x0508  | Common Mode DAC settling time                                                               
CM_VCAL_GAIN          |  0x0518  | DAC voltage calibration gain                                                                
CM_VCAL_OFFSET        |  0x0514  | DAC voltage calibration offset                                                              
DAC_F0_OVERLAP        |  0x0348  | Number of DAC F0 Overlap bits                                                               
DAC_F1_OVERLAP        |  0x034c  | Number of DAC F1 Overlap bits                                                               
DAC_F2_OVERLAP        |  0x0350  | Number of DAC F2 Overlap bits                                                               
DBG_CM_DAC_RD         |  0x0510  | Common Mode DAC read register                                                               
DBG_CM_DAC_WR         |  0x050c  | Common Mode DAC write register                                                              
DBG_DUT_CONNECT       |  0x0308  | Per-pin direct access to connect relays and DUT Safe switches                               
DBG_PE_SPI_CMD        |  0x039c  | DEBUG ONLY: Raw SPI CMD to send to MTP                                                      
DBG_PE_SPI_DATA       |  0x03a0  | DEBUG ONLY: Raw SPI write/read to/from MTP                                                  
DMA_CPUL              |  0x0024  | Current DMA Cpu address (lower).                                                            
DMA_CPUU              |  0x0028  | Current DMA Cpu address (upper)                                                             
DMA_CSR               |  0x0020  | None                                                                                        
DSQ_BASE              |  0x0038  | None                                                                                        
DSQ_CTL               |  0x0030  | Control and Sequencer debug info                                                            
DSQ_MCTR              |  0x003c  | Count of 64bit words sent to measure Fifo.                                                  
DSQ_MEM               |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                                    
DSQ_MEM_P             |  0x004c  | None                                                                                        
DSQ_MFIFO             |  0x0040  | None                                                                                        
DSQ_MFIFO_P           |  0x0044  | None                                                                                        
DSQ_STAT              |  0x0034  | Status and Error flags                                                                      
DUT_CONNECT           |  0x0304  | Per-pin, DUT pin connect/disconnect                                                         
DUT_CONNECT_STIME     |  0x0340  | DUT Connection Relay Settle Time                                                            
DUT_SAFE_STIME        |  0x0344  | DUT Safe Switches Settle Time                                                               
EVDSQ                 |  0x00d0  | Data Sequencer Flag map                                                                     
EVGEN                 |  0x00d8  | Event Generator                                                                             
EVMAP                 |  0x00d4  | Segment Event to Link Map                                                                   
EVRDBG                |  0x00e4  | Remote Event Debug                                                                          
EVRGEN                |  0x00e0  | Remote Event Generator                                                                      
FPGA_DIAG             |  0x00f8  | FieldNames: B0, B1, B2, B3                                                                  
FPGA_REV              |  0x00fc  | FPGA Revision                                                                               
GPIO                  |  0x0204  | General Purpose IOs                                                                         
I2C_CSR               |  0x0070  | I2C Config, Control, and Status                                                             
I2C_RD                |  0x0078  | I2C Read                                                                                    
I2C_WR                |  0x0074  | I2C Write                                                                                   
ILA_CSR               |  0x1f00  | ILA Control and Status                                                                      
ILA_DAT               |  0x1f08  | ILA Capture ram data                                                                        
ILA_DAT_P             |  0x1f04  | ILA Capture ram Pointer                                                                     
ILA_TRG_HO            |  0x1f18  | ILA Trigger Hold Off                                                                        
ILA_TRG_LOC           |  0x1f0c  | ILA Trigger Location                                                                        
ILA_TRG_MSK           |  0x1f14  | ILA Trigger data Mask                                                                       
ILA_TRG_VAL           |  0x1f10  | ILA Trigger data Value                                                                      
JTAG_CSR              |  0x0060  | Jtag Config, Control, and Status                                                            
JTAG_RD0              |  0x0068  | JTAG read shifted in data (port 0)                                                          
JTAG_RD1              |  0x006c  | JTAG read shifted in data (port 1)                                                          
JTAG_WR               |  0x0064  | JTAG write                                                                                  
LVL_STATUS            |  0x0300  | Levels, ADC, PMU Busy                                                                       
PE_CEN_CHIP_ID        |  0x0354  | Chip Identification                                                                         
PE_CEN_INT_ALARM      |  0x0398  | Internal Alarm                                                                              
PE_CEN_MON_CTL        |  0x035c  | Monitor Control                                                                             
PE_CEN_PWR_CTL        |  0x0358  | PLL control, Termination Control, Power Down Options                                        
PE_CEN_PWR_DN1        |  0x0360  | Power Down Options 1                                                                        
PE_CH_ANALOG_CTL      |  0x0368  | Analog Control                                                                              
PE_CH_DA_PATH_CTL     |  0x0378  | Data Path Control                                                                           
PE_CH_DIAG            |  0x0394  | Diagnostics                                                                                 
PE_CH_EN_PATH_CTL     |  0x0374  | Enable Path Control                                                                         
PE_CH_FLG_STAT        |  0x0364  | Flag Status                                                                                 
PE_CH_ICLAMP_DPC_CTL  |  0x0380  | F3 Current Clamp DAC Level                                                                  
PE_CH_LVL_SEL_PMU_CTL |  0x0370  | Level Selection/PMU control                                                                 
PE_CH_MON_CTL         |  0x0390  | Monitor Control                                                                             
PE_CH_PMU_CTL         |  0x036c  | PMU Control                                                                                 
PE_CH_PWR_DN1         |  0x0384  | Channel Power Down Options1                                                                 
PE_CH_PWR_DN2         |  0x0388  | Channel Power Down Options2                                                                 
PE_CH_PWR_DN3         |  0x038c  | Channel Power Down Options3                                                                 
PE_CH_RAF_CTL         |  0x037c  | Reset, Alarm and Flag Control                                                               
PE_FAULT              |  0x0108  | PE fault status                                                                             
PLL_STAT              |  0x0104  | PLL status register                                                                         
PMU_CAL               |  0x0328  | PMU Levels Calibration co-efficient Ram                                                     
PMU_CAL_P             |  0x032c  | PMU Levels Calibration co-efficient Ram Pointer                                             
PMU_CFG               |  0x0314  | PMU Configuration                                                                           
PMU_FI_COR            |  0x0334  | PMU Force Current Corrected value                                                           
PMU_FI_REF            |  0x031c  | PMU Force Current reference value                                                           
PMU_FV_COR            |  0x0330  | PMU Force Voltage Corrected value                                                           
PMU_FV_REF            |  0x0318  | PMU Force Voltage reference value                                                           
PMU_IC_COR            |  0x033c  | PMU Clamp Current Corrected value                                                           
PMU_IC_REF            |  0x0324  | Current Clamp reference value                                                               
PMU_VC_COR            |  0x0338  | PMU Clamp Voltage Corrected value                                                           
PMU_VC_REF            |  0x0320  | Voltage Clamp reference value                                                               
PREV_DUT_CONNECT      |  0x030c  | Hydrant for reading previous SPI bitstream sent to SE and DUT Connect Switches              
PREV_DUT_CONNECT_P    |  0x0310  | Pointer for PREV_DUT_CONNECT hydrant                                                        
RSRC_MSK              |  0x00f0  | Resource Mask hydrant                                                                       
RSRC_MSK_P            |  0x00f4  | Resource Mask Hydrant pointer                                                               
SBUS_CTL              |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                                     
SBUS_LFSR             |  0x00e8  | Segbus LFSR test register                                                                   
SBUS_LFSRU            |  0x00ec  | Segbus LFSR upper test register                                                             
SBUS_STAT             |  0x0014  | SegBus Interface Information, Speed readback                                                
SEG_DIAG              |  0x0000  | FieldNames: B0, B1, B2, B3                                                                  
SEG_LFSR              |  0x0018  | Segment Linear Feedback Shift Register                                                      
SEG_LFSRU             |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                           
SEG_STATL             |  0x0008  | Segment Status (lower 32-bits)                                                              
SEG_STATU             |  0x000c  | Segment Status (upper 32-bits)                                                              
SE_RLY_PWR            |  0x010c  | SE FPGA Relay Power Control                                                                 
SPI_CSR               |  0x0080  | SPI Control, Config and Status                                                              
SPI_RD                |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR                  
SPI_RD_DMA            |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes           
SPI_WR                |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in              
STATUS                |  0x0100  | Global status register                                                                      
STP_CSR               |  0x0058  | StatusPoller control/status register                                                        
STP_INSTR             |  0x0050  | None                                                                                        
STP_INSTR_P           |  0x0054  | None                                                                                        
SV_CSR                |  0x0200  | Control/Status of Introspect SV3D                                                           
SV_DAT                |  0x0208  | SV3D data read hydrant                                                                      
SV_DAT_P              |  0x020c  | SV3D data read hydrant pointer                                                              
SV_PTI_CNT            |  0x0214  | Counter for data captured from SV3D                                                         
SV_PTI_P              |  0x0210  | SV3D data write pointer                                                                     
TAGDELAY              |  0x0004  | Tag and Delay Accum value                                                                   
TRIG_CSR              |  0x0218  | Trigger Control                                                                             
TRIG_DLY_1            |  0x021c  | Trigger Delay for trigger 1                                                                 
TRIG_DLY_2            |  0x0220  | Trigger Delay for trigger 2                                                                 
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_HSI2x/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
