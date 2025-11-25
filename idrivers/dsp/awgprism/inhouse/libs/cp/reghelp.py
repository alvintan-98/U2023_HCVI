#!/usr/bin/python3
# Tue Mar  7 14:06:25 2023
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['ADCHSCSR']='''

    0x0540:    ADCHSCSR - ADC HS CSR IDELAY Control


        ------+--------+---------------------------
          Bit | Name   | Description               
        ------+--------+---------------------------
           31 | RST_WE |                           
        ------+--------+---------------------------
           30 | RST    | 1-place ADCHS into reset, 
        ------+--------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['ADCSPI_CSR']='''

    0x0530:    ADCSPI_CSR - ADC HR SPI CSR

        Configure SPI operation for ADCLS, selecting bit speed and port.
        Changes to the SPI_CSR while SPI_WR operations or SPI_RD_DMA operations are active will produce undefined results.
        Not used in MB.

        ------+---------+------------------------------------------------------------------------------
          Bit | Name    | Description                                                                  
        ------+---------+------------------------------------------------------------------------------
           31 | BUSY    | Controller is busy                                                           
        ------+---------+------------------------------------------------------------------------------
        26:24 | SM      | Current state of SPI State Machine                                           
              |         | 000: Idle state                                                              
              |         | Non-Zero: Not Idle State                                                     
        ------+---------+------------------------------------------------------------------------------
        23:22 | RD_PTR  | Current state of SPI read pointer                                            
        ------+---------+------------------------------------------------------------------------------
           17 | RD_ERR  | A SPI RD register write occurred while the SM was busy. Write a one to clear 
        ------+---------+------------------------------------------------------------------------------
           16 | WR_ERR  | A CSR write occurred while the SM was busy. Write a one to clear             
        ------+---------+------------------------------------------------------------------------------
        10:09 | MODE    | CPOL, CPHA  Strapped for ADCLS                                               
              |         | 00 = Mode 0                                                                  
              |         | 01 = Mode 1 (Same as mode 3 but with inverted clock)                         
              |         | 10 = Mode 2 (Same as mode 0 but with inverted clock)                         
              |         | 11= Mode 3                                                                   
        ------+---------+------------------------------------------------------------------------------
           08 | GLBL_WE | WE [7]                                                                       
        ------+---------+------------------------------------------------------------------------------
           07 | GLBL_OE | Global tri-state of SPI bus (weak pull-up)                                   
        ------+---------+------------------------------------------------------------------------------
           06 | PORT_WE | WE [4]                                                                       
        ------+---------+------------------------------------------------------------------------------
           04 | PORT    | Select SPI port for operation.                                               
              |         | 0 = No Device selected (Puts device in Loopback mode)                        
              |         | 1 = Device 0 (cs0) selected.                                                 
        ------+---------+------------------------------------------------------------------------------
        01:00 | SPEED   | Strapped for ADCLS                                                           
              |         | 0 = 10 MHz operation. (10.42 MHz)                                            
              |         | 1 = 20 MHz operation  (20.83 MHz)                                            
              |         | 2 = 30 MHz operation (31.25MHz)                                              
              |         | 3 = 8   MHz operation (7.8 MHz)                                              
        ------+---------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['ADCSPI_RD']='''

    0x0538:    ADCSPI_RD - ADC HR SPI Read

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.
        Not used in MB.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | DAT   | Data shifted in from SPI_WR command.  Data shifts in the LSB of the current byte pointed to 
              |       | by the read pointer.                                                                        
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADCSPI_RD_DMA']='''

    0x053C:    ADCSPI_RD_DMA - ADC HR SPI Read DMA

        Read operation is flow-controlled, performing a 32 bit shift operation on the selected SPI device.  X's are shifted out while the readbits are
        collected for return.
        Not used in MB.

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        31:00 | DAT   | 32-bit read-back data. 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['ADCSPI_WR']='''

    0x0534:    ADCSPI_WR - ADC HR SPI Write

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.
        Not used in MB.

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
registry['help']['reg']['ADCTAP']='''

    0x0544:    ADCTAP - ADC Data Window Tap Control


        ------+----------+----------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                            
        ------+----------+----------------------------------------------------------------------------------------
           29 | LSDEC    | 1-Decrement LSTAP                                                                      
        ------+----------+----------------------------------------------------------------------------------------
           28 | LSINC    | 1-Increment LSTAP                                                                      
        ------+----------+----------------------------------------------------------------------------------------
           24 | LSTAP_WE | WE [21:16]                                                                             
        ------+----------+----------------------------------------------------------------------------------------
        21:16 | LSTAP    | 64 taps (32 actual IDEL taps, LSbit toggles which bits are value or value+1, railed at 
              |          | max)                                                                                   
        ------+----------+----------------------------------------------------------------------------------------
           13 | HSDEC    | 1-Decrement HSTAP                                                                      
        ------+----------+----------------------------------------------------------------------------------------
           12 | HSINC    | 1-Increment HSTAP                                                                      
        ------+----------+----------------------------------------------------------------------------------------
           08 | HSTAP_WE | WE [4:0]                                                                               
        ------+----------+----------------------------------------------------------------------------------------
        04:00 | HSTAP    | (32 actual IDEL Taps)                                                                  
        ------+----------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_MAX']='''

    0x0598:    ADC_MAX - ADC Raw Code Max Value

        This register is intended for HW and FW debug.   Status not passed to CPU domain in a safe asynchronous manner.

        ------+---------+----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                  
        ------+---------+----------------------------------------------------------------------------------------------
        31:16 | CH1_MAX | This value should always be a positive absolute value of the min or max raw value since      
              |         | the last over-range reset request.  At least 2 consecutive matched reads required to confirm 
              |         | value is settled.                                                                            
        ------+---------+----------------------------------------------------------------------------------------------
        15:00 | CH0_MAX | This value should always be a positive absolute value of the min or max raw value since      
              |         | the last over-range reset request.  At least 2 consecutive matched reads required to confirm 
              |         | value is settled.                                                                            
        ------+---------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CAL_CSR']='''

    0x0700:    CAL_CSR - Calibration Control  and amp; Status

        Note all SRC fields in this register support resource 0-7, and all DIG fields in this register support resource 8-15.

        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
          Bit | Name                    | Description                                                                                                           
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           15 | DIG_ADC_CAL_DIS_WE      |                                                                                                                       
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           14 | DIG_ADC_CAL_DIS         | 0 - DIG DSP channel Calibration is enabled.                                                                           
              |                         | 1 - DIG DSP channel Calibration is disabled.                                                                          
              |                         | NOTE: Enable only after DIG_ADC CAL memory initialized.                                                               
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           13 | DIG_VCM_CAL_DIS_WE      |                                                                                                                       
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           12 | DIG_VCM_CAL_DIS         | 0 - DIG_VCM_DAC Calibration is enabled when DIG_VCM_DAC_REF   registers are written.                                  
              |                         | 1 - DIG_VCM_DAC Calibration is disabled.                                                                              
              |                         | NOTE: Enable only after DIG_VCM_CAL memory initialized.                                                               
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           11 | SRC_VOS_CAL_DIS_WE      |                                                                                                                       
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           10 | SRC_VOS_CAL_DIS         | 0 - SRC_VOS_DAC Calibration is enabled when SRC_VOS_DAC_REF registers are                                             
              |                         | written.                                                                                                              
              |                         | 1 - SRC_VOS_DAC Calibration is disabled.                                                                              
              |                         | - NOTE: Enable only after SRC_VOS_CAL memory initialized.                                                             
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           09 | SRC_VCM_CAL_DIS_WE      |                                                                                                                       
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           08 | SRC_VCM_CAL_DIS         | 0 - SRC_VCM_DAC Calibration is enabled when SRC_VCM_DAC_REF registers are                                             
              |                         | written.                                                                                                              
              |                         | 1 - SRC_VCM_DAC Calibration is disabled.                                                                              
              |                         | - NOTE: Enable only after SRC_VCM_CAL memory initialized.                                                             
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           06 | DIG_ADC_COR_UNF_OVF     | Indicates that an Overflow/Underflow condition was detected while applying Calibration                                
              |                         | correction to the DIG ADC regardless of CAL enabled or not. This is a sticky bit that will be set whenever an UNF/OVF 
              |                         | condition is detected when digitizer is in RUN state and can be cleared by SW by writing a '1' to this bit or will be 
              |                         | cleared by FW when ARM transitions from 0 to 1. Note for multiple captures when loop_cnt is greater than 1, the       
              |                         | digitizer goes back to ARM state when completion of a loop in preparation for the next loop capture (based on NEXT    
              |                         | trigger), this auto_ARM will not clear this sticky bit. Within one loop with multiple UTP averaging, the digitizer    
              |                         | remains in RUN state, which also won't clear this sticky bit. Note that Also note that there might be some minimal    
              |                         | offset (based on sample rate) between this flag and sample written to memory. The Global Control.STAT.CAL_UNF_OVF bit 
              |                         | will be driven with the logical OR of this bit and the DIG_VCM_DAC_COR_UNF_OVF, SRC_VCM_DAC_COR_UNF_OVF and           
              |                         | SRC_VOS_DAC_COR_UNF_OVF bits.                                                                                         
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           05 | DIG_VCM_DAC_COR_UNF_OVF | Indicates that an Overflow/Underflow condition was detected while applying Calibration                                
              |                         | correction to the DIG VCM DAC.  This is a sticky bit that will be set whenever an UNF/OVF condition is detected and   
              |                         | can be cleared by SW by writing a '1' to this bit.  The Global Control.STAT.CAL_UNF_OVF bit will be driven with the   
              |                         | logical OR of this bit and the SRC_VCM_DAC_COR_UNF_OVF and SRC_VOS_DAC_COR_UNF_OVF bits.                              
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           04 | SRC_VOS_DAC_COR_UNF_OVF | Indicates that an Overflow/Underflow condition was detected while applying Calibration                                
              |                         | correction to the SRC  VOS DAC.  This is a sticky bit that will be set whenever an UNF/OVF condition is detected and  
              |                         | can be cleared by SW by writing a '1' to this bit. The Global Control.STAT.CAL_UNF_OVF bit will be driven with the    
              |                         | logical OR of this bit, the SRC_VCM_DAC_COR_UNF_OVF, and the DIG_VCM_DAC_COR_UNF_OVF bit.                             
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           03 | SRC_VCM_DAC_COR_UNF_OVF | Indicates that an Overflow/Underflow condition was detected while applying Calibration                                
              |                         | correction to the SRC VCM DAC.  This is a sticky bit that will be set whenever an UNF/OVF condition is detected and   
              |                         | can be cleared by SW by writing a '1' to this bit. The Global Control.STAT.CAL_UNF_OVF bit will be driven with the    
              |                         | logical OR of this bit, the SRC_VOS_DAC_COR_UNF_OVF, and DIG_VCM_DAC_COR_UNF_OVF bit.                                 
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           01 | DBUSY                   | Asserted high when DIG_VCM_DAC_REF1 register is updated (or DIG_VCM_DAC_REF2 value is selected), and                  
              |                         | deasserted after the SPI transfer completes and the DIG_DAC_STIME interval has elapsed. Note: Debug accesses to       
              |                         | DBG_DIG_DAC_WR will also result in this bit being set while the SPI transfer is active. This bit is global and will   
              |                         | be reflected in all DIG instances of the register.                                                                    
              |                         | This bit is mirrored in Global STAT. DIG_CAL_DAC_BUSY                                                                 
        ------+-------------------------+-----------------------------------------------------------------------------------------------------------------------
           00 | SBUSY                   | Asserted high when SRC_VCM_DAC_REF or SRC_VOS_DAC_REF registers are updated and deasserted after the SPI              
              |                         | transfer completes and the SRC_DAC_STIME interval has elapsed.  Note: Debug accesses to DBG_SRC_DAC_WR will also      
              |                         | result in this bit being set while the SPI transfer is active.                                                        
              |                         | This bit is mirrored in Global STAT. SRC_CAL_DAC_BUSY                                                                 
        ------+-------------------------+----------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CAL_REL']='''

    0x0818:    CAL_REL - Calibration Relay Control

        This resource-based, per channel register provides direct control to Cal_Hi and Cal_Lo switches shared by AWG and DIG per channel. Resource 0-3
        and 8-11 are for channel 1, resource 4-7 and 12-15 are for channel 2. Note the per-board CALBUS High and low swap relays, e.g. BHF_KHF etc. are
        described in the CPIn document. Also note in this register, AWG and DIG resource are controlling the same switch and the last write regardless
        of AWG or DIG resource always wins. Reading back always reflects the true state of the switch regardless of the AWG or DIG resource and not
        necessary the last value wrote for that resource. Note the CAL switches are always closed unless DUT_CONNECT in loopback mode. Also, MBB (make
        before break) is guaranteed between LOOP and CAL switches.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE

        ------+-----------+-------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                     
        ------+-----------+-------------------------------------------------------------------------------------------------
           31 | BUSY      | Asserted high if CAL switch change operation is in-progress and has not yet completed.          
              |           | Deasserted low when no operation is in-progress.                                                
        ------+-----------+-------------------------------------------------------------------------------------------------
           30 | UPD_INV   | Write '1' to this bit to restore all CAL relays to the default reset value defined by           
              |           | CAL_REL register.  Read this bit to determine if any write to CAL REL register occurred and CAL 
              |           | relays may not be in the proper state based on DUT_CON state for that channel                   
        ------+-----------+-------------------------------------------------------------------------------------------------
           03 | CAL_LO_WE |                                                                                                 
        ------+-----------+-------------------------------------------------------------------------------------------------
           02 | CAL_LO    | Direct digital control of the Cal_Hi switch                                                     
              |           | 0: open                                                                                         
              |           | 1: close                                                                                        
        ------+-----------+-------------------------------------------------------------------------------------------------
           01 | CAL_HI_WE |                                                                                                 
        ------+-----------+-------------------------------------------------------------------------------------------------
           00 | CAL_HI    | Direct digital control of the Cal_Lo switch                                                     
              |           | 0: open                                                                                         
              |           | 1: close                                                                                        
        ------+-----------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CPU']='''

    0x050C:    CPU - Request Arm, Start, Stop, DDC(Sine/Cos Gen

        Resource selects CH

        ------+--------------+--------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                      
        ------+--------------+--------------------------------------------------------------------------------------------------
           05 | START_TRG_WE |                                                                                                  
        ------+--------------+--------------------------------------------------------------------------------------------------
           04 | START_TRG    | Choice (MUX) of Envelope start trigger  -or-                                                     
              |              | CPU and Sync/Event Bus Start trigger                                                             
              |              | 1-Envelope Start Trigger Enabled,                                                                
              |              | CPU/Sync/Event Trig Disabled                                                                     
              |              | 0-Envelope Start Trigger Disabled,                                                               
              |              | CPU/Sync/Event Trigger Enabled                                                                   
              |              | Part of MBDIG PAx-AC-Plus                                                                        
              |              | Must set START_TRG to1 prior to Requesting and ARM                                               
        ------+--------------+--------------------------------------------------------------------------------------------------
           02 | TRG_WE       |                                                                                                  
        ------+--------------+--------------------------------------------------------------------------------------------------
        01:00 | TRG          | Request a trigger defined by the following                                                       
              |              | 0- Request an ARM Trigger                                                                        
              |              | 1- Request a Start Trigger                                                                       
              |              | 2- Request a Stop Trigger                                                                        
              |              | 3- Request a Next Trigger (Used only when EVENT.MB_MODE==1; Otherwise will be ignored)           
              |              | A write may not be immediately reflected on reads to the register DSP_CSR field CUR or the       
              |              | register STAT fields DSPx_CUR                                                                    
              |              | Note: When EVENT.MB_MODE==1, ARM must be set by writing TRG=0 in this register,  but START/NEXT  
              |              | triggers  are connected to segbus events 4/5 for dig channel 0 (rsrc 8-11) and segbus events 6/7 
              |              | for dig channel 1 (rsrc 12-15)                                                                   
        ------+--------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DIG_CONNECT']='''

    0x0814:    DBG_DIG_CONNECT - Direct access to DIG switch register

        This register provides direct control for MB_DIG_TERM_P and MB_DIG_TERM_P switches. Writing a bit in this register immediately results in
        initiation of a change in state of the target relay/switch device on the MB instrument. The TERM field in DIG_REL register value may become
        invalid due to writes to DBG_DUT_TERM register.  The UPD_INV bit in DIG _REL register indicates if its value may be invalid and allows it to
        restore the TERM state in DIG_REL to actual hardware upon writing the UPD_INV bit.
        For each relay/switch connect bit, 0=open, 1=closed.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE
        For all the fields in this register, resource 0-3 is for AWG1, 4-7 for AWG2, 8-11 for DIG1 and 12-15 for DIG2.

        ------+-----------------+----------------------------------------------------------------------------------
          Bit | Name            | Description                                                                      
        ------+-----------------+----------------------------------------------------------------------------------
           05 | DIG_TERM_BAL_WE |                                                                                  
        ------+-----------------+----------------------------------------------------------------------------------
           04 | DIG_TERM_BAL    | Direct digital control of the DIG TERM_BAL switch, only valid for DIG resources  
              |                 | 8-15                                                                             
        ------+-----------------+----------------------------------------------------------------------------------
           03 | DIG_TERM_N_WE   |                                                                                  
        ------+-----------------+----------------------------------------------------------------------------------
           02 | DIG_TERM_N      | Direct digital control of the MB_DIG_TERM_N switch, only valid for DIG resources 
              |                 | 8-15                                                                             
        ------+-----------------+----------------------------------------------------------------------------------
           01 | DIG_TERM_P_WE   |                                                                                  
        ------+-----------------+----------------------------------------------------------------------------------
           00 | DIG_TERM_P      | Direct digital control of the MB_DIG_TERM_P switch, only valid for DIG resources 
              |                 | 8-15                                                                             
        ------+-----------------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DIG_DAC_RD']='''

    0x072C:    DBG_DIG_DAC_RD - Debug Read dta access for Dual DIG

        This register is for Debug only and is not intended for SW use.
        This is the register to read back SRC calibration DAC(s).

        ------+-------+---------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------
        23:00 | VAL   | This contains the readback data for the AD5763 register addressed using ADR/REG bits in DBG_SRC_DAC_WR. 
        ------+-------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DIG_DAC_WR']='''

    0x0728:    DBG_DIG_DAC_WR - Debug access to Dual DIG (VCM) DAC

        This register is for Debug only and is not intended for SW use.
        This register allows Debug access to the SRC_VCM_DAC and SRC_VOS_DAC. Both DAC share the same AD5763 (Dual DAC) package. Refer to the AD5763
        datasheet for details on the Input Shift Register.  Also refer to the DAC Control section in the main text of this document.  A write to this
        register will cause bits [23:0] to be written to the input shift register in the DAC device.  The CAL_CSR.DBUSY bit is asserted when this
        register is written and deasserted when the associated SPI transaction with the DAC device is complete.  A read of this register will return the
        contents of the internal AD5763 register corresponding to the address, NOT the contents of the Input Shift Register in the DAC device.
        Following a write to this register with the RWN bit set to 1, when the BUSY bit goes low, the DAC_READ register will contain the contents of the
        DAC device Input Shift Register.

        ------+-------+---------------------------------------------------------------------------------
          Bit | Name  | Description                                                                     
        ------+-------+---------------------------------------------------------------------------------
        23:00 | DATA  | For write operations, this 24-bit data field will be written to the target DAC: 
              |       | Bit [23] RWn                                                                    
              |       | Bit [22] 0                                                                      
              |       | Bit [21:19] REG                                                                 
              |       | Bit [18:16] ADR                                                                 
              |       | Bit [15:0] Data bits                                                            
        ------+-------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DUT_CONNECT_1']='''

    0x0810:    DBG_DUT_CONNECT_1 - Direct access to DUT switch register 1

        This resource-based, per channel register along with DBG_DUT_CONNECT_2 provides direct control for all switches related with DUT connection.
        Writing a bit in this register immediately results in initiation of a change in state of the target relay/switch device on the MB instrument.
        Reading this register will give you the current state of the corresponding switches.
        The DBG_DUT_CONNECT_1  and amp; DBG_DUT_CONNECT_2 register will always accurately reflect the actual switch status regardless of if the switch status
        changes due to a CPU write operation or an internal firmware operation.  However, the DUT_CONNECT register value may become invalid due to
        writes to DBG_DUT_CONNECT_1.  The UPD_INV bit in DUT_CONNECT register indicates if its value may be invalid and allows it to restore to default
        state as defined by DUT_CONNECT register reset state upon writing the UPD_INV bit.
        For each relay/switch connect bit, 0=open, 1=closed. Note that for all the switch control outputs that drive the PhotoMOS relay, the polarity
        needs to be inverted due to the nature of MOSFET relay we use. For example, the reset value of DUT_ALT_P is 1 closed, but the reset value of MB
        FPGA output pin c33_awg_sw_altp_n  and amp; c33_dig_sw_altp_n is 0 (active low closed). Same for DUT_ALT_N.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE
        For all the fields in this register, resource 0-3 is for AWG1, 4-7 for AWG2, 8-11 for DIG1 and 12-15 for DIG2.

        ------+----------------+------------------------------------------------
          Bit | Name           | Description                                    
        ------+----------------+------------------------------------------------
           29 | DUT_VCM_ALT_WE |                                                
        ------+----------------+------------------------------------------------
           28 | DUT_VCM_ALT    | Direct digital control of the VCM_ALT switch   
        ------+----------------+------------------------------------------------
           27 | MB_VCM_WE      |                                                
        ------+----------------+------------------------------------------------
           26 | MB_VCM         | Direct digital control of the MB_VCM switches  
        ------+----------------+------------------------------------------------
           25 | VCM_DAC_WE     |                                                
        ------+----------------+------------------------------------------------
           24 | VCM_DAC        | Direct digital control of the VCM_DAC switch   
        ------+----------------+------------------------------------------------
           23 | DUT_VCM_2_WE   |                                                
        ------+----------------+------------------------------------------------
           22 | DUT_VCM_2      | Direct digital control of the VCM_DUT_2 switch 
        ------+----------------+------------------------------------------------
           21 | DUT_VCM_1_WE   |                                                
        ------+----------------+------------------------------------------------
           20 | DUT_VCM_1      | Direct digital control of the VCM_DUT_1 switch 
        ------+----------------+------------------------------------------------
           19 | DUT_ALT_N_WE   |                                                
        ------+----------------+------------------------------------------------
           18 | DUT_ALT_N      | Direct digital control of the ALT_N switch     
        ------+----------------+------------------------------------------------
           17 | LOOP_N_WE      |                                                
        ------+----------------+------------------------------------------------
           16 | LOOP_N         | Direct digital control of the LOOP_N switch    
        ------+----------------+------------------------------------------------
           15 | MB_N_WE        |                                                
        ------+----------------+------------------------------------------------
           14 | MB_N           | Direct digital control of the DSPN switch      
        ------+----------------+------------------------------------------------
           13 | DUT_BN_WE      |                                                
        ------+----------------+------------------------------------------------
           12 | DUT_BN         | Direct digital control of the DUT_BN switch    
        ------+----------------+------------------------------------------------
           11 | DUT_AN_WE      |                                                
        ------+----------------+------------------------------------------------
           10 | DUT_AN         | Direct digital control of the DUT_AN switch    
        ------+----------------+------------------------------------------------
           09 | DUT_ALT_P_WE   |                                                
        ------+----------------+------------------------------------------------
           08 | DUT_ALT_P      | Direct digital control of the ALT_P switch     
        ------+----------------+------------------------------------------------
           07 | LOOP_P_WE      |                                                
        ------+----------------+------------------------------------------------
           06 | LOOP_P         | Direct digital control of the LOOP_P switch    
        ------+----------------+------------------------------------------------
           05 | MB_P_WE        |                                                
        ------+----------------+------------------------------------------------
           04 | MB_P           | Direct digital control of the DSPP switch      
        ------+----------------+------------------------------------------------
           03 | DUT_BP_WE      |                                                
        ------+----------------+------------------------------------------------
           02 | DUT_BP         | Direct digital control of the DUT_BP switch    
        ------+----------------+------------------------------------------------
           01 | DUT_AP_WE      |                                                
        ------+----------------+------------------------------------------------
           00 | DUT_AP         | Direct digital control of the DUT_AP switch    
        ------+----------------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_DUT_CONNECT_2']='''

    0x0828:    DBG_DUT_CONNECT_2 - Direct access to DUT switch register 2

        This resource-based, per channel register provides direct control for all switches related with DUT connection.  This register works the same as
        DBG_DUT_CONNECT_1.
        For each relay/switch connect bit, 0=open, 1=closed. Note that for all the switch control outputs that drive the PhotoMOS relay, the polarity
        needs to be inverted due to the nature of MOSFET relay we use. For example, the reset value of SAFE_P is 1 closed, but the reset value of MB
        FPGA output pin c33_awg_sw_safep_n  and amp; c33_dig_sw_safep_n is 0 (active low closed). Same for SAFE_N.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE
        For all the fields in this register, resource 0-3 is for AWG1, 4-7 for AWG2, 8-11 for DIG1 and 12-15 for DIG2.

        ------+-----------+---------------------------------------------
          Bit | Name      | Description                                 
        ------+-----------+---------------------------------------------
           03 | SAFE_N_WE |                                             
        ------+-----------+---------------------------------------------
           02 | SAFE_N    | Direct digital control of the SAFE_N switch 
        ------+-----------+---------------------------------------------
           01 | SAFE_P_WE |                                             
        ------+-----------+---------------------------------------------
           00 | SAFE_P    | Direct digital control of the SAFE_P switch 
        ------+-----------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DAC_RD']='''

    0x0718:    DBG_SRC_DAC_RD - Debug Read data access for Dual SRC

        This register is for Debug only and is not intended for SW use.
        This is the register to read back SRC calibration DAC(s).

        ------+-------+---------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------
        23:00 | VAL   | This contains the readback data for the AD5763 register addressed using ADR/REG bits in DBG_SRC_DAC_WR. 
        ------+-------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DAC_WR']='''

    0x0714:    DBG_SRC_DAC_WR - Debug access to Dual SRC (VCM/VOS) DAC

        This register is for Debug only and is not intended for SW use.
        This register allows Debug access to the SRC_VCM_DAC and SRC_VOS_DAC. Both DAC share the same AD5763 (Dual DAC) package. Refer to the AD5763
        datasheet for details on the Input Shift Register.  Also refer to the DAC Control section in the main text of this document.  A write to this
        register will cause bits [23:0] to be written to the input shift register in the DAC device.  The CAL_CSR.SBUSY bit is asserted when this
        register is written and deasserted when the associated SPI transaction with the DAC device is complete.

        ------+-------+---------------------------------------------------------------------------------
          Bit | Name  | Description                                                                     
        ------+-------+---------------------------------------------------------------------------------
        23:00 | DATA  | For write operations, this 24-bit data field will be written to the target DAC: 
              |       | Bit [23] RWn                                                                    
              |       | Bit [22] 0                                                                      
              |       | Bit [21:19] REG                                                                 
              |       | Bit [18:16] ADR                                                                 
              |       | Bit [15:0] Data bits                                                            
        ------+-------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_CFR1']='''

    0x0604:    DBG_SRC_DDS_CFR1 - SRC DDS Control Function Register 1

        This is a debug register to allow HW to configure the CFRx registers in the AD9910 DDS.   FW will use this configuration to
        update the value(s) in the AD9910 CFRx registers at the beginning of a tone sequence operation (i.e. when SRC_CSR.TONE_EN
        is asserted).   If either of the DBG_SRC_DDS_CFRx are written with a non-default value, the
        SRC_CSR.CFRX_DIRTY bit will be asserted until the default value is restored.
        DBG_SRC_DDS_CFR1 default value = 0x00012000
        NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE

        ------+---------------------+------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           31 | RAM_EN              | RAM Enable                                                                                                 
              |                     | 0 : Disables RAM functionality (default)                                                                   
              |                     | 1 : Enables RAM functionality                                                                              
        ------+---------------------+------------------------------------------------------------------------------------------------------------
        30:29 | RAM_PLBK_DEST       | RAM playback destination (default=b00)                                                                     
              |                     | Refer to AD9910 specification (Table 12) for details.                                                      
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           23 | MANUAL_OSK_CTRL     | Manual OSK external control (ineffective unless CFR1 =b10                                                  
              |                     | Control bits - 9:8                                                                                         
              |                     | 0 : OSK pin inoperative (default)                                                                          
              |                     | 1 : OSK pin enabled for manual OSK control                                                                 
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           22 | INV_SINC_FILTER_EN  | Inverse sinc filter enable                                                                                 
              |                     | 0 : Inverse sinc filter bypassed (default)                                                                 
              |                     | 1 : Inverse sinc filter enabled                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
        20:17 | INT_PROFILE_CTRL    | Internal profile control (Ineffective unless CFR1=1)                                                       
              |                     | Control bits - 31                                                                                          
              |                     | Refer to AD9910 specification (Table 14) for details.                                                      
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           16 | SEL_DDS_SINE        | Select DDS sine output                                                                                     
              |                     | 0 : Cosine output of the DDS is selected (default)                                                         
              |                     | 1 : Sine output of the DDS is selected                                                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           15 | LOAD_LRR            | Load LRR at IO_UPDATE                                                                                      
              |                     | 0 :  Normal operation of the digital ramp timer (default)                                                  
              |                     | 1 : Digital ramp timer loaded on IO_UPDATE or profile[2:0] change                                          
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           14 | AUTOCLR_DIG_RMP_ACC | Auto clear DRG accumulator                                                                                 
              |                     | 0 : Normal operaton of the DRG accumulator (default)                                                       
              |                     | 1 : Ramp accumulator is reset for one cycle of the DDS clock after which it resumes normal operation.  As  
              |                     | long as bit is set, the ramp accumulator is momentarily reset (synchronous) with assertion of IO_UPDATE or 
              |                     | profile[2:0] change.                                                                                       
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           13 | AUTOCLR_PHASE_ACC   | Auto clear phase accumulator                                                                               
              |                     | 0 : Normal operation of the DDS phase accumulator (default)                                                
              |                     | 1 : Synchronously resets the DDS phase accumulator any time IO_UPDATE is asserted or a profile changes.    
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           12 | CLR_DIG_RMP_ACC     | Clear digital ramp accumulator                                                                             
              |                     | 0 : Normal operation of the DRG accumulator (default)                                                      
              |                     | 1 : Asynchronous static reset of the DRG accumulator. Synchronized with IO_UPDATE or profile change. The   
              |                     | DRG remains reset as long as bit is set.                                                                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           11 | CLR_PHASE_ACC       | Clear phase accumulator                                                                                    
              |                     | 0 : Normal operation of the DSS phase accumulator (default)                                                
              |                     | 1 : Asynchronous static reset of the phase accumulator                                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           10 | LOAD_ARR            | Load ARR at IO_UPDATE (Ineffictive unless CFR1=b11)                                                        
              |                     | Control bits - 9:8                                                                                         
              |                     | 0 : Normal operation of OSK amplitude rate timer (default)                                                 
              |                     | 1 : OSK amplitude rate timer reloaded on IO_UPDATE or Profile[2:0] change                                  
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           09 | OSK_ENABLE          | Output Shift Keying enable                                                                                 
              |                     | 0 : OSK disabled (default)                                                                                 
              |                     | 1 : OSK enabled                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           08 | AUTO_OSK            | Select Auto OSK (Ineffective unless CFR1=1                                                                 
              |                     | Control bits - 9                                                                                           
              |                     | 0 : manual OSK enabled (default)                                                                           
              |                     | 1 : OSK enabled                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           07 | DIG_PWR_DWN         | Digital power-down                                                                                         
              |                     | 0 : Clock signals to the digital core are active                                                           
              |                     | 1 : Clock signals to the digital core are disabled                                                         
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           06 | DAC_PWR_DWN         | DAC power down                                                                                             
              |                     | 0 : DAC clock signals and bias circuits are active  (default)                                              
              |                     | 1 : DAC clock signals and bias circuits are disabled                                                       
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           05 | REFCLK_PWR_DWN      | REFCLK input power-down                                                                                    
              |                     | 0 : REFCLK input circuits and PLL are active  (default)                                                    
              |                     | 1 : REFCLK input circuits and PLL are disabled                                                             
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           04 | AUX_DAC_PWR_DWN     | Aux. DAC power-down                                                                                        
              |                     | 0 : auxiliary DAC clock signals and bias circuits are active (default)                                     
              |                     | 1 : auxiliary DAC clock signals and bias circuits are disabled                                             
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           03 | EXT_PWR_DWN         | External power-down control                                                                                
              |                     | (If  EXT_PWR_DWN connected)                                                                                
              |                     | 0 : assertion of the EXT_PWR_DWN pin affects full power-down (default)                                     
              |                     | 1 : assertion of the EXT_PWR_DWN pin affects fast recovery power- down                                     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           01 | SDIO_IN_ONLY        | SDIO input only                                                                                            
              |                     | 0 - configures the SDIO pin for bidirectional operation: 2-Wire SIO  (default)                             
              |                     | 1 - configures the SDIO pin as an input only: 3-Wire SIO                                                   
              |                     | NOTE: FW does not support SDIO as input only                                                               
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           00 | LSB_FIRST           | 0 - configures the serial I/O for MSB-first format (default)                                               
              |                     | 1 - configures the serial I/O for LSB-first format                                                         
              |                     | NOTE: FW does not support LSB first operation                                                              
        ------+---------------------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_CFR2']='''

    0x0608:    DBG_SRC_DDS_CFR2 - SRC DDS Control Function Register 2

        This is a debug register to allow HW to configure the CFRx registers in the AD9910 DDS.   FW will use this configuration to
        update the value(s) in the AD9910 CFRx registers at the beginning of a tone sequence operation (i.e. when SRC_CSR.TONE_EN
        is asserted).   If either of the DBG_SRC_DDS_CFRx are written with a non-default value, the
        SRC_CSR.CFRX_DIRTY bit will be asserted until the default value is restored.
        DBG_SRC_DDS_CFR2 default value = 0x01400820
        NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE

        ------+-----------------------+------------------------------------------------------------------------------------------
          Bit | Name                  | Description                                                                              
        ------+-----------------------+------------------------------------------------------------------------------------------
           24 | AMPLITUDE_SCALE_EN    | Enable Amplitude Scale from Single Tone profiles (Must be enabled for DDS                
              |                       | CAL. Enabled is not the AD9910 default state)                                            
              |                       | 0 : the amplitude scaler is bypassed and shut down for power conservation                
              |                       | 1: The amplitude is scaled by the ASF from the active profile.                           
        ------+-----------------------+------------------------------------------------------------------------------------------
           23 | INT_IO_UPDATE_ACTIVE  | 0 : serial I/O programming synchronized to the external assertion of                     
              |                       | IO_UPDATE (default)                                                                      
              |                       | 1 : serial I/O programming is synchronized with an internally generated IO_UDATE signal. 
        ------+-----------------------+------------------------------------------------------------------------------------------
           22 | SYNC_CLK_EN           | SYNC_CLK enable                                                                          
              |                       | 0 : SYNC_CLK disabled (static logic 0 output)                                            
              |                       | 1 :  SYNC_CLK enabled (generates clock signal at 1/4 Fsysclk)                            
        ------+-----------------------+------------------------------------------------------------------------------------------
        21:20 | DIGITAL_RAMP_DEST     | Digital ramp destination (See AD9910 Spec. Table 11 for details)                         
              |                       | 00 : Frequency                                                                           
              |                       | 01: Phase                                                                                
              |                       | 1x: Amplitude                                                                            
        ------+-----------------------+------------------------------------------------------------------------------------------
           19 | DIGITAL_RAMP_EN       | Digital ramp enable                                                                      
              |                       | 0 : disables digital ramp generator functionality (default)                              
              |                       | 1 : enables digital ramp generator functionality                                         
        ------+-----------------------+------------------------------------------------------------------------------------------
           18 | DIG_RAMP_NODWELL_HIGH | Digital Ramp No-dwell high (See No-dwell section for additional details)                 
              |                       | 0 : disable no-dwell high functionality                                                  
              |                       | 1 : enables no-dwell high functionality                                                  
        ------+-----------------------+------------------------------------------------------------------------------------------
           17 | DIG_RAMP_NODWELL_LOW  | Digital Ramp No-dwell low (See No-dwell section for additional details)                  
              |                       | 0 : disable no-dwell low functionality                                                   
              |                       | 1 : enables no-dwell low functionality                                                   
        ------+-----------------------+------------------------------------------------------------------------------------------
           16 | READ_EFF_FTW          | Read effective FTW                                                                       
              |                       | 0 : A serial I/O read of the FTW register reports contents of FTW register               
              |                       | 1 : A serial I/O read of the FTW register reports the actual 32b word appearing          
              |                       | at the input to the DDS phase accumulator                                                
        ------+-----------------------+------------------------------------------------------------------------------------------
        15:14 | IO_UPDATE_RATE        | IO_UPDATE rate control                                                                   
              |                       | 0 : divide-by-1 (default)                                                                
              |                       | 1 : divide-by-2                                                                          
              |                       | 2:  divide-by-4                                                                          
              |                       | 3:  divide-by-8                                                                          
        ------+-----------------------+------------------------------------------------------------------------------------------
           11 | PDCLK_EN              | PDCLK Enable                                                                             
              |                       | 0 : the PDCLK pin is disabled and forced to static Logic 0 state                         
              |                       | 1 : the internal PDCLK signal appears at the PDCLK pin                                   
        ------+-----------------------+------------------------------------------------------------------------------------------
           10 | PDCLK_INV             | PDCLK Invert                                                                             
              |                       | 0 : Normal polarity (default)                                                            
              |                       | 1 : inverted PDCLK polarity                                                              
        ------+-----------------------+------------------------------------------------------------------------------------------
           09 | TX_ENABLE_INV         | Tx Enable invert                                                                         
              |                       | 0 : no inversion (default)                                                               
              |                       | 1 : inversion                                                                            
        ------+-----------------------+------------------------------------------------------------------------------------------
           07 | MTCH_LATENCY_EN       | Matched latency enabled (default=0)                                                      
              |                       | Reference AD9910 Spec. for details                                                       
        ------+-----------------------+------------------------------------------------------------------------------------------
           06 | DATA_ASMBLR_HLD_VAL   | Data assembler hold last value.  (ineffective unless CFR2=1) Default=0                   
              |                       | Control bits - 4                                                                         
              |                       | Reference AD9910 Spec. for details                                                       
        ------+-----------------------+------------------------------------------------------------------------------------------
           05 | SYNC_TIMING_VAL_DIS   | Sync  timing validation disable                                                          
              |                       | 0 : Enables the SYNC_SMP_ERR pin to indicate (active high) detection of a                
              |                       | synchronization pulse sampling error                                                     
              |                       | 1 : the SYNC_SMP_ERR pin is forced to logic 0 (default)                                  
        ------+-----------------------+------------------------------------------------------------------------------------------
           04 | PARALLEL_PORT_EN      | Parallel data port enabled                                                               
              |                       | 0 : disables parallel data port modulation functionality (default)                       
              |                       | 1 : enables parallel data port modulation functionality                                  
              |                       | See parallel data port modulation mode section in AD9910 Spec. for details               
        ------+-----------------------+------------------------------------------------------------------------------------------
        03:00 | FM_GAIN               | (Default b0000)                                                                          
              |                       | See parallel data port modulation mode section in AD9910 Spec. for details               
        ------+-----------------------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_CFR3']='''

    0x060C:    DBG_SRC_DDS_CFR3 - SRC DDS Control Function Register 3

        This is a debug register to allow HW to configure the CFRx registers in the AD9910 DDS.   FW will use this configuration to
        update the value(s) in the AD9910 CFRx registers at the beginning of a tone sequence operation (i.e. when SRC_CSR.TONE_EN
        is asserted).   If either of the DBG_SRC_DDS_CFRx are written with a non-default value, the
        SRC_CSR.CFRX_DIRTY bit will be asserted until the default value is restored.
        DBG_SRC_DDS_CFR3 default value = 0x1738C000
        NOTE: THIS REGISTER IS FOR DEBUG ONLY - NOT FOR SOFTWARE USE

        ------+-------------------+-------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                     
        ------+-------------------+-------------------------------------------------------------------------------------------------
        29:28 | DRV0              | REFCLK_OUT buffer control                                                                       
              |                   | 00 :  Disable (Tristate)                                                                        
              |                   | 01 :  Low output current                                                                        
              |                   | 10 :  Medium output current                                                                     
              |                   | 11 :  High output current                                                                       
        ------+-------------------+-------------------------------------------------------------------------------------------------
        26:24 | VCO_SEL           | 000 :  VCO0                                                                                     
              |                   | 001 :  VCO1                                                                                     
              |                   | 010 :  VCO2                                                                                     
              |                   | 011 :  VCO3                                                                                     
              |                   | 100 :  VCO4                                                                                     
              |                   | 101 :  VCO5                                                                                     
              |                   | 110 :  LL bypassed                                                                              
              |                   | 111 :  PLL bypassed                                                                             
              |                   | See AD9910 Table 8 for VCO range definitions                                                    
        ------+-------------------+-------------------------------------------------------------------------------------------------
        21:19 | ICP               | Selects Charge pump current in REFCLK PLL                                                       
              |                   | ICP Bits: ICP (?A)                                                                              
              |                   | 000 :  212                                                                                      
              |                   | 001 :  237                                                                                      
              |                   | 010 :  262                                                                                      
              |                   | 011 :  287                                                                                      
              |                   | 100 :  312                                                                                      
              |                   | 101 :  337                                                                                      
              |                   | 110 :  363                                                                                      
              |                   | 111 :  387                                                                                      
        ------+-------------------+-------------------------------------------------------------------------------------------------
           15 | REFCLK_DIV_BYPASS | 0 : input divider is selected                                                                   
              |                   | 1 : input divider is bypassed                                                                   
        ------+-------------------+-------------------------------------------------------------------------------------------------
           14 | REFCLK_DIV_RSTB   | 0 : input divider is reset                                                                      
              |                   | 1 : input divider operates normally                                                             
        ------+-------------------+-------------------------------------------------------------------------------------------------
           10 | PFD_RST           | PFD Reset                                                                                       
              |                   | The PLL_LOCK pin can be cleared by setting the PFD reset bit. The PFD reset bit must be cleared 
              |                   | for normal operation                                                                            
              |                   | 0 : Normal operation                                                                            
              |                   | 1 : Phase Detector disabled                                                                     
        ------+-------------------+-------------------------------------------------------------------------------------------------
           08 | PLL_EN            | PLL Enable                                                                                      
              |                   | 0 : REFCLK PLL bypassed                                                                         
              |                   | 1 : REFCLK PLL enabled                                                                          
        ------+-------------------+-------------------------------------------------------------------------------------------------
        07:01 | N                 | PLL Divide modulus                                                                              
              |                   | This 7-bit number is the divide modulus of the REFCLK PLL feedback divider; default is 0000000b 
        ------+-------------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_RDATA_H']='''

    0x0644:    DBG_SRC_DDS_RDATA_H - Debug Read Data [63:32] for AD9910

        This register contains the high 32b of data for Debug Reads from AD9910 . (Proper transfer size must be specified in
        DBG_SRC_DDS_SIO_CTRL.NUM_BYTES register).

        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        31:00 | DATA  | Profile values for Multi-tone sequence. Organized as shown above. 
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_RDATA_L']='''

    0x0648:    DBG_SRC_DDS_RDATA_L - Debug Read Data [31:0] for AD19910

        This register contains the low 32b of data for Debug Read from AD9910. (Proper transfer size must be specified in DBG_SRC_DDS_SIO_CTRL.NUM_BYTES
        register)

        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        31:00 | DATA  | Profile values for Multi-tone sequence. Organized as shown above. 
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_SIO_CTRL']='''

    0x0638:    DBG_SRC_DDS_SIO_CTRL - Debug RW control to all AD9910 registers

        Debug register to provide R/W access to all AD9910 DDS registers. If  SRC_CSR[SRC_BUSY] is asserted, then access will be held off until
        deasserted.

        ------+-------------------+--------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                      
        ------+-------------------+--------------------------------------------------------------------------------------------------
           31 | START_RW_XFER_ERR | Indicates that a R/W request to the AD9910 DDS was initiated while the SRC_CSR_TONE_EN bit was   
              |                   | asserted.                                                                                        
              |                   | This is a sticky bit that may be cleared by SW by writing a '1' to this bit.                     
              |                   | This bit will be OR'd with other SEQ Error bits and reported in Global Control.STAT. SRC_SEQ_ERR 
              |                   | bit                                                                                              
        ------+-------------------+--------------------------------------------------------------------------------------------------
           18 | BUSY              | This bit indicates the status of the DDS SIO transfer.                                           
              |                   | This bit will immediately be asserted when the START_RW_XFER is written.                         
              |                   | If SRC_CSR[SRC_BUSY] ==0 : Then BUSY will deassert when SIO transaction is completed.            
              |                   | If SRC_CSR[SRC_BUSY]==1 : Debug SIO transaction will be held off until SRC_CSR[SRC_BUSY]         
              |                   | deasserts. BUSY will deassert when DBG SIO transaction is completed.                             
        ------+-------------------+--------------------------------------------------------------------------------------------------
           17 | START_RW_XFER     | Writing this bit will create a pulse to start a Serial I/O transfer If this bit                  
              |                   | is written while SRC_CSR_TONE_EN is asserted, then the request will be ignored, and the          
              |                   | START_RW_XFER_ERR bit will be asserted.                                                          
        ------+-------------------+--------------------------------------------------------------------------------------------------
           16 | IO_UPDATE         | Writing '1' to this bit will result in an IO_UPDATE pulse being sent to the AD9910               
              |                   | DDS. This bit will always read back as 0.                                                        
        ------+-------------------+--------------------------------------------------------------------------------------------------
           15 | MSTR_RESET_WE     |                                                                                                  
        ------+-------------------+--------------------------------------------------------------------------------------------------
           14 | MSTR_RESET        | When this bit is written to a '1', the Master Reset to the AD9910 is driven high.                
              |                   | The Master Reset to the AD9910 will continue to be driven high until this bit is cleared to '0'. 
        ------+-------------------+--------------------------------------------------------------------------------------------------
           13 | IO_RESET_WE       |                                                                                                  
        ------+-------------------+--------------------------------------------------------------------------------------------------
           12 | IO_RESET          | Writing '1' to this bit will result in an IO_RESET pulse being sent to the AD9910                
              |                   | DDS. This bit will always read back as 0.                                                        
        ------+-------------------+--------------------------------------------------------------------------------------------------
           10 | NUM_BYTES_WE      |                                                                                                  
        ------+-------------------+--------------------------------------------------------------------------------------------------
        09:08 | NUM_BYTES         | Specifies number of bytes in transfer :                                                          
              |                   | 0  - 4B                                                                                          
              |                   | 1 - 8B                                                                                           
              |                   | 2 - 2B                                                                                           
              |                   | 3 -  Illegal : Treated same as '0'                                                               
              |                   | Note: AD9910 Serial I/O FSM expects the exact number of bytes to be transferred for each         
              |                   | address.  Loss of synchronization will occur if this is not observed.  DDS IO_Reset may be used  
              |                   | to regain synchronization.                                                                       
        ------+-------------------+--------------------------------------------------------------------------------------------------
           07 | RW_N_WE           |                                                                                                  
        ------+-------------------+--------------------------------------------------------------------------------------------------
           06 | RW_N              | Read/Write control                                                                               
              |                   | 1 - Read                                                                                         
              |                   | 0 - Write                                                                                        
        ------+-------------------+--------------------------------------------------------------------------------------------------
           05 | ADDR_WE           |                                                                                                  
        ------+-------------------+--------------------------------------------------------------------------------------------------
        04:00 | ADDR              | Address for AD9910 register to access                                                            
        ------+-------------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_WDATA_H']='''

    0x063C:    DBG_SRC_DDS_WDATA_H - Debug Write Data [63:32] for AD9910

        This register contains the high 32b of data for Debug Write to AD9910. (Proper transfer size must be specified in DBG_SRC_DDS_SIO_CTRL.NUM_BYTES
        register).

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        31:00 | DATA  | Profile values for Multi-tone sequence. This register only needs to be written if        
              |       | DBG_SRC_DDS_SIO_CTRL_NUM_BYTES == 1 (8B). If NUM_BYTES is 4B or 2B this register will be 
              |       | ignored.                                                                                 
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DBG_SRC_DDS_WDATA_L']='''

    0x0640:    DBG_SRC_DDS_WDATA_L - Debug Write Data [31:0] for AD19910

        This register contains the low 32b of data for Debug Write to AD9910. (Proper transfer size must be specified in DBG_SRC_DDS_SIO_CTRL.NUM_BYTES
        register)

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        31:00 | DATA  | Profile values for Multi-tone sequence. This register must be written to for                
              |       | DBG_SRC_DDS_SIO_CTRL_NUM_BYTES values of 2B, 4B or 8B. The required data is as shown below: 
              |       | 2B - DBG_SRC_DDS_WDATA_L[15:0]  (WDATA_L[31:16] ignored)                                    
              |       | 4B - DBG_SRC_DDS_WDATA_L[31:0] (WDATA_H[31:0] ignored)                                      
              |       | 8B - DBG_SRC_DDS_WDATA_H[31:0], WDATA_L[31:0] required                                      
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDC_DEBUG']='''

    0x0590:    DDC_DEBUG - MBDIG DDC Debug

        This register is for HW and FW debug only.

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | DAT   | Powerup default is to sample on every out of DDC reset.                                       
              |       | Writing  DAT 0 Starts a new ASYNC request and resets the readback pointer                     
              |       | Writing DAT 1 starts new ASYNC request, reset pointer, and prevents auto sample on DDC coming 
              |       | out of reset                                                                                  
              |       | Read 16 samples of  (Cosine CH0, Cosine CH1, Sine CH0, Sine CH1)                              
              |       | 64 reads total                                                                                
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_CSR']='''

    0x0414:    DDR_BIST_CSR - Memory BIST Control and Status


        ------+-------------+------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                    
        ------+-------------+------------------------------------------------------------------------------------------------
           09 | EDAT_PTR_WE |                                                                                                
        ------+-------------+------------------------------------------------------------------------------------------------
        08:05 | EDAT_PTR    | Hydrant pointer for EDAT                                                                       
        ------+-------------+------------------------------------------------------------------------------------------------
           04 | ERR         | BIST Error Flag. This is cleared upon the start of any BIST sequence.                          
        ------+-------------+------------------------------------------------------------------------------------------------
           03 | DAT_SEL_WE  |                                                                                                
        ------+-------------+------------------------------------------------------------------------------------------------
        02:01 | DAT_SEL     | 0: Alternating Ones and Zeros - most stressful case for SSO                                    
              |             | 1: LFSR32 - random shift register for a low stress test of address uniqueness                  
              |             | 2: All zeros - used to clear the memory                                                        
              |             | 3: All ones - used to check for single bit failures in the memory                              
        ------+-------------+------------------------------------------------------------------------------------------------
           00 | START       | Writing a one to this register will start an SDRAM BIST. This bit will auto-clear to zero      
              |             | upon completion, and can be used for polling purposes. While this bit is one, all other access 
              |             | to the SDRAM will be blocked by the BIST engine.                                               
        ------+-------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_DPTH']='''

    0x0418:    DDR_BIST_DPTH - Memory BIST Depth


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        29:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against,       
              |       | in number of bytes, starting from address zero. To test the entire memory, the value should 
              |       | be set to 0x3FFFFFF0.  (lower 4 bits are ignored, tied to zero)                             
              |       | All SDRAM access is 4 bytes, therefore bits[1:0] are ignored and read back 0x0.             
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_EADR']='''

    0x041C:    DDR_BIST_EADR - Memory BIST Error Address


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        29:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid 
              |       | only when the error bit in VMC_BIST_CSR is set.                                            
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_BIST_EDAT']='''

    0x0420:    DDR_BIST_EDAT - Memory BIST Error Bits

        and lt;Hydrant register for the 512 bits in the ram interface.

        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        31:00 | BITS  | A value of one for any bit indicates a compare failure with the expected value. A value of   
              |       | zero indicates a good bit. This register is valid only when the error bit in VMC_BIST_CSR is 
              |       | set.                                                                                         
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSCSR']='''

    0x0200:    DDSCSR - DDS CSR

        Notes: This is the control register for the DDS chip on the Card. Reset to DDS Chip on the card is controlled from  RST field.
        This regiser is only accessabile via Seg1 MBDIG FPGA

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
           03 | BSYM  | 1- AD9912 is busy                                
        ------+-------+--------------------------------------------------
           02 | RST   | Write 1 to reset the external DDS, Self clearing 
              |       | Creates an ##ns pulse to drive fpga pin dds_rst  
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSDAT0']='''

    0x0208:    DDSDAT0 - DDS Data0

        This is the LJC source AD9912 DDS Data 0 Register..
        This regiser is only accessible  via Seg1 MBDIG FPGA

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        31:00 | DAT   | DDS Data Bits (31 to 0)                                                                                    
              |       | DDS instructions and required data for the Main  DDS  are listed below ( See AD9912 registers for details) 
              |       | Inst. (Data1    ), (Data0  )                                                                               
              |       | 0x10 0x----,0000, 1902,0099 Serial Config (05:00,6Bytes)                                                   
              |       | 0x11 0x----,----, 0000,0090 Power/Reset (13:10,4B)                                                         
              |       | 0x12 0x----,----, --06,0012 Clock (22:20,3B)                                                               
              |       | 0x13 0x----,----, --00,0000 CMOS divider (106:104,3B)                                                      
              |       | 0x14 0x0000,17D7, 8400,0000 FreqTuning Word (1AD:1A6,8B)                                                   
              |       | Example: 100MHz (Formula = 2^18 * FreqInHz)                                                                
              |       | Using DEFAULTs for the following:                                                                          
              |       | 0x15 0x----,----, ----,0005 Doubler/Driver (201:200,2B)                                                    
              |       | 0x16 0x----,----, ----,01FF DAC calibration (40C:40B,2B)                                                   
              |       | 0x17 0x----,--00, 0000,0000 Spur A (504:500,5B)                                                            
              |       | 0x18 0x----,--00, 0000,0000 Spur B (509:505,5B)                                                            
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DDSDAT1']='''

    0x020C:    DDSDAT1 - DDS Data1

        This is the AD9912 DDS Data 1 Register..
        This regiser is only accessabile via Seg1 MBDIG FPGA

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        31:00 | DAT   | DDS Data bits (63 to 32) 
              |       | See DDSDAT0 Register.    
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSINST']='''

    0x0204:    DDSINST - DDS INST

        Notes: AD9912 DDS Select and Instruction.
        Writing to this register initiates a serial data transfer to the DDS on the card.  If the instruction represents a write transaction, data in
        the DDS data registers must be written first, followed by a write to this register.
        This control module uses the THC IP which supports 2 DDS chips hence the SEL bit in this register is present and should be written to 1.
        This regiser is only accessabile via Seg1 MBDIG FPGA

        ------+---------+---------------------------------------------------------
          Bit | Name    | Description                                             
        ------+---------+---------------------------------------------------------
           08 | INST_WE | WE [7:0]                                                
        ------+---------+---------------------------------------------------------
           07 | RW      | 0 = perform a write transaction to DDS register         
              |         | 1 = perform a read transaction from DDS register        
        ------+---------+---------------------------------------------------------
        06:00 | INST    | The following AD9912 Main DDS instructions are provided 
              |         | (see AD9912 data sheet for details)                     
              |         | Inst.   Description                                     
              |         | 0x10  Serial Port Config (005-000)  (6 bytes trans)     
              |         | 0x11  Power Down and Reset (013-010) (4 bytes trans)    
              |         | 0x12  System Clock Control (022-020)  (3 bytes trans)   
              |         | 0x13  CMOS Ouput Divider (106-104)  (3 bytes trans)     
              |         | 0x14  Frequency Tuning Word (1AD-1A6)  (8 bytes trans)  
              |         | 0x15  Doubler and Drivers (201-200)  (2 bytes trans)    
              |         | 0x16  DAC Calibration (40C-40B)   (2 bytes trans)       
              |         | 0x17  Spur A control (504-500)  (5 bytes trans)         
              |         | 0x18  Spur B control (509-505)  (5 bytes trans)         
        ------+---------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSSW']='''

    0x0210:    DDSSW - DDS switch control

        Contains the DDS Switches for Sample clock generation.
        This regiser is only accessabile via Seg1 MBDIG FPGA

        ------+-------+-----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                               
        ------+-------+-----------------------------------------------------------------------------------------------------------
           10 | SW_WE |                                                                                                           
        ------+-------+-----------------------------------------------------------------------------------------------------------
        09:00 | SW    | Switches for DDS - The switch time (digital + Analog) is negligible thus no busy bits are associated with 
              |       | this field.                                                                                               
              |       | 0x100: no clock                                                                                           
              |       | 0x300 : External Clock                                                                                    
              |       | 0x00A: less than or equal to 230 MHz                                                                      
              |       | 0x029: less than or equal to 300 MHz                                                                      
              |       | 0x019: less than or equal to 400 MHz                                                                      
              |       | 0x0A5: less than or equal to 600 MHz (Not Used for PRISM)                                                 
              |       | 0x055: less than or equal to 800 MHz (Not Used for PRISM)                                                 
        ------+-------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDS_DEL']='''

    0x0214:    DDS_DEL - DDS Delay Value

        Contains the DDS Delay post last write to DDS Serial Interface Delay only enforced on reads or writes to registers in page 2 space.  (0x2xx)
        This regiser is only valid on Seg1 MBDIG FPGA

        ------+--------+-------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------
           15 | DEL_WE |                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------
        14:00 | DEL    | Value of delay post last write to DDS Serial Interface (uS).  Creating a range of 0uS to 32.767mS.   The    
              |        | value is a minimum delay accurate to the number programmed up to 1uS more than the number programmed.  This 
              |        | delay is added after the last write to the DDS.                                                             
        ------+--------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_ADC_CAL']='''

    0x0758:    DIG_ADC_CAL - Table for DIG ADC Calibration values

        This register provides a DIG ADC calibration hydrant.  This is a 48 deep (2 Entries x 4 DIG gain levels x 6 output configurations) hydrant that
        is written with the offset  and amp; gain values for the ADC.
        The calibration polynomial is as follows:
        Calibrated = (DIG_ADC_CAL [OFFSET] + DIG_ADC_CAL [GAIN] * ADC_SAMPLE_RAW.
        The Cal table is index as {DIFF, SE_POL (always 0 if DIFF), TERM, GAIN}. Note that only via writing to DUT_CONNECT and DIG_REL registers can
        possibley affect the table index value, but not via writing to DBG_DUT_CONNECT_1 and DBG_DIG_CONNECT registers.
        SE-, HiZ:
        Address 0: 14-bit Offset.    Data format: signed                    (1x)
        Address 1: 14-bit Gain.      Data format: unsigned Q1.13      (1x)
        Address 2: 14-bit Offset.    Data format: signed                    (2x)
        Address 3: 14-bit Gain.      Data format: unsigned Q1.13      (2x)
        Address 4: 14-bit Offset.    Data format: signed                    (5x)
        Address 5: 14-bit Gain.      Data format: unsigned Q1.13      (5x)
        Address 6: 14-bit Offset.    Data format: signed                    (10x)
        Address 7: 14-bit Gain.      Data format: unsigned Q1.13      (10x)
        SE-, TERM:
        Address 8: 14-bit Offset.    Data format: signed                    (1x)
        Address 9: 14-bit Gain.      Data format: unsigned Q1.13      (1x)
        Address 10: 14-bit Offset.  Data format: signed                     (2x)
        Address 11: 14-bit Gain.     Data format: unsigned Q1.13      (2x)
        Address 12: 14-bit Offset.  Data format: signed                     (5x)
        Address 13: 14-bit Gain.     Data format: unsigned Q1.13      (5x)
        Address 14: 14-bit Offset.  Data format: signed                     (10x)
        Address 15: 14-bit Gain.     Data format: unsigned Q1.13      (10x)
        SE+, HiZ:
        Address 16: 14-bit Offset.  Data format: signed                     (1x)
        Address 17: 14-bit Gain.     Data format: unsigned Q1.13      (1x)
        Address 18: 14-bit Offset.  Data format: signed                     (2x)
        Address 19: 14-bit Gain.     Data format: unsigned Q1.13      (2x)
        Address 20: 14-bit Offset.  Data format: signed                     (5x)
        Address 21: 14-bit Gain.     Data format: unsigned Q1.13      (5x)
        Address 22: 14-bit Offset.  Data format: signed                     (10x)
        Address 23: 14-bit Gain.     Data format: unsigned Q1.13      (10x)
        SE+, TERM:
        Address 24: 14-bit Offset.  Data format: signed                     (1x)
        Address 25: 14-bit Gain.     Data format: unsigned Q1.13      (1x)
        Address 26: 14-bit Offset.  Data format: signed                     (2x)
        Address 27: 14-bit Gain.     Data format: unsigned Q1.13      (2x)
        Address 28: 14-bit Offset.  Data format: signed                     (5x)
        Address 29: 14-bit Gain.     Data format: unsigned Q1.13      (5x)
        Address 30: 14-bit Offset.  Data format: signed                     (10x)
        Address 31: 14-bit Gain.     Data format: unsigned Q1.13      (10x)
        DIFF, HiZ:
        Address 32: 14-bit Offset.  Data format: signed                     (1x)
        Address 33: 14-bit Gain.     Data format: unsigned Q1.13      (1x)
        Address 34: 14-bit Offset.  Data format: signed                     (2x)
        Address 35: 14-bit Gain.     Data format: unsigned Q1.13      (2x)
        Address 36: 14-bit Offset.  Data format: signed                     (5x)
        Address 37: 14-bit Gain.     Data format: unsigned Q1.13      (5x)
        Address 38: 14-bit Offset.  Data format: signed                     (10x)
        Address 39: 14-bit Gain.     Data format: unsigned Q1.13      (10x)
        DIFF, TERM
        Address 40: 14-bit Offset.  Data format: signed                     (1x)
        Address 41: 14-bit Gain.     Data format: unsigned Q1.13      (1x)
        Address 42: 14-bit Offset.  Data format: signed                     (2x)
        Address 43: 14-bit Gain.     Data format: unsigned Q1.13      (2x)
        Address 44: 14-bit Offset.  Data format: signed                     (5x)
        Address 45: 14-bit Gain.     Data format: unsigned Q1.13      (5x)
        Address46: 14-bit Offset.  Data format: signed                      (10x)
        Address 47: 14-bit Gain.     Data format: unsigned Q1.13      (10x)
        LSB = 2.3v/2^14
        The DIG_ADC_CAL_P register is the address pointer for this hydrant.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        13:00 | DATA  | DIG ADC calibration value hydrant 
              |       | (organized as shown above)        
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_ADC_CAL_P']='''

    0x0754:    DIG_ADC_CAL_P - Address pointer to index DIG_ADC_CAL

        Address pointer for the DIG_ADC_CAL hydrant

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        05:00 | ADR   | Address pointer for the DIG_ADC_CAL hydrant                                                      
              |       | ADR values 48-63 are unused.  Address pointer increments by 1 after each read/write - modulo 64. 
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DAC_STIME']='''

    0x0724:    DIG_DAC_STIME - Digitizer DAC Settling Time

        Settling time reset value 11us.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        11:00 | VAL   | DAC setting time.  Maximum setting time is 41e-6 
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_REL']='''

    0x0804:    DIG_REL - DIG Relay Control

        This resource-based, per-channel register controls the DIG relays. Note that the write to VCM_BAL or TERM may or may not be realized if it's not
        proper based on the current DUT CONNECT state. The read back value of the register will always reflect the last value wrote to this register.
        However, it may or may not be the current status of the switches if the last write was not realized. The UPD_INV bit is set with any write to
        the DIG TERM related switches via the DBG_DIG_CONNECT register. It will be re-set when written to it (RC behavior), which will restore all its
        controlling relays/state to default state as defined by DIG_REL register reset state.

        ------+-------------+--------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           31 | BUSY        | Asserted high if DIG GAIN or TERM change operation is in-progress and has not yet                
              |             | completed. Deasserted low when no operation is in-progress.                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           30 | UPD_INV     | Write '1' to this bit to restore all DIG TERM related relays/state to the default reset          
              |             | value defined by DIG_REL register.  Read this bit to determine if any write to DIG TERM related  
              |             | switches via DBG_DIG_CONNECT register occurred and the current state of this register may be     
              |             | invalid due to writes to the DBG_DIG_CONNECT register.                                           
        ------+-------------+--------------------------------------------------------------------------------------------------
           06 | VCM_BAL_WE  |                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
           05 | VCM_BAL     | Controls the TERM_BAL relay                                                                      
              |             | 0 - Not Balanced VCM: close the TMER_BAL relay                                                   
              |             | 1 - Balanced VCM: open the TERM_BAL relay when DUT_CON field of DUT_CONNECT register is set to   
              |             | DUT to DSP (channel) or LOOPBACK Differential connection state                                   
        ------+-------------+--------------------------------------------------------------------------------------------------
           04 | TERM_WE     |                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
           03 | TERM        | This fileds control either the MB_DIG_TERM_P switch or MB_DIG_TERM_N switch or both              
              |             | simutanously based on different DUT connection states defined in DUT_CON field of DUT_CONNECT    
              |             | register.                                                                                        
              |             | Four possible cases are shown below. In any of the case, 0 means open (HighZ), 1 means closed    
              |             | (terminated).                                                                                    
              |             | When DUT_CON field of DUT_CONNECT register is set to DUT to DSP and LOOPBACK for P channel SE,   
              |             | this field only controls the MB_DIG_TERM_P switch (MB_DIG_TERM_N switch is closed by F/W to make 
              |             | sure N channel is terminated).                                                                   
              |             | When DUT_CON field of DUT_CONNECT register is set to DUT to DSP and LOOPBACK for N channel SE    
              |             | only, this field only controls the MB_DIG_TERM_N switch (MB_DIG_TERM_P switch is closed by F/W   
              |             | to make sure P channel is terminated).                                                           
              |             | When DUT_CON field of DUT_CONNECT register is set to DUT to DSP and LOOPBACK for diff channel,   
              |             | this field only controls both the MB_DIG_TERM_P and MB_DIG_TERM_N switches simutaniously.        
              |             | When DUT_CON field of DUT_CONNECT register is set to DUT to ALT, both MB_DIG_TERM_P and          
              |             | MB_DIG_TERM_N switches are closed by F/W)                                                        
              |             | When DUT_CON filed of DUT_CONNECT register is set to disconnect, both the MB_DIG_TERM_P and      
              |             | MB_DIG_TERM_N switches are always closed.                                                        
        ------+-------------+--------------------------------------------------------------------------------------------------
           02 | GAIN_CTL_WE |                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
        01:00 | GAIN_CTL    | 00: gain 1x                                                                                      
              |             | 01: gain 2x                                                                                      
              |             | 10: gain 5x. This is for DEBUG only, not for SW use.                                             
              |             | 11: gain 10x                                                                                     
        ------+-------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_VCM_CAL']='''

    0x0748:    DIG_VCM_CAL - Table for DIG Common Mode DC

        This register provides a DIG Common Mode DAC calibration hydrant.  This is a 18 deep (2 Entries x 3 DIG gain levels x 3 output configurations)
        hydrant that is written with the offset  and amp; gain values for the Vcm voltage reference programmed into the DIG_VCM_DAC_REF register(s).
        The calibration polynomial is as follows:
        Calibrated = (DIG_VCM_CAL [OFFSET] + DIG_VCM_CAL[GAIN] * DIG_VCM_DAC_REF).
        The Cal table is index as {DIFF, SE_POL (always 0 if DIFF), TERM, GAIN}. Note that only via writing to DUT_CONNECT and DIG_REL registers can
        possibley affect the table index value, but not via writing to DBG_DUT_CONNECT_1 and DBG_DIG_CONNECT registers.
        SE-, HiZ:
        Address 0: 16-bit Offset for Vcm DAC values.  Data format: signed                    (1x)
        Address 1: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (1x)
        Address 2: 16-bit Offset for Vcm DAC values.  Data format: signed                    (2x)
        Address 3: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (2x)
        Address 4: 16-bit Offset for Vcm DAC values.  Data format: signed                    (5x)
        Address 5: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (5x)
        Address 6: 16-bit Offset for Vcm DAC values.  Data format: signed                    (10x)
        Address 7: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (10x)
        SE-, TERM:
        Address 8: 16-bit Offset for Vcm DAC values.  Data format: signed                    (1x)
        Address 9: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (1x)
        Address 10: 16-bit Offset for Vcm DAC values.  Data format: signed                   (2x)
        Address 11: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
        Address 12: 16-bit Offset for Vcm DAC values.  Data format: signed                   (5x)
        Address 13: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
        Address 14: 16-bit Offset for Vcm DAC values.  Data format: signed                   (10x)
        Address 15: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
        SE+, HiZ:
        Address 16: 16-bit Offset for Vcm DAC values.  Data format: signed                   (1x)
        Address 17: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
        Address 18: 16-bit Offset for Vcm DAC values.  Data format: signed                   (2x)
        Address 19: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
        Address 20: 16-bit Offset for Vcm DAC values.  Data format: signed                   (5x)
        Address 21: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
        Address 22: 16-bit Offset for Vcm DAC values.  Data format: signed                   (10x)
        Address 23: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
        SE+, TERM:
        Address 24: 16-bit Offset for Vcm DAC values.  Data format: signed                   (1x)
        Address 25: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
        Address 26: 16-bit Offset for Vcm DAC values.  Data format: signed                   (2x)
        Address 27: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
        Address 28: 16-bit Offset for Vcm DAC values.  Data format: signed                   (5x)
        Address 29: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
        Address 30: 16-bit Offset for Vcm DAC values.  Data format: signed                   (10x)
        Address 31: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
        DIFF, HiZ:
        Address 32: 16-bit Offset for Vcm DAC values.  Data format: signed                   (1x)
        Address 33: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
        Address 34: 16-bit Offset for Vcm DAC values.  Data format: signed                   (2x)
        Address 35: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
        Address 36: 16-bit Offset for Vcm DAC values.  Data format: signed                   (5x)
        Address 37: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
        Address 38: 16-bit Offset for Vcm DAC values.  Data format: signed                   (10x)
        Address 39: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
        DIFF, TERM
        Address 40: 16-bit Offset for Vcm DAC values.  Data format: signed                   (1x)
        Address 41: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
        Address 42: 16-bit Offset for Vcm DAC values.  Data format: signed                   (2x)
        Address 43: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
        Address 44: 16-bit Offset for Vcm DAC values.  Data format: signed                   (5x)
        Address 45: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
        Address46: 16-bit Offset for Vcm DAC values.  Data format: signed                    (10x)
        Address 47: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
        The DIG_VCM_CAL_P register is the address pointer for this hydrant.
        Fullscale of DAC is +/- 4.096V: LSB= 8.192/2^16 = 125e-6V

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        15:00 | DATA  | DIG VCM DAC calibration value hydrant (organized 
              |       | as shown above)                                  
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_VCM_CAL_P']='''

    0x074C:    DIG_VCM_CAL_P - Address pointer to index DIG_VCM_CAL

        Address pointer for the DIG_VCM_CAL hydrant

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        05:00 | ADR   | Address pointer for the SRC_VCM_CAL_OFFSET hydrant                                               
              |       | ADR values 48-63 are unused.  Address pointer increments by 1 after each read/write - Modulo 64. 
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_VCM_DAC_COR']='''

    0x0750:    DIG_VCM_DAC_COR - CAL Corrected version of DIG_VCM_DAC

        Contains the calibration corrected value of the DIG_VCM_DAC. Note that calibration uses the gain and offset values in the calibration registers
        (DIG_VCM_CAL).
        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / 2^16 = 125e-6V

        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred           
              |         | during calibration. Cleared to 0 if no saturation occurred.                    
        ------+---------+--------------------------------------------------------------------------------
           30 | COR_DIS | The corrected value was done with cal disabled, i.e. same value as REF         
              |         | used                                                                           
        ------+---------+--------------------------------------------------------------------------------
           29 | CAL_REF | Reference selection used in correction                                         
              |         | 0: REF2                                                                        
              |         | 1: REF1                                                                        
        ------+---------+--------------------------------------------------------------------------------
        28:24 | CAL_RNG | Valued used to index CAL table Coeficients                                     
        ------+---------+--------------------------------------------------------------------------------
        15:00 | VAL     | This field always contains the version of the value written to the device      
              |         | after a write to the DIG_VCM_DAC register. It is the calibrated value if the   
              |         | CM_DAC_CAL_INH is 0 or the same as the SRC_VCM_DAC_REF if the SRC_CSR register 
              |         | CM_DAC_CAL_INH bit is 1.                                                       
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_VCM_DAC_REF1']='''

    0x071C:    DIG_VCM_DAC_REF1 - Digitizer Common Mode DAC ref drive

        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / 2^16 = 125e-6V

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC force voltage value. A write to this            
              |       | register will initiate programming of the associated       
              |       | DIG_VCM DAC if VCM_CON field of VCM_CONNECT register is    
              |       | set to connect internal DAC to VCM for that DIG channel.   
              |       | The CAL_CSR register DBUSY bit is asserted from when this  
              |       | register is written and deasserted when the settling time  
              |       | for the DAC has elapsed (DIG_DAC_STIME).                   
              |       | Note that writing this register initiates a SPI            
              |       | transaction with the DAC device (AD5763) if VCM_CON field  
              |       | of VCM_CONNECT register is set to connect internal DAC to  
              |       | VCM for that DIG channel. While the SPI transaction is in  
              |       | progress, back pressure on the segbus interface will stall 
              |       | any read or write accesses to registers on the DAC         
              |       | Calibration page until the SPI transaction is complete.    
              |       | Any stalled read or write accesses will complete           
              |       | successfully following the SPI transaction.                
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_VCM_DAC_REF2']='''

    0x0720:    DIG_VCM_DAC_REF2 - Digitizer Common Mode DAC ref zero

        Fullscale of DAC is +/- 4.096V: LSB= 8.192/2^16 = 125e-6V

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC force voltage value. A write to this            
              |       | register will initiate programming of the associated       
              |       | DIG_VCM DAC if VCM_CON field of VCM_CONNECT register is    
              |       | set to connect GND to VCM for that DIG channel.  The       
              |       | CAL_CSR register DBUSY bit is asserted from when this      
              |       | register is written and deasserted when the settling time  
              |       | for the DAC has elapsed (DIG_DAC_STIME).                   
              |       | Note that writing this register initiates a SPI            
              |       | transaction with the DAC device (AD5763) if VCM_CON field  
              |       | of VCM_CONNECT register is set to connect GND to VCM for   
              |       | that DIG channel. While the SPI transaction is in          
              |       | progress, back pressure on the segbus interface will stall 
              |       | any read or write accesses to registers on the DAC         
              |       | Calibration page until the SPI transaction is complete.    
              |       | Any stalled read or write accesses will complete           
              |       | successful following the SPI transaction.                  
        ------+-------+------------------------------------------------------------ 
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
registry['help']['reg']['DSPDAT']='''

    0x0438:    DSPDAT - DSPDAT Read register

        Data from External DDR3 Memory through DSP modules. Note this

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | DAT   | A read (if not started already) will cache read data starting at DSPDAT_P and return a        
              |       | single 32-bit sample.    Depending on DSPDAT settings this could be packed data or Complex or 
              |       | Real data.                                                                                    
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPDAT_CSR']='''

    0x0424:    DSPDAT_CSR - DSPDAT CSR

        Part of MBDIG

        ------+-------------+-------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                 
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           31 | DSP_CMPL    | 1-Data out of Decimation Mux is Complex, 0-Is Real                                                          
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           30 | PARKREQ     | 0-no request to park DSP PLL, 1-Request DSP PLL to go to park state of 250MHz.  Never set to 1 while        
              |             | capture is in process.  Need to set when DECIM is greater than 0 -or- DDC_ENA is set -or- FILT_ENA is set.  
              |             | Need to clear when finish reading all channels of DSPDAT.  Can take 10's of nS to park or un-park.          
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           29 | PARK        | 1-PLL is parked at 250MHz and DSPDAT enabled and ready                                                      
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           28 | DECIM_WE    |                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
        27:24 | DECIM       | Number Stages of decimation 0=none, 1-8 legal                                                               
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           23 | DDC_ENA_WE  |                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           22 | DDC_ENA     | 1-Enable DDC for DSPDAT (convert Real to Complex)                                                           
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           21 | FILT_ENA_WE |                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           20 | FILT_ENA    | 1-Programmed FIR is enabled.  Register setup in FILT_CSR                                                    
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           19 | MEM_CMPL_WE |                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           18 | MEM_CMPL    | 1-Data being read from memory is Complex, 0-Is Real                                                         
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           17 | LPRB_WE     |                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           16 | LPRB        | Low (16-bit) Precision readback on DSPDAT.  Requires the data to by 23-bits maximum resolution or           
              |             | saturation occurs. Two real data words or I and Q will be packed into a single 32-bit word.  Lower bits in  
              |             | real mode will be the first sample, upper bits the second.   In complex, lower bits are I, upper bits are Q 
              |             | 1=ON                                                                                                        
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           15 | SWOVER_WE   | WE [14:12]                                                                                                  
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           14 | SWCTL       | 0- Bits 13 and 12 are under firmware control and are read only,                                             
              |             | 1-Bits 13 and 12 are under software control and are read/write.                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           13 | BACK_IGN    | 1- backup from the first data sample (going back to the end of the capture as defined in                    
              |             | DSPDAT_BLEN) when reading from memory on DSPDAT  and then Ignore/do not return the first VAL number of data 
              |             | samples received by the DSPADAT, 0-Bypass                                                                   
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           12 | DIVBY_ENA   | 1- DIVBY bits utilized in divider, 0- Divide by 1 (bypass)                                                  
        ------+-------------+-------------------------------------------------------------------------------------------------------------
           11 | DIVBY_WE    |                                                                                                             
        ------+-------------+-------------------------------------------------------------------------------------------------------------
        08:00 | DIVBY       | Number to divide by (plus 1) to divide the UTP AVG value.  Converts the 32-bit value into a 23-bit          
              |             | value                                                                                                       
              |             | Write 0 for 1, Write 127 for 128                                                                            
        ------+-------------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPDAT_ENA']='''

    0x0430:    DSPDAT_ENA - DSPDAT Enable

        Part of MBDIG PAx-AC-Plus

        ------+---------+-------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------------------
           31 | ACC_ERR | 1-DSPDAT is enabled and register access other than DSPDAT occurred.                                         
        ------+---------+-------------------------------------------------------------------------------------------------------------
           30 | PRK_ERR | 1-DSPDAT is enabled and the PLL is not parked                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------
           01 | ENA_WE  |                                                                                                             
        ------+---------+-------------------------------------------------------------------------------------------------------------
           00 | ENA     | 1- readback on DSPDAT enabled, Capture disabled,                                                            
              |         | 0- DSPDAT read disabled, Captures enabled                                                                   
              |         | Only enable DSPDAT after all settings have been setup and if using, the DSP PLL, it is parked (from status) 
              |         | at 250MHz                                                                                                   
              |         | (Only reads from DSPDAT allowed while DSPDAT_ENA set, DSPDAT_P is presumed already written)                 
        ------+---------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPDAT_LEN']='''

    0x0428:    DSPDAT_LEN - DSPDAT Length of Capture

        Resource selects CH

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        27:00 | LEN   | Total Sample Length, (Each sample is 32-bits in real, 64-bits in complex) Used to determine   
              |       | the end of the capture when utilizing DSPDAT_CSR::BACKUP register.  CPU may read more or less 
              |       | than the LEN specified.    Register is reset on DSPDAT_ENA = 0                                
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPDAT_P']='''

    0x0434:    DSPDAT_P - DSPDAT Address pointer

        Pointer for MEMPRT (External DDR3 Memory).  Accesses external DDR3; read will start queuing read fifo
        Write will set DDR3 at location DSPDAT_P.  All read will auto-increment DSPDAT_P.

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        26:00 | ADR   | The current address location of DSPDAT.  A write to this location will flush the read fifo.      
              |       | The memory address is in 32-bit samples and LSbit will increment per 32-bit sample               
              |       | All captures must be completed prior to writing this register as a write to this register will   
              |       | start pre-fetching read data.  This decreases the latecy of reading the first DSPDAT data word.  
              |       | A capture Arm (on any CH) will flush this data pipe and any remaining data will not be returned. 
              |       | The Value written for a read from DSPDAT must have the lower 4 bits equal to zero.               
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPDAT_RESEQ']='''

    0x042C:    DSPDAT_RESEQ - DSPDAT Resequencer

        Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM

        ------+--------+------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                
        ------+--------+------------------------------------------------------------------------------------------------------------
           31 | ENA_WE |                                                                                                            
        ------+--------+------------------------------------------------------------------------------------------------------------
           30 | ENA    | 1- resequencing data on DSPDAT 0-Bypass                                                                    
        ------+--------+------------------------------------------------------------------------------------------------------------
           28 | LEN_WE |                                                                                                            
        ------+--------+------------------------------------------------------------------------------------------------------------
        27:00 | LEN    | Number of samples to skip or ignore (32-bits in real, 64-bits in complex) when utilizing the               
              |        | resequencer.   0-no skipping, 1-use every other sample, 2-use every third sample, etc. used on DSPDAT only 
              |        | Register is reset on DSPDAT_ENA=0.   If BACKUP is on, the ignored samples apply to the backup as well.     
              |        | Length must be programmed to a value less than DSPDAT_LEN                                                  
        ------+--------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DSP_CSR']='''

    0x0500:    DSP_CSR - DSP CSR

        Requires Multi-resource logic-or readback.

        ------+----------------+--------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                
        ------+----------------+--------------------------------------------------------------------------------------------
           09 | TRIG_NOARM_ERR | A trigger occurred (either START or NEXT) while the SM was IDLE (not ARMed)                
              |                | (trigger was not acted on)                                                                 
        ------+----------------+--------------------------------------------------------------------------------------------
           08 | TRIG_BSY_ERR   | A trigger occurred (either START or NEXT) while the SM was busy. (i.e. trigger was         
              |                | not acted on)                                                                              
        ------+----------------+--------------------------------------------------------------------------------------------
           07 | NEXT_TRIG_ERR  | A NEXT trigger occurred while the SM was armed and ready ... but expecting a               
              |                | START trigger. (trigger was not acted on)                                                  
        ------+----------------+--------------------------------------------------------------------------------------------
           06 | STRT_TRIG_ERR  | A START trigger occurred while the SM was armed and ready ... but expecting a              
              |                | NEXT trigger (trigger was not acted on)                                                    
        ------+----------------+--------------------------------------------------------------------------------------------
        05:04 | CUR            | Current Status of the Digitization                                                         
              |                | 0-IDLE,  1-ARM (waiting for start),  2-RUN,                                                
              |                | 3-RunWait (waiting for data to be sent to DDR3, last loop only)                            
        ------+----------------+--------------------------------------------------------------------------------------------
           01 | STRT           | 1-A Capture has started (armed and start trig) on CH defined by resource (sticky, reset by 
              |                | software only; assumed cleared prior to any ARM)                                           
        ------+----------------+--------------------------------------------------------------------------------------------
           00 | OVR            | 1-Overrange occurred on CH defined by resource (sticky, during or outside of a capture).   
              |                | Ununsed in PRISM.                                                                          
        ------+----------------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_DBG']='''

    0x0504:    DSP_DBG - DSP Debug

        Intended for Hardware Debug Only

        ------+---------+---------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                           
        ------+---------+---------------------------------------------------------------------------------------
        19:16 | ADC_SM  | ADC_TRIG State Machine Current State (For Debug only; may glitch as actual SM in      
              |         | different clock domain)                                                               
        ------+---------+---------------------------------------------------------------------------------------
        15:00 | CUR_TRG | Current trigger being tracked up to total loop_cnt (For Debug only; may glitch during 
              |         | digitization as actual count in different clock domain)                               
        ------+---------+--------------------------------------------------------------------------------------- 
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

    0x0808:    DUT_CONNECT - DUT resource connect/disconnect

        This resource-based, per-resource register is used by software to connect or disconnt DUT pins on the PRISM instrument. The DBG_DUT_CONNECT_1
        register is used to directly control the switches which provide the connect/disconnect capability, and should only be used for debug or DCV
        purposes. The UPD_INV bit is set with any write to the DUT_CON related switches via the DBG_DUT_CONNECT_1 register. It will be re-set when
        written to it (RC behavior), which will restore all its controlling relays/state to default state as defined by DUT_CONNECT register reset
        state.
        If a new state is requested when the status shows it is invalid, the connect FSM will follow the normal process of transitioning from the
        previous known state to the requested state, regardless of whether this is a valid or safe state transition. DCV should put relays and switches
        in safe state for transition before requesting mode change.
        Note that for any write to DUT_CON, if the current value in VCM_BAL or TERM filed of DIG_REL register is not proper for that DUT CON state, F/W
        will force the VCM_BAL and/or TERM switches to the proper settings based on the DUT CON state. However, the value in VCM_BAL and/or TERM field
        of DIG_REL register remain unchanged.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           31 | BUSY       | Asserted high if a connect or disconnect operation is in-progress and has not yet                
              |            | completed. Deasserted low when no connect or disconnect operation is in-progress and the         
              |            | SW_MEM_STIME interval has elapsed.                                                               
        ------+------------+--------------------------------------------------------------------------------------------------
           30 | UPD_INV    | Write '1' to this bit to restore all DUT_CON related relays/state to the default reset           
              |            | value defined by DUT_CONNECT register. Read this bit to determine if any write to DUT_CON        
              |            | related switches via DBG_DUT_CONNECT_1 register occurred and the current state of this register  
              |            | may be invalid due to writes to the DBG_DUT_CONNECT_1 register.                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | DUT_CON_WE |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        03:00 | DUT_CON    | AWG/DIG, A/B and P/N  are based on resource selection (refer to resource mapping in              
              |            | 2.6) (Note: if a disconnect command is issued to an inactive A or B resource, no action will be  
              |            | taken to the active A/B resource, i.e the inactive A/B resource is already disconnected and the  
              |            | active A/B will remains in its current connect state)                                            
              |            | Bit Field Encoding:                                                                              
              |            | 0X00b: Disconnect current path - guarantees resource is disconnected regardless what connect     
              |            | state was connected (Disconnects both P/N if connected in DIFF mode)                             
              |            | 0X01b: Disconnect DSP to DUT (Disconnects both P/N if connected in DIFF mode)                    
              |            | 0X10b: Disconnect ALT to DUT (Disconnects both P/N if connected in DIFF mode)                    
              |            | 0X11b: Disconnect LOOPBACK (Disconnects both P/N if connected in DIFF mode)                      
              |            | 1000b: NOP (No action taken from this write) - reserved not for S/W use                          
              |            | 1001b: connect DUT to DSP SE (single-ended)                                                      
              |            | 1010b: connect DUT to ALT SE (alternate path for PPMU, Single-ended)                             
              |            | 1011b: loopback connection SE Single-ended (Note: to fully connect to loopback, both the AWG and 
              |            | DIG resources MUST be put into loopback mode. This will NOT be handled automatically by the F/W) 
              |            | 1100b: NOP - reserved not for S/W use                                                            
              |            | 1101b: Connect DUT to DSP (channel) Differential (operates on both the P and N resources). Also  
              |            | open the TERM_BAL relay when VMC_BAL field of DIG_REL register is set to balanced state          
              |            | 1110b: Connect DUT to ALT (alternate path for PPMU) Differential (operates on both the P and N   
              |            | resources) - reserved not for S/W use                                                            
              |            | 1111b: Loopback connection Differential (Note: to fully connect to loopback, both the AWG and    
              |            | DIG resources MUST be put into loopback mode. This will NOT be handled automatically by the      
              |            | F/W). Also open the TERM_BAL relay when VMC_BAL field of DIG_REL register is set to balanced     
              |            | state                                                                                            
              |            | Note 1: A connect to DUT to DSP on AP/AN resource will mark the associated BP/BN mux resource    
              |            | disconnected and vice versa, since only AP/AN-path is active or BP/BN-path is active at a time   
              |            | on PRISM. For DUT to DSP SE, only P channel or N channel can be active at a time, e.g. a connect 
              |            | to AP will disconnect AN and vice versa. Same rules apply to BP/BN. For DUT to DSP DIFF, if one  
              |            | or both of the resource AP/AN is selected, AP/AN diff DUT to DSP connection is fulfilled. Same   
              |            | for BP/BP diff DUT to DSP.                                                                       
              |            | Note 2: Loopback works the same as DUT to DSP.                                                   
              |            | Note 3: For DUT to ALT connection, it is different from DUT to DSP and loopback connection,      
              |            | which allows independent control per P and N channel. For DUT to ALT SE, it is valid to select   
              |            | both APandAN, or both BPandBN, or both APandBN, or both BPandAN. However, only AP or BP is       
              |            | allowed to connect to ALT_P at a time. Same rules apply to AN/BN.                                
              |            | Note 4: If an AWG or DIG pin (either P or N) is configured for differential mode. The            
              |            | corresponding P or N resource will also be updated to reflect the same connect state (either DUT 
              |            | to DSP or LOOPBACK differential) If a disconnect command is issued to either the P or N          
              |            | differential resource, both the P and N will be disconnected. If a single ended command is       
              |            | issued to either the P or N resource, the corresponding P or N resource will be disconnected     
              |            | (foe either DUT to DSP or LOOPBACK). Note disconnect DSP to DUT command 0X01 will only           
              |            | disconnect if previous command is DUT to DSP SE 1001 or DUT to DSP DIFF 1101. If the previous    
              |            | command is not DUT to DSP, the disconnect DSP TO DUT command will not be fulfilled, nothing will 
              |            | happen, BUSY bit in this register will never assert, and the read back of DUT_CON field should   
              |            | still reflect the previous fulfilled command, which is the true connection state. Same rules     
              |            | apply for discoonect ALT to DUT 0X10 and disconnect LOOPBACK 0X11. But disconnect current path   
              |            | command 0X00 will disconnect the selected resource only regardless of the previous command. To   
              |            | disconnect all related switches for the channel, all four resources related to the channel need  
              |            | to be selected when using disconnect current path command.                                       
              |            | Note 5: Not all resource combinations are valid. Refer to appendix 7.6 for more details.         
              |            | Refer to truth table in appendix 7, and appendix 7.1, 7.2 and 7.4 for switches need to be closed 
              |            | for different DUT connection                                                                     
        ------+------------+-------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['EVENT']='''

    0x0594:    EVENT - Event Bus Setup (DiamondX)

        Resource selects CH
        This is the Event Bus Enable and Selection used on the Native DiamondX version of MBDIG (Not using X-Adaptor/X-Native)

        ------+--------------+---------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                 
        ------+--------------+---------------------------------------------------------------------------------------------
           31 | STRAP_DMDX   | 1-DMDx Strapping  0-XSeries Strapping. Always hard wire to 1 for PRISM                      
        ------+--------------+---------------------------------------------------------------------------------------------
           30 | STRAP_FPGA   | 1- FPGA CH3 and CH4, 0-CH1 and CH2. Always hard wire to 0 for PRISM                         
        ------+--------------+---------------------------------------------------------------------------------------------
           23 | MB_MODE_WE   |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
           22 | MB_MODE      | Use MockingBird (Prism) event mode, which is:                                               
              |              | Hardwired START/NEXT triggers to segbus events 4/5 for dig channel 0 (rsrc 8-11) and segbus 
              |              | events 6/7 for dig channel 1 (rsrc 12-15)                                                   
              |              | Added support for START trigger only on the first pass of the trigger loop count and NEXT   
              |              | trigger for all the subsequent passes through the loop counter                              
              |              | NOTE: This mode was requested by SW and adds no value to the FW (FW does nothing different  
              |              | between a START and NEXT trigger)                                                           
        ------+--------------+---------------------------------------------------------------------------------------------
           21 | STOP_EN_WE   |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
           20 | STOP_EN      | 1- Enable stop Event Trig, Disable stop Sync Trig                                           
              |              | 0- Disable Stop Event Trigger                                                               
        ------+--------------+---------------------------------------------------------------------------------------------
           19 | STOP_SEL_WE  |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
        18:16 | STOP_SEL     | Which Event line to select for StopTrigger                                                  
        ------+--------------+---------------------------------------------------------------------------------------------
           13 | ARM_EN_WE    |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
           12 | ARM_EN       | 1- Enable Arm Event Trig, Disable Arm Sync Trig                                             
              |              | 0- Disable Arm Event Trigger                                                                
        ------+--------------+---------------------------------------------------------------------------------------------
           11 | ARM_SEL_WE   |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
        10:08 | ARM_SEL      | Which Event line to select for Arm Trigger                                                  
        ------+--------------+---------------------------------------------------------------------------------------------
           07 | NEXT_EN_WE   |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
           06 | NEXT_EN      | 1- If envelope trigger is off (See Reg CPU)- Enable Next Event Trigger, Disable Start       
              |              | Sync Trigger                                                                                
              |              | 0- Disable Next Event Trigger                                                               
        ------+--------------+---------------------------------------------------------------------------------------------
           05 | START_EN_WE  |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
           04 | START_EN     | 1- If envelope trigger is off (See Reg CPU)- Enable Start Event Trigger, Disable            
              |              | Start Sync Trigger                                                                          
              |              | 0- Disable Start Event Trigger                                                              
        ------+--------------+---------------------------------------------------------------------------------------------
           03 | START_SEL_WE |                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------
        02:00 | START_SEL    | Which Event line to select for Start Trigger                                                
        ------+--------------+--------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['FILT']='''

    0x0574:    FILT - Pre-DDC FIR Filter Coef Tap Data

        Part of MBDIG PAx-AC-Plus

        ------+-------+--------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------------------
        16:00 | COEF  | Signed Coefficient Data (for specified TAP)                                                            
              |       | Data for coefficient has 15 fractional (decimal) bits allowing for a true 1x and -1x.     0x8000 = 1.0 
              |       | 0x18000 = -1.0    0x0001 = 1/32,768                                                                    
              |       | All coefficients must add up to between -1.0 and 1.0                                                   
              |       | If any individual coefficient is less than -1 or greater than 1, clipping may occur depending on other 
              |       | coefficients and ADC data being processed                                                              
              |       | That being stated, allowable programmable values are -2 to almost 2                                    
        ------+-------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FILT_CSR']='''

    0x056C:    FILT_CSR - Pre-DDC FIR Filter CSR

        There is a two step process to load new coefficients to the filter.  The first step can be done at any time, write the coeficients into an FPGA
        internal memory using FILT_P and FILT registers.  The second step can only be done when there is a stable dsp/adc clock available.  Write the
        FILT_CSR::LOAD bit which will transfer all coefficients from the FPGA internal memory to the actual 192-tap FIR filter.
        Part of MBDIG PAx-AC-Plus. Unused for PRISM now until the decision is made to add the new FIR filter.

        ------+-----------+---------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                             
        ------+-----------+---------------------------------------------------------------------------------------------------------
           31 | UFLOW_ERR | 1-Interface to the FIR detected not enough data to load all 192 taps (FIR                               
              |           | event_s_reload_tload_unexpected occurred)                                                               
        ------+-----------+---------------------------------------------------------------------------------------------------------
           30 | OFLOW_ERR | 1-Interface to the FIR detected too much data on load of 192 taps.   (FIR                               
              |           | event_s_reload_tload_missing occurred)                                                                  
        ------+-----------+---------------------------------------------------------------------------------------------------------
           04 | LOAD      | Load all the coefficients from internal memory into the filter.   DIRTY bit will clear and BSY bit will 
              |           | be set until coefficients loaded.                                                                       
              |           | Only write bit if the DSP/ADC clock domain is stable and ready for use.                                 
              |           | On a capture this is when:                                                                              
              |           | - STAT::LOCK_LS_ERR=0                                                                                   
              |           | - STAT::LOCK_HS_ERR=0                                                                                   
              |           | - RST::DSP_CLK_ENA=1                                                                                    
              |           | On a DSPDAT readback this is when:                                                                      
              |           | -DSPDAT_CSR::PARKREQ=1                                                                                  
              |           | -DSPDAT_CSR::PARK=1                                                                                     
        ------+-----------+---------------------------------------------------------------------------------------------------------
           03 | BSY       | 1- Load in progress                                                                                     
        ------+-----------+---------------------------------------------------------------------------------------------------------
           02 | DIRTY     | 1- New coefficient data in internal memory, LOAD not set yet                                            
        ------+-----------+---------------------------------------------------------------------------------------------------------
           01 | ENA_WE    |                                                                                                         
        ------+-----------+---------------------------------------------------------------------------------------------------------
           00 | ENA       | 1-Use Equalization Filter 0-Bypass                                                                      
              |           | Resource 0 = CH1 or DSPDAT,  Resource 1 = CH2                                                           
              |           | If enabling and using DSPDAT, DSPDAT_CSR::MEM_CMPL must be 0                                            
        ------+-----------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FILT_P']='''

    0x0570:    FILT_P - Pre-DDC FIR Filter Coef Tap pointer

        Part of MBDIG PAx-AC-Plus

        ------+--------+--------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                            
        ------+--------+--------------------------------------------------------------------------------------------------------
           08 | TAP_WE |                                                                                                        
        ------+--------+--------------------------------------------------------------------------------------------------------
        07:00 | TAP    | Current Address offset of COEF data.  Auto increments on every write with COEF_WE set or any read of   
              |        | register.                                                                                              
              |        | 1-192 is valid                                                                                         
              |        | 0, 193-255 are illegal and will write or read to portions of the internal memory that are not used for 
              |        | loading coefficients.                                                                                  
        ------+--------+-------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['GLBLMODE']='''

    0x052C:    GLBLMODE - Global Mode Settings

        One Mode setting for both channels within FPGA

        ------+------------------+-------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                     
        ------+------------------+-------------------------------------------------------------------------------------------------
           31 | PRND_UTP_OFF_WE  |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
           30 | PRND_UTP_OFF     | 0: Turn on Pseudo Random generator for UTP traffic within modulo 4096 transfers to create a     
              |                  | random read and write pattern thus allowing utp averaging to remove noise introduced via high   
              |                  | speed DDR3 memory                                                                               
              |                  | 1: Turn off the pseudo random generator                                                         
        ------+------------------+-------------------------------------------------------------------------------------------------
           29 | PRND_DEYE_OFF_WE |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
           28 | PRND_DEYE_OFF    | 0: Turn on Pseudo Random generator for Read traffic.  Read traffic (data thrown away) generated 
              |                  | every (between) 480ns and 900ns.  This will replace the periodic 1000nS traffic required by the 
              |                  | Xilinx DDR3 Controller logic.                                                                   
              |                  | 1: Turn off the pseudo random generator                                                         
        ------+------------------+-------------------------------------------------------------------------------------------------
           27 | DEC_PWR_WE       |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
        26:23 | DEC_PWR          | Number of decimation stages utilized for power calculation and envelope trigger.  0- In         
              |                  | Complex mode: not valid.  DEC_PWR must equal or be greater than DEC if Envelope Trigger is on   
              |                  | (CPU::EN_ENV=1).                                                                                
        ------+------------------+-------------------------------------------------------------------------------------------------
           18 | ADCLS_PWD_WE     |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
        17:16 | ADCLS_PWD        | 0: Both Channels powered UP                                                                     
              |                  | 1: Power Down Channel 0 (Power up CH1)                                                          
              |                  | 2: Power Down Channel 1 (Power up CH0)                                                          
              |                  | 3: Power Down Both Channels                                                                     
        ------+------------------+-------------------------------------------------------------------------------------------------
           13 | ADC400_WE        |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
           12 | ADC400           | 0: Use ADC-HR (250MHz), 1:Use ADC-HS(400MHz). FW always hardwire to 1 for MB since              
              |                  | there's no low speed ADC (ADC-HR or ADCLS)                                                      
        ------+------------------+-------------------------------------------------------------------------------------------------
           08 | DEC_WE           |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
        07:04 | DEC              | Number of Decimation Stages Required                                                            
              |                  | 0- In Complex mode: not valid.  In Real Mode: bypasses DDC.                                     
        ------+------------------+-------------------------------------------------------------------------------------------------
           01 | CPLX_WE          |                                                                                                 
        ------+------------------+-------------------------------------------------------------------------------------------------
           00 | CPLX             | 0-Real (DDC is held in reset), 1-Complex                                                        
        ------+------------------+------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['HBDIG_P2']='''

    0x0588:    HBDIG_P2 - MBDIG PAx-AC-Plus Enable

        Part of MBDIG PAx-AC-Plus
        Resource selects CH

        ------+--------+-----------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                   
        ------+--------+-----------------------------------------------------------------------------------------------
           01 | HBP_WE |                                                                                               
        ------+--------+-----------------------------------------------------------------------------------------------
           00 | HBP    | Write a 1 to enable PAx-AC-Plus variations.  Specifically:                                    
              |        | ADCHS data written to memory is 4x larger than previous (This allows for larger precision     
              |        | through Decimating filters)                                                                   
              |        | Each channel self clears independently when capture is done or is cancelled.  (Current Status 
              |        | changes from not idle (ARM, RUN, Wait) to IDLE)                                               
              |        | This bit needs to be set just prior to an arm for every capture                               
        ------+--------+----------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['ITRG_CSR']='''

    0x1FD8:    ITRG_CSR - Input triggers control hydrant

        This sets the delay for the input Trigger. There are up to 8 triggers available, the number is specific to the instrument is indicated in
        ITRG_CSR_MAX field.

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
registry['help']['reg']['LOOP_CNT']='''

    0x0518:    LOOP_CNT - Number of loops to run

        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        15:00 | CNT   | Number of times to expect a trigger to start digitizing to a unique location in memory.          
              |       | Each trigger, records to memory SMP_LEN number of samples UTP averaged NUM_AVG times.   For each 
              |       | new Loop (after the first) the new starting memory location starts at the next modulo-16 32-bit  
              |       | word location in memory.                                                                         
              |       | Value of 0 is Illegal                                                                            
              |       | Example1) if SMP_LEN=33, SMP_ADR=0,  LOOP_CNT=4, NUM_AVG=(#)                                     
              |       | 33 samples starting at 0x00 for first loop                                                       
              |       | 33 samples starting at 0x30 for second loop                                                      
              |       | 33 samples starting at 0x60 for third loop                                                       
              |       | 33 samples starting at 0x90 for fourth loop                                                      
              |       | Example2) if SMP_LEN=16, SMP_ADR=0x10,  LOOP_CNT=3, NUM_AVG=(#)                                  
              |       | 16 samples starting at 0x10 for first loop                                                       
              |       | 16 samples starting at 0x20 for second loop                                                      
              |       | 16 samples starting at 0x30 for third loop                                                       
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LOOP_CNT_ACTUAL']='''

    0x05A0:    LOOP_CNT_ACTUAL - Actual Number of loops

        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        15:00 | CNT   | Actual number of loops started. This is different from LOOP_CNT register, which is the           
              |       | Number of times to expect a trigger to start digitizing to a unique location in memory. Note     
              |       | whenever the loop starts, the LOOP_CNT_ACTUAL indicates the number of loops started even though  
              |       | it is not completed. The actual captured sample = (LOOP_CNT_ACTUAL-1) * SMP_LEN +                
              |       | SMP_LEN_ACTUAL. Note this register is indeed read-only. The "RW" is only for software simulator. 
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEMDAT']='''

    0x0408:    MEMDAT - Memory Read or Write Data

        Data to and from External DDR3 Memory. Note this is a generic register to write or read back external DDR3 memory, while the read-only DSPDAT
        register is only meant to read back captured data from DDR3 memory. DSPDAT is created for PAX-AC PLUS to allow "post-processing" of the
        capture data before reading back. The max memory size is 128M 32-bit sample. Both the MEMDAT and DSPDAT register access the entire 128M Sample
        DDR3 memory connected to each MB FPGA for both DIG channels per MB FPGA. LSB = 2.3V/2^N/64 = 2.3V/16384/128 = 1.19409uV. Formula is: Fvalue =
        Ivalue (2's complement) * LSB. Note the LSB is nomimal value without cal with 1x gain.

        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        31:00 | DAT   | A read (if not started already) will cache read data starting at MEMPTR_P and return a       
              |       | single 32-bit sample.  A write will write data at location MEMPTR_P                          
              |       | If LOOP_CNT is greater than 1, and the value in SMP_LEN is not modulo-16, there will be NULL 
              |       | samples present between loops that will force the starting memory location of the next       
              |       | LOOP_CNT to be on a modulo-16 address location.                                              
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEMDAT_P']='''

    0x0404:    MEMDAT_P - Address Location for MEMDAT

        Pointer for MEMPRT (External DDR3 Memory)  Accesses external DDR3, read will start queing read fifo
        Write will write to DDR3 at location MEMDAT_P.  All read and writes will auto-increment MEMDAT_P.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        26:00 | ADR   | The current address location of MEMDAT.  A write to this location will flush the read fifo. 
              |       | The memory address is in 32-bit samples and LSbit will increment per 32-bit sample          
              |       | The Value written for a read from MEMDAT must have the lower 4 bits equal to zero.          
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEM_CSR']='''

    0x0400:    MEM_CSR - Memory CSR

        Requires Multi-resource logic-or readback.

        ------+---------+----------------------------------------------------------------------------------
          Bit | Name    | Description                                                                      
        ------+---------+----------------------------------------------------------------------------------
           31 | RSTCPU  | 1-Reset pulse to CPU FIFOs, Bits                                                 
              |         | Control bits - 27:16                                                             
        ------+---------+----------------------------------------------------------------------------------
           30 | RSTUTP  | 1-Reset pulse to UTP FIFOs, Bits  (ch by rsrc)                                   
              |         | Control bits - 15:0                                                              
        ------+---------+----------------------------------------------------------------------------------
           29 | BIST_ER | 1-BIST turned on while CPU or Digitization in progress (sticky)                  
        ------+---------+----------------------------------------------------------------------------------
           28 | CPU_ERR | 1-rd or wr to DDR3 from CPU path while Digitization or BIST in progress (sticky) 
        ------+---------+----------------------------------------------------------------------------------
           22 | CCEMP_N | 0-CPU command and write fifo Empty                                               
        ------+---------+----------------------------------------------------------------------------------
           21 | CCUND   | 1-CPU command and write fifo underflow (sticky)                                  
        ------+---------+----------------------------------------------------------------------------------
           20 | CCOVF   | 1- CPU command and write fifo overflow (sticky)                                  
        ------+---------+----------------------------------------------------------------------------------
           18 | CREMP_N | 0-CPU read fifo underflow Empty                                                  
        ------+---------+----------------------------------------------------------------------------------
           17 | CRUND   | 1-CPU read fifo underflow (sticky)                                               
        ------+---------+----------------------------------------------------------------------------------
           16 | CROVF   | 1- CPU Read fifo overflow (sticky)                                               
        ------+---------+----------------------------------------------------------------------------------
           14 | CFEMP_N | 0- UtpAvg CFIFO is Empty (ch specified by rsrc)                                  
        ------+---------+----------------------------------------------------------------------------------
           13 | CFUND   | 1- UtpAvg CFIFO Underflow (Sticky,ch by rsrc)                                    
        ------+---------+----------------------------------------------------------------------------------
           12 | CFOVF   | 1- UtpAvg CFIFO Overflow (Sticky,ch by rsrc)                                     
        ------+---------+----------------------------------------------------------------------------------
           10 | WFEMP_N | 0- UtpAvg WFIFO is Empty(ch specified by rsrc)                                   
        ------+---------+----------------------------------------------------------------------------------
           09 | WFUND   | 1- UtpAvg WFIFO Underflow (Sticky,ch by rsrc)                                    
        ------+---------+----------------------------------------------------------------------------------
           08 | WFOVF   | 1- UtpAvg WFIFO Overflow (Sticky,ch by rsrc)                                     
        ------+---------+----------------------------------------------------------------------------------
           06 | RFEMP_N | 0- UtpAvg RFIFO is Empty(ch specified by rsrc)                                   
        ------+---------+----------------------------------------------------------------------------------
           05 | RFUND   | 1- UtpAvg RFIFO Underflow (Sticky,ch by rsrc)                                    
        ------+---------+----------------------------------------------------------------------------------
           04 | RFOVF   | 1- UtpAvg RFIFO Overflow (Sticky,ch by rsrc)                                     
        ------+---------+----------------------------------------------------------------------------------
           02 | AFEMP_N | 0- UtpAvg AFIFO is Empty(ch specified by rsrc)                                   
        ------+---------+----------------------------------------------------------------------------------
           01 | AFUND   | 1- UtpAvg AFIFO Underflow (Sticky,ch by rsrc)                                    
        ------+---------+----------------------------------------------------------------------------------
           00 | AFOVF   | 1- UtpAvg AFIFO Overflow (Sticky,ch by rsrc)                                     
        ------+---------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEM_DBG']='''

    0x0410:    MEM_DBG - Memory Debug

        Intended for Hardware Debug Only

        ------+--------+----------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                            
        ------+--------+----------------------------------------------------------------------------------------
        11:08 | ARB_SM | Current state of round robin State Machine (For Debug only; may glitch as actual SM in 
              |        | different clock domain)                                                                
        ------+--------+----------------------------------------------------------------------------------------
        03:00 | UTP_SM | UTP_AVG State Machine Current State (For Debug only; may glitch as actual SM in        
              |        | different clock domain)                                                                
        ------+--------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['NUM_AVG']='''

    0x051C:    NUM_AVG - Number of times to UTP Average

        Resource selects CH

        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        09:00 | DAT   | Number of times to UTP average (accumulation is done in FPGA, final division is done in 
              |       | software)                                                                               
              |       | 0-raw sample (no loops),                                                                
              |       | 1-accumulate to first DDR3 raw sample once (2 loops).                                   
              |       | 2- accumulate to first raw sample twice (3 loops), etc                                  
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['NUM_AVG_ACTUAL']='''

    0x05A4:    NUM_AVG_ACTUAL - Number of times to UTP Average of current

        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        09:00 | DAT   | Actual number of times to UTP average of current loop. This is different from NUM_AVG      
              |       | register. Note this register is indeed read-only. The "RW" is only for software simulator. 
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWRDAT']='''

    0x0568:    PWRDAT - Power Data

        Power Data from window of last capture.  Separate data register per resource. Not Applicable for PRISM.

        ------+-------+----------------------------------------------------------------
          Bit | Name  | Description                                                    
        ------+-------+----------------------------------------------------------------
        31:00 | DAT   | Power data of last capture, readback order defined in PWRDAT_P 
        ------+-------+---------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWRDAT_P']='''

    0x0564:    PWRDAT_P - Power Data Pointer

        Pointer for PWRDAT.   Access 96-bit Power data value.  All reads will auto-increment PWRDAT_P. Separate address pointer register per resource.
        Not Applicable for PRISM.

        ------+-------+-------------------------------------------------------------
          Bit | Name  | Description                                                 
        ------+-------+-------------------------------------------------------------
        01:00 | ADR   | The current address location of PWRDAT.  Valid location 0-2 
              |       | 0=PWRDAT[31:  0]                                            
              |       | 1=PWRDAT[63:32]                                             
              |       | 2=PWRDAT[95:64]                                             
        ------+-------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWRHLD']='''

    0x055C:    PWRHLD - Power Data Hold Off ADC Samples

        Window (count of decimated ADC samples) ignored prior to using PWRWIN, Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:00 | VAL   | Post Start trigger, Number of Decimated ADC samples (both complex and real combined into a 
              |       | single power number) to ignore before using PWRWIN to calculate the power window.          
              |       | Value of 0 makes the first sample part of the window.                                      
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWRWIN']='''

    0x0560:    PWRWIN - Power Data Window of ADC Sample

        Window (count of decimated ADC samples) used for power data , Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM.

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | VAL   | Number of Decimated ADC samples (both complex and real combined into a single power number)   
              |       | to calculate towards the power window.    Value of 0 is Illegal and will be interpreted as 1. 
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['REL_1_STIME']='''

    0x0820:    REL_1_STIME - PhotoMOS relay settling time

        PhotoMOS realy settling timer value select. This relay is used for all ALT and VCM related controls in Figure 17.
        Software does not set this value - it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default
        will be set for SW use.

        ------+-------+--------------------------------------------------------------
          Bit | Name  | Description                                                  
        ------+-------+--------------------------------------------------------------
        14:00 | VAL   | Settling timer countdown value, in 10ns (100MHz clock cycle) 
        ------+-------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['REL_2_STIME']='''

    0x0824:    REL_2_STIME - 2H-14WJ relay settling time

        2H-14WJ realy settling timer value select. This relay is used for all non-DUT related controls including DDS range select, digitizer gain and
        input impedance control, as well as cal_lo/hi_bus in Figure 17.
        Software does not set this value - it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default
        will be set for SW use.

        ------+-------+--------------------------------------------------------------
          Bit | Name  | Description                                                  
        ------+-------+--------------------------------------------------------------
        14:00 | VAL   | Settling timer countdown value, in 10ns (100MHz clock cycle) 
        ------+-------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['REL_CHN']='''

    0x0304:    REL_CHN - Channel specific relay connections

        Update Relays per newer board design

        ------+----------------------+------------------------------------------------------------------------------------------------
          Bit | Name                 | Description                                                                                    
        ------+----------------------+------------------------------------------------------------------------------------------------
           25 | FLTR_BP_300_BYP_WE   | WE [24:19]                                                                                     
        ------+----------------------+------------------------------------------------------------------------------------------------
           24 | NU_ADC_400_TP        | 1-Closed 0-Open (res 0 CH1: K014, 1 CH2: K034).                                                
        ------+----------------------+------------------------------------------------------------------------------------------------
           23 | NU_ADC_400_SE        | 1-Closed 0-Open (res 0 CH1: K010, 1 CH2: K033)                                                 
        ------+----------------------+------------------------------------------------------------------------------------------------
           22 | NU_ADC_400_DC_CPL    | 1-Closed 0-Open (res 0 CH1: K009, 1 CH2: K032).                                                
        ------+----------------------+------------------------------------------------------------------------------------------------
           21 | FLTR_BP_300_OUT      | 1-Closed 0-Open (res 0 CH1: K005, 1 CH2: K028)                                                 
              |                      | This relay is closed to select the 300MHz Band Pass filter (to be used together with           
              |                      | FLTR_BP_300_IN).                                                                               
        ------+----------------------+------------------------------------------------------------------------------------------------
           20 | FLTR_BP_300_IN       | 1-Closed 0-Open (res 0 CH1: K004, 1 CH2: K027) This relay is closed to select                  
              |                      | the 300MHz Band Pass filter (to be used together with FLTR_BP_300_OUT).                        
        ------+----------------------+------------------------------------------------------------------------------------------------
           19 | FLTR_BYP_OUT         | 1-Closed 0-Open (res 0 CH1: K042, 1 CH2: K026)                                                 
              |                      | This relay is closed to select the filter Bypass path (to be used together with FLTR_BYP_IN).  
        ------+----------------------+------------------------------------------------------------------------------------------------
           18 | ADC_SEL_WE           | WE [17:12]                                                                                     
        ------+----------------------+------------------------------------------------------------------------------------------------
           17 | NU_ADC_400_XFRM_OUTN | 1-Closed 0-Open (res 0 CH1: K012, 1 CH2: K037)                                                 
        ------+----------------------+------------------------------------------------------------------------------------------------
           16 | NU_ADC_400_XFRM_OUTP | 1-Closed 0-Open (res 0 CH1: K011, 1 CH2: K036)                                                 
        ------+----------------------+------------------------------------------------------------------------------------------------
           15 | ADC_400              | 1-Closed 0-Open (res 0 CH1: K008, 1 CH2: K031) This relay is closed to select the              
              |                      | 400MHz ADC (can not be set with ADC_250 simultaneously)                                        
        ------+----------------------+------------------------------------------------------------------------------------------------
           14 | NU_ADC_250_XFRM_OUTN | 1-Closed 0-Open (res 0 CH1: K007, 1 CH2: K030)                                                 
        ------+----------------------+------------------------------------------------------------------------------------------------
           13 | NU_ADC_250_XFRM_OUTP | 1-Closed 0-Open (res 0 CH1: K006, 1 CH2: K029)                                                 
        ------+----------------------+------------------------------------------------------------------------------------------------
           12 | ADC_250              | 1-Closed 0-Open (res 0 CH1: K003, 1 CH2: K025) This relay is closed to select the              
              |                      | 250MHz ADC (can not be set with ADC_400  simultaneously)                                       
        ------+----------------------+------------------------------------------------------------------------------------------------
           11 | FLTR_BP_120_BYP_WE   | WE [10:8]                                                                                      
        ------+----------------------+------------------------------------------------------------------------------------------------
           10 | FLTR_BP_120_OUT      | 1-Closed 0-Open (res 0 CH1: K041, 1 CH2: K023) This relay is closed to select                  
              |                      | the 120MHz Band Pass filter (to be used together with FLTR_BP_120_IN).                         
        ------+----------------------+------------------------------------------------------------------------------------------------
           09 | FLTR_BP_120_IN       | 1-Closed 0-Open (res 0 CH1: K039, 1 CH2: K021) This relay is closed to select                  
              |                      | the 120MHz Band Pass filter (to be used together with FLTR_BP_120_OUT).                        
        ------+----------------------+------------------------------------------------------------------------------------------------
           08 | FLTR_BYP_IN          | 1-Closed 0-Open (res 0 CH1: K040, 1 CH2: K022)                                                 
              |                      | This relay is closed to select the filter Bypass path (to be used together with FLTR_BYP_OUT). 
        ------+----------------------+------------------------------------------------------------------------------------------------
           07 | COAX_IFCD_WE         | WE [6:4]                                                                                       
        ------+----------------------+------------------------------------------------------------------------------------------------
           06 | COAX_CD_COM          | 1-Closed 0-Open (res 0 CH1: K035, 1 CH2: K019)                                                 
              |                      | Closed if either bit 4 or 5 is set                                                             
        ------+----------------------+------------------------------------------------------------------------------------------------
           05 | COAX_IFD             | 1-Closed 0-Open (res 0 CH1: K024, 1 CH2: K018) (J010, J14)                                     
        ------+----------------------+------------------------------------------------------------------------------------------------
           04 | COAX_IFC             | 1-Closed 0-Open (res 0 CH1: K013, 1 CH2: K017) (J011, J15)                                     
        ------+----------------------+------------------------------------------------------------------------------------------------
           03 | COAX_IFAB_WE         | WE [2:0]                                                                                       
        ------+----------------------+------------------------------------------------------------------------------------------------
           02 | COAX_IFAB_COM        | 1-Closed 0-Open (res 0 CH1: K038, 1 CH2: K020)                                                 
              |                      | Closed if either bit 0 or 1 is set                                                             
        ------+----------------------+------------------------------------------------------------------------------------------------
           01 | COAX_IFB             | 1-Closed 0-Open (res 0 CH1: K002, 1 CH2: K016) (J012, J16)                                     
        ------+----------------------+------------------------------------------------------------------------------------------------
           00 | COAX_IFA             | 1-Closed 0-Open (res 0 CH1: K001, 1 CH2: K015) (J013, J17)                                     
        ------+----------------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['REL_CSR']='''

    0x0300:    REL_CSR - Status and Busy

        Requires Multi-resource logic-or readback.

        ------+---------+------------------------------------------
          Bit | Name    | Description                              
        ------+---------+------------------------------------------
           01 | BSY_CHN | Busy for  REL_CHN relays, 1-Busy 0-Ready 
        ------+---------+------------------------------------------
           00 | BSY_GBL | Busy for REL_GBL 1-Busy 0-Ready          
        ------+---------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['REL_DLY']='''

    0x030C:    REL_DLY - Analog Settling Time


        ------+---------+----------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                            
        ------+---------+----------------------------------------------------------------------------------------
        11:00 | REL_DEL | Relay Minimum Delay for busy.  (0 to 20.47mS) Hardware delays have 10uS resolution and 
              |         | default to 500uS (i.e. 50= 50*10uS = 500uS to 510uS busy delay)                        
        ------+---------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['REL_GBL']='''

    0x0308:    REL_GBL - Global relay connections


        ------+---------------+------------------------------------
          Bit | Name          | Description                        
        ------+---------------+------------------------------------
           03 | COAX_CALAB_WE | WE [2:0]                           
        ------+---------------+------------------------------------
           02 | COAX_CAL_COM  | 1-Closed 0-Open (K103)             
              |               | Closed if either bit 0 or 1 is set 
        ------+---------------+------------------------------------
           01 | COAX_CALB     | 1-Closed 0-Open (K102) (J004)      
        ------+---------------+------------------------------------
           00 | COAX_CALA     | 1-Closed 0-Open (K101) (J005)      
        ------+---------------+------------------------------------ 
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
registry['help']['reg']['RSSI']='''

    0x0558:    RSSI - Envelope RSSI

        RSSI Logic for envelope trigger, Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM.

        ------+-----------+----------------------------------------------------------
          Bit | Name      | Description                                              
        ------+-----------+----------------------------------------------------------
           25 | POSEDG_WE |                                                          
        ------+-----------+----------------------------------------------------------
           24 | POSEDG    | 1-Rising Edge, 0-Falling Edge                            
        ------+-----------+----------------------------------------------------------
           23 | WIN2_WE   |                                                          
        ------+-----------+----------------------------------------------------------
        21:12 | WIN2      | Width of filter 2, minus 1 (Valid 1-1024)                
              |           | Set to 0 for window of 1, Set to 1023 for window of 1024 
        ------+-----------+----------------------------------------------------------
           11 | WIN1_WE   |                                                          
        ------+-----------+----------------------------------------------------------
        09:00 | WIN1      | Width of filter 1, minus 1 (Valid 1-1024)                
              |           | Set to 0 for window of 1, Set to 1023 for window of 1024 
        ------+-----------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RST']='''

    0x0104:    RST - Reset Control and Domain Enable


        ------+----------------+---------------------------------------------------------------
          Bit | Name           | Description                                                   
        ------+----------------+---------------------------------------------------------------
           05 | SRC_DDS_PWD_WE |                                                               
        ------+----------------+---------------------------------------------------------------
           04 | SRC_DDS_PWD    | 0: Both source DDS powered UP                                 
              |                | 1: Power Down both source DDS                                 
        ------+----------------+---------------------------------------------------------------
           03 | DSP_CLK_ENA_WE |                                                               
        ------+----------------+---------------------------------------------------------------
           02 | DSP_CLK_ENA    | DSP Domain enable = 1, at reset = 0                           
              |                | Must disable and enable only when sample (dsp) clock is clean 
        ------+----------------+---------------------------------------------------------------
           01 | MEM            | 1-Issue a reset pulse to Memory Domain                        
        ------+----------------+--------------------------------------------------------------- 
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
registry['help']['reg']['SLV']='''

    0x0108:    SLV - Master Slave Control (Determines if CH2 is


        ------+------------+-----------------------------------------------------------------------------------
          Bit | Name       | Description                                                                       
        ------+------------+-----------------------------------------------------------------------------------
           05 | FPGASLV_WE |                                                                                   
        ------+------------+-----------------------------------------------------------------------------------
           04 | FPGASLV    | CH1 and CH2 use trigger settings from Master fpga (arm, start, stop, ddc reset)   
              |            | NOT in POR of MBDIG nor PaxACPlus design.                                         
              |            | (Will not be implemented)                                                         
        ------+------------+-----------------------------------------------------------------------------------
           01 | CH1TRG_WE  |                                                                                   
        ------+------------+-----------------------------------------------------------------------------------
           00 | CH1TRG     | 1-CH1 uses trigger settings from CH0 (arm, start, stop,UTPTrig). Ununsed in PRISM 
        ------+------------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SMP_ADR']='''

    0x0514:    SMP_ADR - Sample Address (where to store sample in DDR3

        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        26:00 | ADR   | Sample Address, Location of first sample stored into DDR3 Memory specified in 32bit              
              |       | samples.  (up to max memory size of 128MegSample)                                                
              |       | Bits [3:0] are required to be 0's.  This aligns the sample starting location to the DDR3 minimum 
              |       | block size of 64Bytes (16 32-bit words).                                                         
              |       | Valid range is 0 to 0x7FFFFF0                                                                    
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SMP_LEN']='''

    0x0510:    SMP_LEN - Sample Length

        Resource selects CH

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        27:00 | LEN   | Sample Length, total number of 32bit samples to be  captured into DDR3 memory (up to max      
              |       | memory size of 128MegSample) Number of samples would only be counted on the first pass of UTP 
              |       | averaging if being used.                                                                      
              |       | 0 is illegal                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SMP_LEN_ACTUAL']='''

    0x059C:    SMP_LEN_ACTUAL - Actual Captured Sample Length of current loop

        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        27:00 | LEN   | Actual captured sample length of the current loop. This is different from SMP_LEN register,      
              |       | which is the Sample Length, total number of 32bit samples to be captured into DDR3 memory (up to 
              |       | max memory size of 128MegSample). Note this register is indeed read-only. The "RW" is only for   
              |       | software simulator.                                                                              
        ------+-------+-------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['SRC_CSR']='''

    0x0600:    SRC_CSR - SRC CSR

        Control  and amp; Status register

        ------+---------------------+------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           30 | CFRX_INVALID        | Set when either DBG_SRC_DDS_CFRx register is written with a non-defrault value.   This bit                 
              |                     | will only be cleared when all 3 DBG_SRC_DDS_CFRx values set to their default.                              
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           29 | CFRX_DIRTY          | This bit indicates that the CFRX register(s) have been modified, but a TONE Sequence has not               
              |                     | been initiated so that the AD9910 DDS CFRx registers are coherent with the values in the DBG_SRC_DDS_CFRx  
              |                     | registers.                                                                                                 
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           28 | DDS_FREQ_OVR        | Indicates that the current Frequency Tuning Word (FTW) being executed in a Single Tone or Multi-tone       
              |                     | sequence exceeds 200MHz (i.e. FTW greater than 0x2FAF0800).                                                
              |                     | This is a sticky bit that may be cleared by SW by writing a '1' to this bit or will be cleared by FW when  
              |                     | ARM transitions from 0 to 1.                                                                               
              |                     | This bit will be OR'd with other SEQ Error bits and reported in Global Control.STAT. SRC_SEQ_ERR bit       
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           27 | DDS_ASF_CAL_UNF_OVF | Indicates that an Overflow/Underflow condition was detected while applying Calibration correction to the   
              |                     | AD9910 DDS ASF value (also seen in SRC_TONE_ASF_COR register).  This is a sticky bit that will be set      
              |                     | whenever an UNF/OVF condition is detected and can be cleared by SW by writing a '1' to this bit or will be 
              |                     | cleared by FW when ARM transitions from 0 to 1.                                                            
              |                     | The Global Control.STAT.DDS_ASF_UNF_OVF will report the value of this bit.                                 
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           26 | BP_NEXT_EN_WE       |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           25 | BP_NEXT_EN          | Enables/Disables BP events for SRC Sequence Next Trigger                                                   
              |                     | 0 - Disabled                                                                                               
              |                     | 1 - Enabled                                                                                                
              |                     | Note: See Table 4 for Start/Next Trigger mapping for AWG CH1/CH2                                           
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           24 | BP_START_EN_WE      |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           23 | BP_START_EN         | Enables/Disables  BP events for SRC Sequence Start Trigger                                                 
              |                     | 0 - Disabled                                                                                               
              |                     | 1 - Enabled                                                                                                
              |                     | Note: See Table 4 for Start/Next Trigger mapping for AWG CH1/CH2                                           
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           22 | SEQ_MEM_OVR         | Asserted if the SRC_TONE_SEQ_CTRL.NUM_STEPS value causes the SRC_TONE_SEQ memory pointer to                
              |                     | wrap back to address 0 for an active Tone profile.                                                         
              |                     | Note: The SRC Sequence will continue until the current step number is equal to the NUM_STEPS specified.    
              |                     | This bit will be OR'd with other TRIG Error bits and reported in Global Control.STAT. SRC_SEQ_ERR bit      
              |                     | This is a sticky bit.  Write '1' to this bit location to clear or will be cleared by FW when ARM           
              |                     | transitions from 0 to 1.                                                                                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           21 | STRT_TRIG_ERR       | Assserted when a Start Trigger or SW_STRT_TRG is received while running a SRC sequence and                 
              |                     | expecting a Next Trigger or SW_NXT_TRIG.  This bit will be OR'd with other TRG Error bits and reported in  
              |                     | Global Control.STAT. SRC_SEQ_ERR bit                                                                       
              |                     | This is a sticky bit.  Write '1' to this bit location to clear or will be cleared by FW when ARM           
              |                     | transitions from 0 to 1.                                                                                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           20 | NXT_TRIG_ERR        | Asserted when a Next Trigger or SW_NXT_TRG occurs when expecting a Start Trigger or                        
              |                     | SW_STRT_TRIG.                                                                                              
              |                     | This bit will be OR'd with other TRIG Error bits and reported in Global Control.STAT. SRC_SEQ_ERR bit      
              |                     | This is a sticky bit.  Write '1' to this bit location to clear or will be cleared by FW when ARM           
              |                     | transitions from 0 to 1.                                                                                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           19 | TRIG_WHEN_BUSY      | Asserted when a Start/Next Trigger (or SW_STRT_TRIG/SW_NXT_TRIG) occurs while DPBUSY is                    
              |                     | asserted.                                                                                                  
              |                     | This bit will be OR'd with other TRG Error bits and reported in Global Control.STAT. SRC_SEQ_ERR bit       
              |                     | This is a sticky bit.  Write '1' to this bit location to clear or will be cleared by FW when ARM           
              |                     | transitions from 0 to 1.                                                                                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           18 | TRIG_NOT_ARMED      | Asserted when either a Start/Next trigger (or SW_STRT_TRG/SW_NXT_TRG) is detected when the                 
              |                     | SRC is not ARMED.                                                                                          
              |                     | This bit will be OR'd with other TRG Error bits and reported in Global Control.STAT. SRC_SEQ_ERR bit       
              |                     | This is a sticky bit.  Write '1' to this bit location to clear or will be cleared by FW when ARM           
              |                     | transitions from 0 to 1.                                                                                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           17 | DDS_ASF_CAL_DIS_WE  |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           16 | DDS_ASF_CAL_DIS     | Disable CAL to AD9910 DDS (both DC and AC cal)                                                             
              |                     | NOTE: Enable only after SRC_DDS_ASF CAL memory initialized.                                                
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           15 | SW_NXT_TRIG         | A write to this bit will result in a pulse being sent to instruct the SRC Sequencer to                     
              |                     | initiate the Next Tone in the sequence.                                                                    
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           14 | SW_STRT_TRIG        | A write to this bit will result in a pulse being sent to START a Tone Sequence.  If the ARM                
              |                     | bit is active then, the START pulse will be sent immediately. If the CPU writes to to this bit when the    
              |                     | Tone controller FSM is in the 'Running' state, then the SW_STRT_TRIG will be be ignored.                   
        ------+---------------------+------------------------------------------------------------------------------------------------------------
        11:08 | RUN_ST              | TONE Controller FSM state:                                                                                 
              |                     | 0x0 - IDLE                                                                                                 
              |                     | 0x1- CFRx                                                                                                  
              |                     | 0x2- CFRx_NXT                                                                                              
              |                     | 0x3 - CFRX_WT                                                                                              
              |                     | 0x4 - SEQ_STRT                                                                                             
              |                     | 0x5 - PROF0                                                                                                
              |                     | 0x6 - PROF0_NXT                                                                                            
              |                     | 0x7 - PROF0_WT                                                                                             
              |                     | 0x8 - TRIG_WT                                                                                              
              |                     | 0x9 - SEQ_WT                                                                                               
              |                     | 0xA - TERM                                                                                                 
              |                     | 0xB - TERM_WT                                                                                              
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           07 | ARM_WE              |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           06 | ARM                 | 0 - Not ARMED for either Single Tone or Tone sequence                                                      
              |                     | 1 -  ARMED                                                                                                 
              |                     | SW write ARM=1 at same time as TONE_EN=1. A tone sequence may not be Triggered unless ARM is set.          
              |                     | FW will clear ARM once the final Trigger is recognized.                                                    
              |                     | (NOTE: SW may Re-ARM sequencer at any pont during a Sequence and FW must detect, re-evaluate Sequence      
              |                     | Start AddressandNumber of Steps, and initiate new sequence). The transition of ARM from 0 to 1 will clear  
              |                     | the following SRC_CSR status bits: DDS_FREQ_OVR, DDS_ASF_CAL_UNF_OVR,SEQ_MEM_OVR, STRT_TRIG_ERR,           
              |                     | NXT_TRIG_ERR, TRIG_WHEN_BUSY, TRIG_NOT_ARMED.                                                              
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           05 | TONE_EN_WE          |                                                                                                            
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           04 | TONE_EN             | Tone Sequence Enable                                                                                       
              |                     | 0 - Tone Sequencer is put in IDLE state.  DDS is configured with                                           
              |                     | SRC_TONE_TERM_PROF* (termination profile) value.                                                           
              |                     | 1 - Single/Multi Tone Sequence is enabled. When written to '1', the SRC_SEQ                                
              |                     | will configure the AD9910 DDS with the first Profile value                                                 
              |                     | (CFRx/FTW/POW/ASF)                                                                                         
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           01 | SEQ_BUSY            | This status bit will be asserted when TONE_EN==1 and ARM==1 and will remain asserted until                 
              |                     | ARM==0.                                                                                                    
              |                     | (Note: ARM may be deasserted by SW or by FW when the NUM_STEPS in a Tone Sequence have been completed)     
        ------+---------------------+------------------------------------------------------------------------------------------------------------
           00 | DPBUSY              | Asserted when the DDS CFRx or Prof0 register(s) being  written to the AD9910 (SPI Interface). The          
              |                     | CFRx registers updates are done immediately after SRC_CSR_TONE_EN is asserted.  Prof0 updates are done     
              |                     | after an ARM/Re-ARM condition is detected, or (if ARM remains asserted) after a START/NEXT trigger event.  
              |                     | When SRC_CSR_TONE_EN becomes deasserted,  the DDS Prof0 will be updated with the Termination Prof0 value   
              |                     | (SRC_TONE_TERM_PROF0_H/L)                                                                                  
              |                     | This is also bit is also duplicated in the STAT_SRC_SPI_BUSY bit.                                          
        ------+---------------------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SRC_DAC_STIME']='''

    0x0710:    SRC_DAC_STIME - SRC DAC Settling time


        ------+-------+----------------------------------------------------
          Bit | Name  | Description                                        
        ------+-------+----------------------------------------------------
        11:00 | VAL   | DAC settling time in. Maximum setting time is 41us 
        ------+-------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_DDS_ASF_CAL']='''

    0x0630:    SRC_DDS_ASF_CAL - Table of Gain and offset entries to be applied to DDS

        This register provides a SRC DDS ASF calibration hydrant. This is a 8 deep hydrant that is written with the offset  and amp; gain values for the DDS.
        The SRC_DDS_ASF_CAL_P register is the address pointer for this hydrant.
        Address 0-7 are for first-order DC CAL. For the fixed-point arithmetic, uncalibrated current samples are in Q0.13 format (0 integer and 13
        fractional bits) and the calibrated current sample is also in Q0.13 format.  These sample values are assumed to be normalized values less than
        1 in magnitude and with an LSB value of 2^-13.  The DC offset is in signed Q0.13 format (bit 14 is sign bit) and DC gain is in unsigned Q1.13
        format (1 integer bit and 13 fractional bits).  The Q1.13 format first-order coefficient is assumed to represent positive numbers less than 2
        and with an LSB value of 2^-13.
        The first-order DC calibration polynomial is as follows, where The SRC_REL.RNG_SEL value specifies the Range index.
        Calibrated = (SRC_DDS_ASF_CAL[OFFSET] + SRC_DDS_ASF_CAL[GAIN] * SRC_TONE_SEQ[ASF])
        LSB for DC Gain =2V/(2^14-1)= 122.07776353537e-6
        LSB for DC Offset = 74.2646 (as defined in PPS Table 2: DDS DAC Parameters)
        Address 7: 14-bit DC Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=Disconnect)
        Address 6: 14-bit DC Offset for DDS ASF  values.  Data format: signed                (Range=Disconnect)
        Address 5: 14-bit DC Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=Bypass)
        Address 4: 14-bit DC Offset for DDS ASF  values.  Data format: signed                (Range=Bypass)
        Address 3: 14-bit DC Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=6dB)
        Address 2: 14-bit DC Offset for DDS ASF  values.  Data format: signed                (Range=6dB)
        Address 1: 14-bit DC Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=20dB)
        Address 0: 14-bit DC Offset for DDS ASF  values.  Data format: signed                (Range=20dB)

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        17:00 | DATA  | SRC_DDS ASF calibration value hydrant (organized as 
              |       | shown above)                                        
              |       | 0-7: DC CAL gainandoffset                           
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_DDS_ASF_CAL_P']='''

    0x0634:    SRC_DDS_ASF_CAL_P - Addresss location for SRC_DDS_ASF_CAL

        Address pointer for the SRC_VCM_CAL_OFFSET hydrant

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        04:00 | ADR   | Address pointer for the SRC_DDS_ASF_CAL hydrant                                                   
              |       | ADR value of 0x8-0xF is unused. Address pointer increments by 1 after each read/write (modulo-32) 
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_REL']='''

    0x0800:    SRC_REL - AWG Relay Control

        This resource-based, per-channel register controls the AWG relays.

        ------+--------------+-----------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                   
        ------+--------------+-----------------------------------------------------------------------------------------------
           31 | RNG_SEL_BUSY | Busy bit while transitioning from one range to another, which deasserted after the            
              |              | range transition completes and the REL_2_STIME interval has elapsed.                          
        ------+--------------+-----------------------------------------------------------------------------------------------
           02 | RNG_SEL_WE   |                                                                                               
        ------+--------------+-----------------------------------------------------------------------------------------------
        01:00 | RNG_SEL      | Selects the AWG attenuation path                                                              
              |              | 00: select 20dB pad path (only left/right switches of the 20dB pad path are close)            
              |              | 01: select 6dB pad path (only left/right switches of the 6dB pad path are close)              
              |              | 10: select bypass/no attenuation path (only left/right switches of the bypass path are close) 
              |              | 11: disconnect (all switches are open). This is for DEBUG only.                               
        ------+--------------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_ASF_COR']='''

    0x062C:    SRC_TONE_ASF_COR - Last Cal corrected value of ASF written to AD9910 DDS

        LSB = 20mA/(2^14-1) = 1.2207776353537uA

        ------+---------+-------------------------------------------------------------------------
          Bit | Name    | Description                                                             
        ------+---------+-------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation             
              |         | occurred during calibration. Cleared to 0 if no saturation occurred.    
              |         | This bit is *not* sticky. SRC_CSR _DDS_ASF_CAL_UNF_OVF  is a sticky bit 
              |         | that will indicate if this bit is ever set.                             
        ------+---------+-------------------------------------------------------------------------
           30 | COR_DIS | The corrected value was done with cal disabled.                         
        ------+---------+-------------------------------------------------------------------------
        29:28 | CAL_RNG | Range used for corrected value if COR_DIS=0.  (same value as            
              |         | SRC_REL_RNG_SEL).  A value of 2'b11 on RNG_SEL will be handled the same 
              |         | as 2'b00.                                                               
        ------+---------+-------------------------------------------------------------------------
        13:00 | VAL     | 14-bit, unsigned straight binary calibration-corrected version of       
              |         | the active ASF value in to the AD9910 DDS Profile 0 register.  The      
              |         | uncorrected ASF value will be displayed if COR_DIS==1.                  
        ------+---------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_CUR_PROF0_H']='''

    0x0620:    SRC_TONE_CUR_PROF0_H - Last ASF  and amp; POW values written to AD9910 DDS Profile 0

        The value of the active profile (Profile 0) in the AD9910 DDS.  Data shifted to the AD9910 remains in a IO buffer until and IO_UPDATE
        recognized.  Upon receiving the IO_UPDATE,  the AD9910 transfers all data in the IO buffer to the Acitive register(s).

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        29:16 | ASF   | Provides the uncalibrated value of active Amplitude Scale Factor (ASF) that was written to 
              |       | the AD9910 DDS.                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
        15:00 | POW   | Provides the active Phase Offset Word (POW) that was written to the AD9910 DDS.            
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_CUR_PROF0_L']='''

    0x061C:    SRC_TONE_CUR_PROF0_L - Last FTW written to AD9910 DDS Profile 0

        The value of the active profile (Profile 0) in the AD9910 DDS.  Data shifted to the AD9910 remains in a IO buffer until and IO_UPDATE
        recognized.  Upon receiving the IO_UPDATE,  the AD9910 transfers all data in the IO buffer to the Acitive register(s).

        ------+-------+----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                      
        ------+-------+----------------------------------------------------------------------------------
        31:00 | FTW   | Provides the value of the active  Frequency Tuning Word (FTW) in the AD9910 DDS. 
        ------+-------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_SEQ']='''

    0x0618:    SRC_TONE_SEQ - List of DDS Profile settings (FTW, POW, ASF)

        A Profile list for Tone sequence operation.  This is a 1024 deep hydrant that provides a list of 512 AD9910 profiles for use in tone step
        sequence operation.  The hydrant memory is organized as shown:
        Address 0 : Step 0   [31:0] Frequency Tuning Word (FTW)
        Address 1 : Step 0  {[31:30] - Unused (always 0's),
        [29:16] - Amplitude Scaling Factor (ASF)
        [15:0] - Phase Offset word (POW)}
        Address 2 : Step 1   [31:0] Frequency Tuning Word (FTW)
        Address 3 : Step 1  {[31:30] - Unused (always 0's),
        [29:16] - Amplitude Scaling Factor (ASF)
        [15:0] - Phase Offset word (POW)}
        ........
        Address 1022 : Step 511  [31:0] Frequency Tuning Word (FTW)
        Address 1023 : Step 511  {[31:30] - Unused (always 0's),
        [29:16] - Amplitude Scaling Factor (ASF)
        [15:0] - Phase Offset word (POW)
        FTW LSB = 2^30/2^32 = 0.25Hz (no change)
        ASF = 74.2646 (as defined in PPS Table 2: DDS DAC Parameters)
        POW = (2*PI)/2^16 = 95.877 uRad

        ------+-------+---------------------------------------------------
          Bit | Name  | Description                                       
        ------+-------+---------------------------------------------------
        31:00 | DATA  | Profile values for Multi-tone sequence. Organized 
              |       | as shown above.                                   
        ------+-------+--------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_SEQ_CTRL']='''

    0x0610:    SRC_TONE_SEQ_CTRL - Sequence Control : Provides Start Address and Number of

        For Tone Sequence: specifies the starting Profile address and number of Steps.

        ------+-----------------+------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                          
        ------+-----------------+------------------------------------------------------------------------------------------------------
        31:22 | STEP_NUM_IN_SEQ | During an active tone sequence, this field displays the current active step number                   
              |                 | in the Tone Sequence.  When the Sequence has completed (TONE_EN==0), this field will display last    
              |                 | step number comleted in the sequence. This field will be cleared when ARM is re-asserted to begin a  
              |                 | new sequence or if TONE_EN goes from an inactive, to active state.                                   
        ------+-----------------+------------------------------------------------------------------------------------------------------
           21 | NUM_STEPS_WE    |                                                                                                      
        ------+-----------------+------------------------------------------------------------------------------------------------------
        20:12 | NUM_STEPS       | Specifies number of Tone steps.                                                                      
              |                 | A value of 0 = 512 steps. If the number of steps exceeds the upper memory boundary, the address      
              |                 | pointer for the next profile will wrap to 0 and continue to increment until all steps have been run. 
              |                 | This value may be updated by SW at any time during a Tone Sequence operation. This value will be     
              |                 | cached whenever a new ARM is detected.                                                               
        ------+-----------------+------------------------------------------------------------------------------------------------------
           09 | STRT_ADDR_WE    |                                                                                                      
        ------+-----------------+------------------------------------------------------------------------------------------------------
        08:00 | STRT_ADDR       | Starting address in SRC_TONE_SEQ memory of first Tone Profile (0-511)                                
              |                 | During a Tone Sequence,  if NUM_STEPS causes the SRC_TONE_SEQ memory pointer to wrap back to address 
              |                 | 0, the SRC_CSR.SEQ_MEM_OVER bit will be set. The SRC Sequence will continue until the                
              |                 | STEP_NUM_IN_SEQ is equal to the NUM_STEPS specified.                                                 
              |                 | This value may be updated by SW at any time during a Tone Sequence operation. This value will be     
              |                 | cached whenever a new ARM is detected.                                                               
        ------+-----------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_SEQ_P']='''

    0x0614:    SRC_TONE_SEQ_P - Address Location for SRC_TONE_SEQ

        Address pointer for SRC_TONE_SEQ hydrant.

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        09:00 | ADDR  | Address pointer SRC_TONE_SEQ hydrant.                                                            
              |       | Address of the next read or write operation using the associated SRC_TONE_SEQ hydrant.           
              |       | Successive reads or writes of this register increment the ADDR field. Address pointer increments 
              |       | by 1 after each read/write.                                                                      
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_TERM_PROF0_H']='''

    0x0628:    SRC_TONE_TERM_PROF0_H - POW/ASF values written to AD9910 DDS upon termination of

        This is the high DW of profile written to AD9910 when SRC_CSR_TONE_EN deasserted. See SRC_TONE_SEQ register for
        LSB definitions.

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        29:16 | ASF   | Provides the terminating Amplitude Scaling Factor (ASF) to be written to the AD9910 DDS.         
              |       | When terminating a Tone Sequence (writing SRC_CSR.TONE_EN=0),  the SRC Sequencer will write the  
              |       | DDS Profile 0 register with a FTW/POW/ASF to ensure the DDS output is outputting a 'safe' value. 
              |       | Note: The ASF value written to the DDS will be calibrated with the values in the SRC_DDS_ASF_CAL 
              |       | based on SRC_REL.RNG_SEL value                                                                   
        ------+-------+--------------------------------------------------------------------------------------------------
        15:00 | POW   | Provides the terminating Phase Offset Word (POW) to be written to the AD9910 DDS.  When          
              |       | terminating a Tone Sequence (writing SRC_CSR.TONE_EN=0),  the SRC Sequencer will write the DDS   
              |       | Profile 0 register with a FTW/POW/ASF to ensure the DDS output is outputting a 'safe' value.     
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_TONE_TERM_PROF0_L']='''

    0x0624:    SRC_TONE_TERM_PROF0_L - FTW value written to AD9910 DDS upon termination of

        This is the low DW of the profile written to the AD9910 when SRC_CSR_TONE_EN.  See SRC_TONE_SEQ register for
        LSB definitions.

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        31:00 | FTW   | Provides the terminating Frequency Tuning Word (FTW) to be written to the AD9910 DDS.            
              |       | When terminating a Tone Sequence (writing SRC_CSR.TONE_EN=0),  the SRC Sequencer will write the  
              |       | DDS Profile 0 register with a FTW/POW/ASF to ensure the DDS output is outputting a 'safe' value. 
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VCM_CAL']='''

    0x0730:    SRC_VCM_CAL - Table for SRC Common Mode DC

        This register provides a SRC Common Mode DAC calibration hydrant.  This is a 6 deep (2 Entries x 3 AD9910 DDS Attenuation Ranges) hydrant that
        is written with the offset  and amp; gain values for the Vcm voltage reference programmed into the SRC_VCM_DAC_REF register(s).
        The calibration polynomial is as follows:
        calibrated = SRC_VCM_CAL [OFFSET] + SRC_VCM_CAL [GAIN] * SRC_VCM_DAC_REF).
        Address 7: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15 (Range=Disconnect)
        Address 6: 16-bit Offset for Vcm DAC values.  Data format: signed                    (Range=Disconnect)
        Address 5: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15 (Range=Bypass)
        Address 4: 16-bit Offset for Vcm DAC values.  Data format: signed                    (Range=Bypass)
        Address 3: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (Range=6dB)
        Address 2: 16-bit Offset for Vcm DAC values.  Data format: signed                    (Range=6dB)
        Address 1: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (Range=20dB)
        Address 0: 16-bit Offset for Vcm DAC vaues.  Data format: signed                     (Range=20dB)
        The SRC_VCM_CAL_P register is the address pointer for this hydrant.
        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16-1) = 125e-6V

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        15:00 | DATA  | SRC VCM DAC calibration value hydrant (organized 
              |       | as shown above)                                  
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VCM_CAL_P']='''

    0x0734:    SRC_VCM_CAL_P - Address pointer to index SRC_VCM_CAL

        Address pointer for the SRC_VCM_CAL hydrant

        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        02:00 | ADR   | Address pointer for the SRC_VCM_CAL_OFFSET hydrant                
              |       | Address pointer increments by 1 after each read/write - Modulo 8. 
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VCM_DAC_COR']='''

    0x0738:    SRC_VCM_DAC_COR - CAL Corrected version of SRC_VCM_DAC

        Contains the calibration corrected value of the SRC_VCM_DAC. Note that calibration uses the gain and offset values in the calibration registers
        (SRC_VCM_CAL_GAIN/OFFSET).
        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16-1) = 125e-6V

        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred           
              |         | during calibration. Cleared to 0 if no saturation occurred. Sets corresponding 
              |         | sticky bit in CAL_CSR                                                          
        ------+---------+--------------------------------------------------------------------------------
           30 | COR_DIS | The corrected value was done with cal disabled, i.e. same value as REF         
        ------+---------+--------------------------------------------------------------------------------
           29 | CAL_REF | Reference selection used in correction                                         
              |         | 0: REF2                                                                        
              |         | 1: REF1                                                                        
        ------+---------+--------------------------------------------------------------------------------
        25:24 | CAL_RNG | Range used for corrected value if COR_DIS=0.  (same value as                   
              |         | SRC_REL_RNG_SEL).                                                              
        ------+---------+--------------------------------------------------------------------------------
        15:00 | VAL     | This field always contains the version of the value written to the device      
              |         | after a write to the SRC_VCM_DAC register. It is the calibrated value if the   
              |         | CM_DAC_CAL_INH is 0 or the same as the SRC_VCM_DAC_REF if the SRC_CSR register 
              |         | CM_DAC_CAL_INH bit is 1.                                                       
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VCM_DAC_REF1']='''

    0x0704:    SRC_VCM_DAC_REF1 - Common Mode DAC ref drive voltage

        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16-1) = 125e-6V

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC force voltage value. A write to this            
              |       | register will initiate programming of the associated       
              |       | SRC_VCM DAC if VCM_CON field of VCM_CONNECT register is    
              |       | set to connect internal DAC to VCM for that AWG channel.   
              |       | The CAL_CSR register SBUSY bit is asserted from when this  
              |       | register is written and deasserted when the settling time  
              |       | for the DAC has elapsed (SRC_DAC_STIME).                   
              |       | Note that writing this register initiates a SPI            
              |       | transaction with the DAC device (AD5763) if VCM_CON field  
              |       | of VCM_CONNECT register is set to connect internal DAC to  
              |       | VCM for that AWG channel.  While the SPI transaction is in 
              |       | progress, back pressure on the segbus interface will stall 
              |       | any read or write accesses to registers on the DAC         
              |       | Calibration page until the SPI transaction is complete.    
              |       | Any stalled read or write accesses will complete           
              |       | successful following the SPI transaction. Note that if a   
              |       | multi-resource write of both SRC_VCM_DAC_REF registers is  
              |       | performed this will result in both SPI transactions        
              |       | occurring in parallel, as the SRC_VCM DAC and SRC_VOS DAC  
              |       | share are in the same AD5763 package and share a SPI bus.  
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SRC_VCM_DAC_REF2']='''

    0x0708:    SRC_VCM_DAC_REF2 - Common Mode DAC ref zero voltage

        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16-1) = 125e-6V

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC zero voltage value. Connection of this          
              |       | register will initiate programming of the associated       
              |       | SRC_VCM _DAC if VCM_CON field of register VCM_CONNECT is   
              |       | set to connect GND to VCM for that AWG channel.  The       
              |       | CAL_CSR register SBUSY bit is asserted from when this      
              |       | register is written and deasserted when the settling time  
              |       | for the DAC has elapsed (SRC_DAC_STIME).                   
              |       | Note that writing this register initiates a SPI            
              |       | transaction with the DAC device (AD5763) if VCM_CON field  
              |       | of register VCM_CONNECT is set to connect GND to VCM for   
              |       | that AWG channel.  While the SPI transaction is in         
              |       | progress, back pressure on the segbus interface will stall 
              |       | any read or write accesses to registers on the DAC         
              |       | Calibration page until the SPI transaction is complete.    
              |       | Any stalled read or write accesses will complete           
              |       | successful following the SPI transaction. Note that if a   
              |       | multi-resource write of both SRC_VCM_DAC_REF registers is  
              |       | performed this will result in both SPI transactions        
              |       | occurring in parallel, as the SRC_VCM DAC and SRC_VOS DAC  
              |       | share are in the same AD5763 package and share a SPI bus.  
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SRC_VOS_CAL']='''

    0x0740:    SRC_VOS_CAL - Table for SRC Offset DC Calibration

        This register provides a SRC Offset DAC calibration hydrant.  This is a 6 deep (2 Entries x 3 AD9910 DDS Attenuation Ranges) hydrant that is
        written with the offset  and amp; gain values for the Voffset voltage reference programmed into the SRC_VOS_DAC_REF register(s). Note the raw offset DAC
        reference value written to SRC_VOS_DAC_REF register will be negated in F/W before applying gain and offset.
        The calibration polynomial is as follows:
        calibrated = SRC_VOS_CAL [OFFSET] + SRC_VOS_CAL [GAIN] * SRC_VOS_DAC_REF).
        Address 7: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (Range=Disconnect)
        Address 6: 16-bit Offset for Vcm DAC values.  Data format: signed         (Range=Disconnect)
        Address 5: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (Range=Bypass)
        Address 4: 16-bit Offset for Vcm DAC values.  Data format: signed         (Range=Bypass)
        Address 3: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (Range=6dB)
        Address 2: 16-bit Offset for Vcm DAC values.  Data format: signed                    (Range=6dB)
        Address 1: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15      (Range=20dB)
        Address 0: 16-bit Offset for Vcm DAC vaues.  Data format: signed                     (Range=20dB)
        The SRC_VOS_CAL_P register is the address pointer for this hydrant.
        Fullscale of DAC for offset is +/- 4.096V: LSB= 8.192/2^16/3.932917427 = 75.8425e-6uV
        Maximum gain value = 2.0, LSB = 2.0 / 2^16  = 30.52e-6

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | DATA  | SRC VOS DAC calibration value hydrant 
              |       | (organized as shown above)            
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VOS_CAL_P']='''

    0x073C:    SRC_VOS_CAL_P - Address pointer to index SRC_VOS_CAL

        Address pointer for the SRC_VOS_CAL_OFFSET hydrant

        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        02:00 | ADR   | Address pointer for the SRC_VOS_CAL hydrant                       
              |       | Address pointer increments by 1 after each read/write - Modulo 8. 
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VOS_DAC_COR']='''

    0x0744:    SRC_VOS_DAC_COR - CAL Corrected version of SRC_VOS_DAC

        Contains the calibration corrected value of the SRC_VOS_DAC. Note that calibration uses the gain and offset values in the calibration registers
        (SRC_VOS_CAL_GAIN/OFFSET). Note the raw offset DAC reference value written to SRC_VOS_DAC_REF register will be negated in F/W before applying
        gain and offset.
        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / 2^16/3.9329174274431 = 125e-6V/3.9329174274431=75.8425uV

        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | UNF_OVF | Set to a 1 to indicate that positive or negative saturation occurred           
              |         | during calibration. Cleared to 0 if no saturation occurred. Sets corresponding 
              |         | sticky bit in CAL_CSR                                                          
        ------+---------+--------------------------------------------------------------------------------
           30 | COR_DIS | The corrected value was done with cal disabled, i.e. same value as REF         
        ------+---------+--------------------------------------------------------------------------------
        25:24 | CAL_RNG | Range used for corrected value if COR_DIS=0.  (same value as                   
              |         | SRC_REL_RNG_SEL).                                                              
        ------+---------+--------------------------------------------------------------------------------
        15:00 | VAL     | This field always contains the version of the value written to the device      
              |         | after a write to the SRC_VCM_DAC register. It is the calibrated value if the   
              |         | CM_DAC_CAL_INH is 0 or the same as the SRC_VCM_DAC_REF if the SRC_CSR register 
              |         | CM_DAC_CAL_INH bit is 1.                                                       
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SRC_VOS_DAC_REF']='''

    0x070C:    SRC_VOS_DAC_REF - SRC Offset DAC ref voltage

        Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16)/3.9329174274431  = 125e-6V/3.9329174274431=75.8425uV. Note the raw offset DAC reference
        value written to SRC_VOS_DAC_REF register will be negated in F/W before applying gain and offset.

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | VAL   | 16-bit DAC force voltage value. A write to this            
              |       | register will initiate programming of the associated       
              |       | SRC_VOS DAC.  The CAL_CSR register SBUSY bit is asserted   
              |       | from when this register is written and deasserted when the 
              |       | settling time for the DAC has elapsed (SRC_DAC_STIME).     
              |       | Note that writing this register initiates a SPI            
              |       | transaction with the DAC device (AD5763).  While the SPI   
              |       | transaction is in progress, back pressure on the segbus    
              |       | interface will stall any read or write accesses to         
              |       | registers on the DAC Calibration page until the SPI        
              |       | transaction is complete.  Any stalled read or write        
              |       | accesses will complete successful following the SPI        
              |       | transaction. Note that if a multi-resource write of both   
              |       | SRC_VCM_DAC_REF registers is performed this will result in 
              |       | both SPI transactions occurring in parallel, as the        
              |       | SRC_VCM DAC and SRC_VOS DAC's are in the same (AD5763)     
              |       | package and share a SPI bus.                               
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['STAT']='''

    0x0100:    STAT - Global status


        ------+------------------+------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                    
        ------+------------------+------------------------------------------------------------------------------------------------
           31 | SRC_BUSY         | This status bit will be asserted when TONE_EN==1 and ARM==1 and will remain asserted           
              |                  | until ARM==0 or TONE_EN is deasserted.  (Note: ARM may be deasserted by SW or by FW when the   
              |                  | NUM_STEPS in a Tone Sequence have been completed)                                              
              |                  | This bit is bit-wise OR of  SRC_CSR_SEQ_BUSY for both AWG channels                             
        ------+------------------+------------------------------------------------------------------------------------------------
           30 | SRC_SPI_BUSY     | Asserted when SRC Sequencer is actively shifting CFRx/Profile data to the AD9910               
              |                  | DDS.  Assertion of a Start/Next trigger while this bit is set will result in                   
              |                  | SRC_CSR.TRG_WHEN_BUSY being set (ored term for SRC_SEQ_ERR below).  This bit is a duplicate of 
              |                  | SRC_CSR_ DPBUSY.                                                                               
        ------+------------------+------------------------------------------------------------------------------------------------
           29 | SRC_SEQ_ERR      | Asserted when the following SRC_CSR register bits are set.  Must write a '1' to the            
              |                  | corresponding bit in SRC_CSR to clear.                                                         
              |                  | (STRT_TRG_ERR, NXT_TRG_ERR, TRG_WHEN_BUSY, TRG_NOT_ARMED or DDS_FREQ_OVR)                      
        ------+------------------+------------------------------------------------------------------------------------------------
           28 | DUT_CON_BUSY     | Asserted high when  SRC_REL.RNG_SEL_BUSY or DIG_REL.BUSY or DUT_CONNECT.BUSY or                
              |                  | VCM_CONNECT.BUSY or CAL_REL.BUSY is set.                                                       
        ------+------------------+------------------------------------------------------------------------------------------------
           27 | DDS_ASF_UNF_OVF  | Asserted when SRC_CSR is set                                                                   
              |                  | Control bits - DDS_ASF_UNF_OVF                                                                 
              |                  | This bit is a bit-wise OR of SRC_CSR_ DDS_ASF_CAL_UNF_OVF for both AWG channels.               
        ------+------------------+------------------------------------------------------------------------------------------------
           26 | CAL_UNF_OVF      | Asserted high when either CAL_CSR.DIG_VCM_DAC_COR_UNF_OVF or                                   
              |                  | SRC_VOS_DAC_COR_UNF_OVF  or SRC_VCM_DAC_COR_UNF_OVF or DIG_ADC_COR_UNF_OVF is set.             
        ------+------------------+------------------------------------------------------------------------------------------------
           25 | DIG_CAL_DAC_BUSY | Asserted high when DIG_VCM_DAC_REF DACs are being updated.                                     
        ------+------------------+------------------------------------------------------------------------------------------------
           24 | SRC_CAL_DAC_BUSY | Asserted when SRC_VOS/VCM_DAC_REF DACs are being updated.                                      
        ------+------------------+------------------------------------------------------------------------------------------------
           23 | LOCK_LS_ERR      | 1-ADC LS PLL internal to FPGA not locked                                                       
        ------+------------------+------------------------------------------------------------------------------------------------
           22 | LOCK_HS_ERR      | 1-ADC HS PLL internal to FPGA not locked                                                       
        ------+------------------+------------------------------------------------------------------------------------------------
           21 | OVR1             | 1-Overrange occurred on CH1 (sticky, during or outside of a capture)                           
              |                  | Cleared with register DSP_CSR                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------
           20 | OVR0             | 1-Overrange occurred on CH0 (sticky, during or outside of a capture)                           
              |                  | Cleared with register DSP_CSR. Ununsed in PRISM.                                               
        ------+------------------+------------------------------------------------------------------------------------------------
           19 | MEM_OU           | 1-Memory Domain FIFO has an Overflow or Underflow                                              
              |                  | Cleared with register MEM_CSR. Ununsed in PRISM.                                               
        ------+------------------+------------------------------------------------------------------------------------------------
           18 | BIST_ER          | 1-BIST turned on while CPU or Digitization in progress (sticky) Cleared with register          
              |                  | MEM_CSR                                                                                        
        ------+------------------+------------------------------------------------------------------------------------------------
           17 | CPU_ERR          | 1-rd or wr to DDR3 from CPU path while Digitization or BIST in progress (sticky)               
              |                  | Cleared with register MEM_CSR                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------
           16 | LOCK_ERR         | 1-CLK100 MMCM internal to FPGA not locked                                                      
        ------+------------------+------------------------------------------------------------------------------------------------
           11 | CPUEMPTY_N       | 1-A fifo in the CPU read/write logic has data in it                                            
        ------+------------------+------------------------------------------------------------------------------------------------
           10 | UTPEMPTY_N       | 1-A fifo in the UTP domain (either ch) has data in it.                                         
        ------+------------------+------------------------------------------------------------------------------------------------
           09 | STRT1            | 1-A Capture has started (armed and start trig) on CH1 (sticky, reset by software only)         
              |                  | Cleared with register DSP_CSR                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------
           08 | STRT0            | 1-A Capture has started (armed and start trig) on CH0 (sticky, reset by software only)         
              |                  | Cleared with register DSP_CSR                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------
        07:06 | DSP1_CUR         | Current Status of the Digitization CH1                                                         
              |                  | 0-IDLE,  1-ARM (waiting for start),  2-RUN,                                                    
              |                  | 3-RunWait (waiting for all data to be sent to DDR3, last loop only)                            
        ------+------------------+------------------------------------------------------------------------------------------------
        05:04 | DSP0_CUR         | Current Status of the Digitization CH0                                                         
              |                  | 0-IDLE,  1-ARM (waiting for start),  2-RUN ,                                                   
              |                  | 3-RunWait (waiting for all data to be sent to DDR3, last loop only)                            
        ------+------------------+------------------------------------------------------------------------------------------------
           03 | DDR_BUSY         | 1- DDR Training Not complete or PLL Not Locked                                                 
        ------+------------------+------------------------------------------------------------------------------------------------
           02 | BIST_BUSY        | 1-DDR Bist has been started and has not finished yet                                           
        ------+------------------+------------------------------------------------------------------------------------------------
           01 | REL_BUSY         | 1-Relay Page 3 has an overall busy status. Ununsed in PRISM.                                   
        ------+------------------+------------------------------------------------------------------------------------------------
           00 | DDS_BUSY         | 1-DDS Page 2 has an overall busy status                                                        
        ------+------------------+------------------------------------------------------------------------------------------------ 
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
registry['help']['reg']['SW_DEL']='''

    0x0218:    SW_DEL - DDS SW Delay Value

        Contains the DDS SW post last write Busy Delay prior to releasing DDS Busy.  Logically or'ed with DDS_DEL.
        This regiser is only valid on Seg1 MBDIG FPGA

        ------+--------+---------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                             
        ------+--------+---------------------------------------------------------------------------------------------------------
           15 | VAL_WE |                                                                                                         
        ------+--------+---------------------------------------------------------------------------------------------------------
        14:00 | VAL    | Value of busy delay post write to DDSSW (in uS).  Creating a range of 0uS to 32.767mS.   The value is a 
              |        | minimum delay accurate to the number programmed up to 1uS more than the number programmed.              
        ------+--------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_MEM_STIME']='''

    0x081C:    SW_MEM_STIME - MEM switch settling time

        ADGM1004 MEM switch settling timer value select. All controls using ADGM1004 are shown in Figure 17.
        Software does not set this value - it allows DCV to evaluate different settling times or use longer times when calibrating, but a valid default
        will be set for SW use.

        ------+-------+----------------------------------------------------------------------
          Bit | Name  | Description                                                          
        ------+-------+----------------------------------------------------------------------
        14:00 | VAL   | Settling timer countdown value, in unit of 10ns (100MHz clock cycle) 
        ------+-------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SYNC']='''

    0x0508:    SYNC - SyncSel and Ena for Arm, Start, Stop,

        Resource selects CH
        This is the SyncBus Selection used on the X-Series and X-Adapted on DiamondX Version of MBDIG (Not Native DiamondX). Not used in MB.

        ------+----------+------------------------------------------
          Bit | Name     | Description                              
        ------+----------+------------------------------------------
           05 | STOP_WE  |                                          
        ------+----------+------------------------------------------
           04 | STOP     | 1-enable sync bus input for stop         
        ------+----------+------------------------------------------
           03 | START_WE |                                          
        ------+----------+------------------------------------------
           02 | START    | 1-enable sync bus input for start (trig) 
        ------+----------+------------------------------------------
           01 | ARM_WE   |                                          
        ------+----------+------------------------------------------
           00 | ARM      | 1-enable sync bus input for arm          
        ------+----------+------------------------------------------ 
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
registry['help']['reg']['THRESHOLD1']='''

    0x0550:    THRESHOLD1 - Envelope Threshold 1

        Threshold 1 for envelope trigger, Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM.

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        31:00 | VAL   | Threshold of filter 1                    
              |       | Programmed as (ADCCode x ADCCode) / 1024 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['THRESHOLD2']='''

    0x0554:    THRESHOLD2 - Envelope Threshold 2

        Threshold 2 for envelope trigger, Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM.

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        31:00 | VAL   | Threshold of filter 2                    
              |       | Programmed as (ADCCode x ADCCode) / 1024 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TRG_ANEG']='''

    0x0578:    TRG_ANEG - Actual Negative Trigger Delay

        Part of MBDIG PAx-AC-Plus
        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        15:00 | ACT   | This the actual Negative tigger delay being used.  User value in TRG_DEL plus all          
              |       | compensations done by FW including power compensation pipeline updates when using envelope 
              |       | trigger.                                                                                   
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_APOS']='''

    0x057C:    TRG_APOS - Actual PositiveTrigger Delay

        Part of MBDIG PAx-AC-Plus
        Resource selects CH

        ------+-------+-----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                       
        ------+-------+-----------------------------------------------------------------------------------
        20:00 | ACT   | This the actual Positive tigger delay being used.  User value in TRG_DEL plus all 
              |       | compensations done by FW including decimation stages.                             
        ------+-------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_DEL']='''

    0x0548:    TRG_DEL - Positive User Trigger Delay

        Resource selects CH (NOT USED IN PAX-AC-Plus, all calculations done by FW.  Register kept for legacy purposes). Not Applicable for PRISM until
        decided to add back to compensate for different stages of decimation.

        ------+--------+----------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                  
        ------+--------+----------------------------------------------------------------------------------------------
           31 | NEG_WE |                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------
        30:21 | NEG    | This is a legacy register that is not used in the PaxACPlus FPGA.    The NEG_Delay is        
              |        | automatically calculated by FW. It can be seen in register TRG_ANEG.  Additionally a user    
              |        | negative delay can be added with TRG_NEG.                                                    
        ------+--------+----------------------------------------------------------------------------------------------
           20 | POS_WE |                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------
        19:00 | POS    | This is a legacy register that is not used in the PaxACPlus FPGA.    The POS_Delay is        
              |        | automatically calculated by FW. It can be seen in register TRG_APOS.  Additionally a user    
              |        | negative delay can be added with TRG_POS.  In HBDIG, SW used this register to compensate for 
              |        | decimation stages.                                                                           
        ------+--------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_NEG']='''

    0x0580:    TRG_NEG - Negative User Trigger Delay

        Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM until decided to add back.
        Resource selects CH

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        14:00 | NEG   | This count is a count of DSP clocks between 0 and 4052.  This will delay the data from        
              |       | either ADC path by this number of pipe stages thus creating a negative delay of dsp clocks in 
              |       | relation to the start trigger.                                                                
              |       | Above 4052 may produce undesirable results                                                    
              |       | SLV will multiplex ch0 value on both channels if true.                                        
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_POS']='''

    0x0584:    TRG_POS - Positive User Trigger Delay

        Part of MBDIG PAx-AC-Plus. Not Applicable for PRISM until decided to add back.
        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        19:00 | POS   | This count is a count of DSP Clocks between 0 and 1,035,665 (MBDIG Revision greater than         
              |       | 1.3.22, otherwise 32,765 is the max).  Any start trigger will be delayed by this positive number 
              |       | of dsp clocks prior to passing on notification to the ADCTRG module.                             
              |       | above this threshold may produce undesirable results                                             
              |       | SLV will multiplex ch0 value on both channels if true.                                           
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TUNE_H']='''

    0x0524:    TUNE_H - Tuning Word High Word

        See Description in TUNE_L

        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        15:00 | DATH  | Upper 16-bits of 48-bit definition in TUNE_L 
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TUNE_L']='''

    0x0520:    TUNE_L - Tuning Word Low Word

        Resource selects CH
        The actual converter clock (125 to 250Msps) is the clock frequency used to calculate the tuning word which creates the digital local oscillator
        (LO) used in the DDC section of the DSP fabric.
        F_LO  = the desired digital local oscillator frequency
        AccumulatorSize = 2^48
        ClockRate = actual adc sample clock (125 to 250Msps)
        TuningWord = 48bit integer that sets the increment the phase accumulator will add to itself at the ClockRate
        To calculate the required tuning word, the driver must do the following math using long doubles or long longs to make sure there is no loss in
        precision during intermediate math operations.
        TuningWord = floor( F_LO * AccumulatorSize / ClockRate + 0.5) % AccumulatorSize -- The modulus operator allows F_LO to be greater than half the
        ClockRate and the accumulator will wrap around at each clock cycle as needed.

        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        31:00 | DATL  | Lower 32-bits of the 48-bit DDC Tuning word to be used on the Sine/Cosine Generator.  A 
              |       | write to this register will pulse a reset to this CH DDC and if SLV is on, both DDCs    
              |       | simultaneously.                                                                         
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['UTP_TRIG']='''

    0x0528:    UTP_TRIG - UTP Sync Triggering Count

        Resource selects CH

        ------+--------+-------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
           31 | ENA_WE |                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
           30 | ENA    | 1: Enable CNT for channel specified by RSRC                                                     
              |        | Control bits - 27:0                                                                             
              |        | 0: Use Start triggers without using CNT                                                         
        ------+--------+-------------------------------------------------------------------------------------------------
           28 | CNT_WE |                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        27:00 | CNT    | This is a count between 2 and 268,435,455 (256Meg - 1) DSP Clock cycles.  Note, the count       
              |        | is not in data words, just DSP Clock cycles, so adjustment by software may be required during   
              |        | different DSP modes of operation, real/complex etc.  What is generated is an internal pulse in  
              |        | hardware that will be set for 1 dsp clock period every CNT dsp clocks.  This pulse is then used 
              |        | to delay/synchronize The Start trigger either from CPU or the sync bus to this internally       
              |        | generated pulse.                                                                                
              |        | Value of 1 is illegal and can be accomplished by setting ENA to 0.  Value of 0 is illegal.      
        ------+--------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VCM_CONNECT']='''

    0x080C:    VCM_CONNECT - VCM connect/disconnect

        This resource-based, per channel register is used by software to connect or disconnt VCM path on the PRISM instrument. Same as DUT_CONNECT
        register, when the DBG_DUT_CONNECT_1 register is written, the state of the VCM_CONNECT register may become stale/invalid. The UPD_INV bit is set
        with any write to the VCM_CON related switches via the DBG_DUT_CONNECT_1 register. It will be re-set when written to it (RC behavior), which
        will restore all its controlling relays/state to default state as defined by VCM_CONNECT register reset state.
        If a new state is requested when the status shows it is invalid, the connect FSM will follow the normal process of transitioning from the
        previous known state to the requested state, regardless of whether this is a valid or safe state transition. DCV should put relays and switches
        in safe state for transition before requesting mode change.

        ------+------------+-------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                     
        ------+------------+-------------------------------------------------------------------------------------------------
           31 | BUSY       | Asserted high if a connect or disconnect operation is in-progress and has not yet               
              |            | completed. Deasserted low when no connect or disconnect operation is in-progress and the        
              |            | REL_1_STIME interval has elapsed.                                                               
        ------+------------+-------------------------------------------------------------------------------------------------
           30 | UPD_INV    | Write '1' to this bit to restore all DUT_CON related relays/state to the default reset          
              |            | value defined by VCM_CONNECT register.  Read this bit to determine any write to VCM_CON related 
              |            | switches via DBG_DUT_CONNECT_1 register occurred and the current state of this register may be  
              |            | invalid due to writes to the DBG_DUT_CONNECT_1 register.                                        
        ------+------------+-------------------------------------------------------------------------------------------------
           06 | VCM_MUX_WE |                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------
           05 | VCM_MUX    | AWG/DIG are based on resource selection (refer to resource mapping in 2.6).                     
              |            | 0 - connect DUT_VCM_1                                                                           
              |            | 1 - connect DUT_VCM_2                                                                           
        ------+------------+-------------------------------------------------------------------------------------------------
           04 | VCM_ALT_WE |                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------
           03 | VCM_ALT    | AWG/DIG are based on resource selection (refer to resource mapping in 2.6). Note if             
              |            | VCM_CON and VCM_ALT contradict, VCM_ALT wins. When VCM_ALT goes to disconnect state, VCM_CON    
              |            | gets realized. Also, VCM_DAC switch is always closed when connect DUT_VCM to VCM_ALT            
              |            | 0 - disconnect DUT_VCM to ALT (restore to previous connection in VCM_CON)                       
              |            | 1 - connect DUT_VCM to ALT                                                                      
        ------+------------+-------------------------------------------------------------------------------------------------
           02 | VCM_CON_WE |                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------
        01:00 | VCM_CON    | AWG/DIG are based on resource selection (refer to resource mapping in 2.6)                      
              |            | 00 - connect GND to VCM (load DAC_VCM_REF2 to DAC)                                              
              |            | 01 - connect internal DAC to VCM (load DAC_VCM_REF1 to DAC)                                     
              |            | 1X - connect external DUT_VCM to VCM                                                            
              |            | Refer to appendix 7.5 for switches need to be closed for different VCM connection.              
        ------+------------+------------------------------------------------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                  |  Address | Description                                                                      
----------------------+ ---------+----------------------------------------------------------------------------------
ADCHSCSR              |  0x0540  | ADC HS CSR IDELAY Control                                                        
ADCSPI_CSR            |  0x0530  | ADC HR SPI CSR                                                                   
ADCSPI_RD             |  0x0538  | ADC HR SPI Read                                                                  
ADCSPI_RD_DMA         |  0x053c  | ADC HR SPI Read DMA                                                              
ADCSPI_WR             |  0x0534  | ADC HR SPI Write                                                                 
ADCTAP                |  0x0544  | ADC Data Window Tap Control                                                      
ADC_MAX               |  0x0598  | ADC Raw Code Max Value                                                           
CAL_CSR               |  0x0700  | Calibration Control  and amp; Status                                             
CAL_REL               |  0x0818  | Calibration Relay Control                                                        
CPU                   |  0x050c  | Request Arm, Start, Stop, DDC(Sine/Cos Gen                                       
DBG_DIG_CONNECT       |  0x0814  | Direct access to DIG switch register                                             
DBG_DIG_DAC_RD        |  0x072c  | Debug Read dta access for Dual DIG                                               
DBG_DIG_DAC_WR        |  0x0728  | Debug access to Dual DIG (VCM) DAC                                               
DBG_DUT_CONNECT_1     |  0x0810  | Direct access to DUT switch register 1                                           
DBG_DUT_CONNECT_2     |  0x0828  | Direct access to DUT switch register 2                                           
DBG_SRC_DAC_RD        |  0x0718  | Debug Read data access for Dual SRC                                              
DBG_SRC_DAC_WR        |  0x0714  | Debug access to Dual SRC (VCM/VOS) DAC                                           
DBG_SRC_DDS_CFR1      |  0x0604  | SRC DDS Control Function Register 1                                              
DBG_SRC_DDS_CFR2      |  0x0608  | SRC DDS Control Function Register 2                                              
DBG_SRC_DDS_CFR3      |  0x060c  | SRC DDS Control Function Register 3                                              
DBG_SRC_DDS_RDATA_H   |  0x0644  | Debug Read Data [63:32] for AD9910                                               
DBG_SRC_DDS_RDATA_L   |  0x0648  | Debug Read Data [31:0] for AD19910                                               
DBG_SRC_DDS_SIO_CTRL  |  0x0638  | Debug RW control to all AD9910 registers                                         
DBG_SRC_DDS_WDATA_H   |  0x063c  | Debug Write Data [63:32] for AD9910                                              
DBG_SRC_DDS_WDATA_L   |  0x0640  | Debug Write Data [31:0] for AD19910                                              
DDC_DEBUG             |  0x0590  | MBDIG DDC Debug                                                                  
DDR_BIST_CSR          |  0x0414  | Memory BIST Control and Status                                                   
DDR_BIST_DPTH         |  0x0418  | Memory BIST Depth                                                                
DDR_BIST_EADR         |  0x041c  | Memory BIST Error Address                                                        
DDR_BIST_EDAT         |  0x0420  | Memory BIST Error Bits                                                           
DDSCSR                |  0x0200  | DDS CSR                                                                          
DDSDAT0               |  0x0208  | DDS Data0                                                                        
DDSDAT1               |  0x020c  | DDS Data1                                                                        
DDSINST               |  0x0204  | DDS INST                                                                         
DDSSW                 |  0x0210  | DDS switch control                                                               
DDS_DEL               |  0x0214  | DDS Delay Value                                                                  
DIG_ADC_CAL           |  0x0758  | Table for DIG ADC Calibration values                                             
DIG_ADC_CAL_P         |  0x0754  | Address pointer to index DIG_ADC_CAL                                             
DIG_DAC_STIME         |  0x0724  | Digitizer DAC Settling Time                                                      
DIG_REL               |  0x0804  | DIG Relay Control                                                                
DIG_VCM_CAL           |  0x0748  | Table for DIG Common Mode DC                                                     
DIG_VCM_CAL_P         |  0x074c  | Address pointer to index DIG_VCM_CAL                                             
DIG_VCM_DAC_COR       |  0x0750  | CAL Corrected version of DIG_VCM_DAC                                             
DIG_VCM_DAC_REF1      |  0x071c  | Digitizer Common Mode DAC ref drive                                              
DIG_VCM_DAC_REF2      |  0x0720  | Digitizer Common Mode DAC ref zero                                               
DMA_CPUL              |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU              |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR               |  0x0020  | None                                                                             
DSPDAT                |  0x0438  | DSPDAT Read register                                                             
DSPDAT_CSR            |  0x0424  | DSPDAT CSR                                                                       
DSPDAT_ENA            |  0x0430  | DSPDAT Enable                                                                    
DSPDAT_LEN            |  0x0428  | DSPDAT Length of Capture                                                         
DSPDAT_P              |  0x0434  | DSPDAT Address pointer                                                           
DSPDAT_RESEQ          |  0x042c  | DSPDAT Resequencer                                                               
DSP_CSR               |  0x0500  | DSP CSR                                                                          
DSP_DBG               |  0x0504  | DSP Debug                                                                        
DSQ_BASE              |  0x0038  | None                                                                             
DSQ_CTL               |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR              |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM               |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                         
DSQ_MEM_P             |  0x004c  | None                                                                             
DSQ_MFIFO             |  0x0040  | None                                                                             
DSQ_MFIFO_P           |  0x0044  | None                                                                             
DSQ_STAT              |  0x0034  | Status and Error flags                                                           
DUT_CONNECT           |  0x0808  | DUT resource connect/disconnect                                                  
EVDSQ                 |  0x00d0  | Data Sequencer Flag map                                                          
EVENT                 |  0x0594  | Event Bus Setup (DiamondX)                                                       
EVGEN                 |  0x00d8  | Event Generator                                                                  
EVMAP                 |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG                |  0x00e4  | Remote Event Debug                                                               
EVRGEN                |  0x00e0  | Remote Event Generator                                                           
EVTRG_DLY             |  0x00dc  | Event Alignment Delay                                                            
FILT                  |  0x0574  | Pre-DDC FIR Filter Coef Tap Data                                                 
FILT_CSR              |  0x056c  | Pre-DDC FIR Filter CSR                                                           
FILT_P                |  0x0570  | Pre-DDC FIR Filter Coef Tap pointer                                              
FPGA_DIAG             |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV              |  0x00fc  | FPGA Revision                                                                    
GLBLMODE              |  0x052c  | Global Mode Settings                                                             
GPIO                  |  0x007c  | General Purpose IOs                                                              
HBDIG_P2              |  0x0588  | MBDIG PAx-AC-Plus Enable                                                         
I2C_CSR               |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD                |  0x0078  | I2C Read                                                                         
I2C_WR                |  0x0074  | I2C Write                                                                        
ITRG_CSR              |  0x1fd8  | Input triggers control hydrant                                                   
ITRG_CSR_P            |  0x1fdc  | Input trigger pointer                                                            
JTAG_CSR              |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0              |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1              |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR               |  0x0064  | JTAG write                                                                       
LOOP_CNT              |  0x0518  | Number of loops to run                                                           
LOOP_CNT_ACTUAL       |  0x05a0  | Actual Number of loops                                                           
MEMDAT                |  0x0408  | Memory Read or Write Data                                                        
MEMDAT_P              |  0x0404  | Address Location for MEMDAT                                                      
MEM_CSR               |  0x0400  | Memory CSR                                                                       
MEM_DBG               |  0x0410  | Memory Debug                                                                     
NUM_AVG               |  0x051c  | Number of times to UTP Average                                                   
NUM_AVG_ACTUAL        |  0x05a4  | Number of times to UTP Average of current                                        
PWRDAT                |  0x0568  | Power Data                                                                       
PWRDAT_P              |  0x0564  | Power Data Pointer                                                               
PWRHLD                |  0x055c  | Power Data Hold Off ADC Samples                                                  
PWRWIN                |  0x0560  | Power Data Window of ADC Sample                                                  
REL_1_STIME           |  0x0820  | PhotoMOS relay settling time                                                     
REL_2_STIME           |  0x0824  | 2H-14WJ relay settling time                                                      
REL_CHN               |  0x0304  | Channel specific relay connections                                               
REL_CSR               |  0x0300  | Status and Busy                                                                  
REL_DLY               |  0x030c  | Analog Settling Time                                                             
REL_GBL               |  0x0308  | Global relay connections                                                         
RSRC_MSK              |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P            |  0x00f4  | Resource Mask Hydrant pointer                                                    
RSSI                  |  0x0558  | Envelope RSSI                                                                    
RST                   |  0x0104  | Reset Control and Domain Enable                                                  
SBSLV_REV             |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_CTL              |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR             |  0x00e8  | Segbus LFSR test register                                                        
SBUS_LFSRU            |  0x00ec  | Segbus LFSR upper test register                                                  
SBUS_STAT             |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG_DIAG              |  0x0000  | FieldNames: B0, B1, B2, B3                                                       
SEG_LFSR              |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU             |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL             |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU             |  0x000c  | Segment Status (upper 32-bits)                                                   
SLV                   |  0x0108  | Master Slave Control (Determines if CH2 is                                       
SMP_ADR               |  0x0514  | Sample Address (where to store sample in DDR3                                    
SMP_LEN               |  0x0510  | Sample Length                                                                    
SMP_LEN_ACTUAL        |  0x059c  | Actual Captured Sample Length of current loop                                    
SPI_CSR               |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD                |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA            |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR                |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
SRC_CSR               |  0x0600  | SRC CSR                                                                          
SRC_DAC_STIME         |  0x0710  | SRC DAC Settling time                                                            
SRC_DDS_ASF_CAL       |  0x0630  | Table of Gain and offset entries to be applied to DDS                            
SRC_DDS_ASF_CAL_P     |  0x0634  | Addresss location for SRC_DDS_ASF_CAL                                            
SRC_REL               |  0x0800  | AWG Relay Control                                                                
SRC_TONE_ASF_COR      |  0x062c  | Last Cal corrected value of ASF written to AD9910 DDS                            
SRC_TONE_CUR_PROF0_H  |  0x0620  | Last ASF  and amp; POW values written to AD9910 DDS Profile 0                    
SRC_TONE_CUR_PROF0_L  |  0x061c  | Last FTW written to AD9910 DDS Profile 0                                         
SRC_TONE_SEQ          |  0x0618  | List of DDS Profile settings (FTW, POW, ASF)                                     
SRC_TONE_SEQ_CTRL     |  0x0610  | Sequence Control : Provides Start Address and Number of                          
SRC_TONE_SEQ_P        |  0x0614  | Address Location for SRC_TONE_SEQ                                                
SRC_TONE_TERM_PROF0_H |  0x0628  | POW/ASF values written to AD9910 DDS upon termination of                         
SRC_TONE_TERM_PROF0_L |  0x0624  | FTW value written to AD9910 DDS upon termination of                              
SRC_VCM_CAL           |  0x0730  | Table for SRC Common Mode DC                                                     
SRC_VCM_CAL_P         |  0x0734  | Address pointer to index SRC_VCM_CAL                                             
SRC_VCM_DAC_COR       |  0x0738  | CAL Corrected version of SRC_VCM_DAC                                             
SRC_VCM_DAC_REF1      |  0x0704  | Common Mode DAC ref drive voltage                                                
SRC_VCM_DAC_REF2      |  0x0708  | Common Mode DAC ref zero voltage                                                 
SRC_VOS_CAL           |  0x0740  | Table for SRC Offset DC Calibration                                              
SRC_VOS_CAL_P         |  0x073c  | Address pointer to index SRC_VOS_CAL                                             
SRC_VOS_DAC_COR       |  0x0744  | CAL Corrected version of SRC_VOS_DAC                                             
SRC_VOS_DAC_REF       |  0x070c  | SRC Offset DAC ref voltage                                                       
STAT                  |  0x0100  | Global status                                                                    
STP_CSR               |  0x0058  | StatusPoller control/status register                                             
STP_INSTR             |  0x0050  | None                                                                             
STP_INSTR_P           |  0x0054  | None                                                                             
SW_DEL                |  0x0218  | DDS SW Delay Value                                                               
SW_MEM_STIME          |  0x081c  | MEM switch settling time                                                         
SYNC                  |  0x0508  | SyncSel and Ena for Arm, Start, Stop,                                            
TAGDELAY              |  0x0004  | Tag and Delay Accum value                                                        
THRESHOLD1            |  0x0550  | Envelope Threshold 1                                                             
THRESHOLD2            |  0x0554  | Envelope Threshold 2                                                             
TRG_ANEG              |  0x0578  | Actual Negative Trigger Delay                                                    
TRG_APOS              |  0x057c  | Actual PositiveTrigger Delay                                                     
TRG_DEL               |  0x0548  | Positive User Trigger Delay                                                      
TRG_NEG               |  0x0580  | Negative User Trigger Delay                                                      
TRG_POS               |  0x0584  | Positive User Trigger Delay                                                      
TUNE_H                |  0x0524  | Tuning Word High Word                                                            
TUNE_L                |  0x0520  | Tuning Word Low Word                                                             
UTP_TRIG              |  0x0528  | UTP Sync Triggering Count                                                        
VCM_CONNECT           |  0x080c  | VCM connect/disconnect                                                           
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_PRISM/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
