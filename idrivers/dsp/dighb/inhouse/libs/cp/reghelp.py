#!/usr/bin/python3
# Fri Feb 21 19:40:30 2020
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
registry['help']['reg']['ARM_SEL']='''

    0x002C:    ARM_SEL - Arm Trigger SyncBus Selection


        ------+--------+--------------------------------------
          Bit | Name   | Description                          
        ------+--------+--------------------------------------
           15 | CH3_WE |                                      
        ------+--------+--------------------------------------
        14:12 | CH3    | Sync Bus Selection for CH3 Arm  Trig 
        ------+--------+--------------------------------------
           11 | CH2_WE |                                      
        ------+--------+--------------------------------------
        10:08 | CH2    | Sync Bus Selection for CH2 Arm  Trig 
        ------+--------+--------------------------------------
           07 | CH1_WE |                                      
        ------+--------+--------------------------------------
        06:04 | CH1    | Sync Bus Selection for CH1 Arm Trig  
        ------+--------+--------------------------------------
           03 | CH0_WE |                                      
        ------+--------+--------------------------------------
        02:00 | CH0    | Sync Bus Selection for CH0 Arm  Trig 
        ------+--------+-------------------------------------- 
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
registry['help']['reg']['CPU']='''

    0x050C:    CPU - Request Arm, Start, Stop, DDC(Sine/Cos Gen

        Resource selects CH

        ------+-----------------+-------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                     
        ------+-----------------+-------------------------------------------------------------------------------------------------
           07 | MASTER_START_WE |                                                                                                 
        ------+-----------------+-------------------------------------------------------------------------------------------------
           06 | MASTER_START    | Use channel's envelope, cpu or bus trigger or the segment level master start trigger as         
              |                 | specified in CSA_CSR:TRIG_MSTR. Modifying this value will only affect the trigger selection. SW 
              |                 | may change this any time, up to the arm trigger. This does not affect channel synchronization,  
              |                 | only whether a shared trigger vs channel trigger is used.                                       
              |                 | 1 - Use master start trigger                                                                    
              |                 | 0 - Use channel's envelope, cpu or bus trigger                                                  
        ------+-----------------+-------------------------------------------------------------------------------------------------
           05 | START_TRG_WE    |                                                                                                 
        ------+-----------------+-------------------------------------------------------------------------------------------------
           04 | START_TRG       | Choice (MUX) of Envelope start trigger  -or-                                                    
              |                 | CPU and Sync/Event Bus Start trigger                                                            
              |                 | 1-Envelope Start Trigger Enabled,                                                               
              |                 | CPU/Sync/Event Trig Disabled                                                                    
              |                 | 0-Envelope Start Trigger Disabled,                                                              
              |                 | CPU/Sync/Event Trigger Enabled                                                                  
              |                 | Part of HBDig PAx-AC-Plus                                                                       
              |                 | Must set START_TRG to1 prior to Requesting and ARM                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------
           02 | TRG_WE          |                                                                                                 
        ------+-----------------+-------------------------------------------------------------------------------------------------
        01:00 | TRG             | Request a trigger defined by the following                                                      
              |                 | 0- Request an ARM Trigger                                                                       
              |                 | 1- Request a Start Trigger                                                                      
              |                 | 2- Request a Stop Trigger                                                                       
              |                 | A write may not be immediately reflected on reads to the register DSP_CSR field CUR or the      
              |                 | register STAT fields DSPx_CUR                                                                   
        ------+-----------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_CALTBL']='''

    0x061C:    CSA_CALTBL - Calibration table

        This table contains the 5b TAP values for 6 paths to ensure correct alignment between clock domains for the frequency range 125MHz - 400MHz.
        The TAPDLY vs Frequency order is shown in Table 3.
        |ADR                 |ALIGNMENT TARGET             |
        |0x000               |DDCRST                       |
        |0x040               |SYNCTRIG:                    |
        |0x080               |LSRST:                       |
        |0x0C0               |HS1RST:                      |
        |0x100               |HS0RST:                      |
        |0x140               |FIFORST:                     |

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        04:00 | TAPDLY | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['CSA_CALTBL_P']='''

    0x0620:    CSA_CALTBL_P - Calibration table address pointer

        Address pointer for CSA_CALTBL.
        The address pointer will auto-increment for each Read/Write of CSA_CALTBL.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        08:00 | ADR   | Address pointer for the CSA_CALTBL hydrant 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_CSR']='''

    0x0600:    CSA_CSR - Cross Segment Align CSR


        ------+-------------------+----------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                              
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           31 | MODE_WE           |                                                                                                          
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           30 | MODE              | 1 - Enable Cross Segment Alignment logic                                                                 
              |                   | 0 - Disabled                                                                                             
              |                   | Must be enabled on both HB Master and HB Slave FPGA's (is not sentive to order segements are written)    
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           29 | CAL_ENABLE_WE     |                                                                                                          
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           28 | CAL_ENABLE        | Enable Calibration mode                                                                                  
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           27 | CAL_PULSE_INIT    | For each sample frequency/delay tap value.  Writing this bit will initiate the POS/NEG edge capture of   
              |                   | 16 consecutive levels.                                                                                   
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           26 | CAL_PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG                         
              |                   | edge values for given Frequency/DLY_TAP values.                                                          
              |                   | Bit-wise or of other CAL_PULSE_DET_BSY bits.                                                             
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           25 | TAP_WE            |                                                                                                          
        ------+-------------------+----------------------------------------------------------------------------------------------------------
        24:20 | TAP               | TAP value (0-31 delay steps)                                                                             
              |                   | When CAL_ENABLE=1, writing this field updates the TAP value for all IDELAY elements in the alignement    
              |                   | circuits.                                                                                                
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           19 | TPHASE_WE         |                                                                                                          
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           18 | TPHASE            | Alignment Trigger Phase for DDR clock calibration.                                                       
              |                   | 0: no delay                                                                                              
              |                   | 1: +1 clock delay                                                                                        
              |                   | This moves the source from the master by one clock which will move the rising edge of the Master         
              |                   | alignment signal from one edge of the DDR clock to the other. HS0, HS1 LS must be correctly aligned to   
              |                   | both edges of the target DDR clock.                                                                      
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           13 | FORCE_DDC_RST     | Segment 1: Force a CSA DDC reset pulse to all channels, auto-clearing. Segment 2: No-op.                 
              |                   | Software must force the DDC reset whenever the DDC tuning word is updated. This can be done              
              |                   | simultaneously with the fifo reset or independently.                                                     
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           12 | FORCE_FIFO_RST    | Segment 1: Force a CSA FIFO reset pulse to all channels, auto-clearing. Segment 2:                       
              |                   | No-op.                                                                                                   
              |                   | Software must force the fifo reset whenever changing frequency or updating the UTP_TRIG register (e.g.   
              |                   | enabling UTP or changing the CNT)                                                                        
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           11 | TRIG_MSTR_WE      |                                                                                                          
        ------+-------------------+----------------------------------------------------------------------------------------------------------
        10:08 | TRIG_MSTR         | Select CH0 or CH1 triggers to be Master. Either segment can select local triggers.                       
              |                   | Selecting segment master only supported in HB segment 2 fpga                                             
              |                   | 0 ... Channel 0 sync bus start trigger                                                                   
              |                   | 1 ... Channel 0 CPU start trigger                                                                        
              |                   | 2 ... Channel 0 power envelope start trigger                                                             
              |                   | 3 ... Channel 1 sync bus start trigger                                                                   
              |                   | 4 ... Channel 1 CPU start trigger                                                                        
              |                   | 5 ... Channel 1 power envelope start trigger                                                             
              |                   | 6 ... Select segment 1 Master Start Trigger (on segment 1 is reserved - no action)                       
              |                   | 7 ... reserved (no action)                                                                               
        ------+-------------------+----------------------------------------------------------------------------------------------------------
           06 | FREQ_SEL_WE       |                                                                                                          
        ------+-------------------+----------------------------------------------------------------------------------------------------------
        05:00 | FREQ_SEL          | 6b frequency index set by SW to allow FW to select the proper alignment delay from respective            
              |                   | calibration tables.                                                                                      
              |                   | Each time SW changes the DIG Sample frequency,  SW must set this register to the corresponding frequency 
              |                   | (Table 3) so that the correct CAL factors may be indexed by FW.                                          
        ------+-------------------+---------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_FIFORST_CAL']='''

    0x0604:    CSA_FIFORST_CAL - Slave FIFORST Calibration

        Calibration register to set the phase relationship between the DSP clock domain on FPGA1 to the DSP clock domain on FPGA 2.
        Frequency range is 100MHz - 400MHz

        ------+---------------+----------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                  
        ------+---------------+----------------------------------------------------------------------------------------------
           31 | PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG edge values 
              |               | for given Frequency/DLY_TAP values.                                                          
              |               | (Synchronized to clk100 domain to indicate when CSA_FIFORST_CAL_RB is safe to read)          
        ------+---------------+----------------------------------------------------------------------------------------------
        12:08 | NEGCNT        | Number of 1's captured on positive edge of DSP_CLK                                           
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                             
        ------+---------------+----------------------------------------------------------------------------------------------
        04:00 | POSCNT        | Number of 1's captured on negative edge of DSP_CLK                                           
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                             
        ------+---------------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_HS0FIFORST_CAL']='''

    0x0608:    CSA_HS0FIFORST_CAL - HS0 FIFORST calibration control

        Calibration register to set the phase relationship between the DSP clock domain and HS0/HS1 ADC  clock domains. Frequency range is 250MHz -
        400MHz

        ------+---------------+---------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                           
        ------+---------------+---------------------------------------------------------------------------------------
           31 | PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG edge 
              |               | values for given Frequency/DLY_TAP values.                                            
        ------+---------------+---------------------------------------------------------------------------------------
        12:08 | NEGCNT        | Number of 1's captured on positive edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+---------------------------------------------------------------------------------------
        04:00 | POSCNT        | Number of 1's captured on negative edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_HS1FIFORST_CAL']='''

    0x060C:    CSA_HS1FIFORST_CAL - HS1 FIFORST calibration control

        Calibration register to set the phase relationship between the DSP clock domain and HS0/HS1 ADC  clock domains. Frequency range is 250MHz -
        400MHz

        ------+---------------+---------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                           
        ------+---------------+---------------------------------------------------------------------------------------
           31 | PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG edge 
              |               | values for given Frequency/DLY_TAP values.                                            
        ------+---------------+---------------------------------------------------------------------------------------
        12:08 | NEGCNT        | Number of 1's captured on positive edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+---------------------------------------------------------------------------------------
        04:00 | POSCNT        | Number of 1's captured on negative edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_LSFIFORST_CAL']='''

    0x0610:    CSA_LSFIFORST_CAL - LS FIFORST calibration control

        Calibration register to set the phase relationship between the DSP clock domain and LS ADC  clock domains.
        Frequency range is 100MHz - 250MHz.

        ------+---------------+---------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                           
        ------+---------------+---------------------------------------------------------------------------------------
           31 | PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG edge 
              |               | values for given Frequency/DLY_TAP values.                                            
        ------+---------------+---------------------------------------------------------------------------------------
        12:08 | NEGCNT        | Number of 1's captured on positive edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+---------------------------------------------------------------------------------------
        04:00 | POSCNT        | Number of 1's captured on negative edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_SYNCDDCRST_CAL']='''

    0x0618:    CSA_SYNCDDCRST_CAL - Slave SYNCDDCRST calibration control

        Calibration register to determine the phase relationship between the Master DDCRST (DSP clock domain) to the Slave FPGA (DSP clock domain).
        Frequency range is 100MHz - 400MHz

        ------+---------------+---------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                           
        ------+---------------+---------------------------------------------------------------------------------------
           31 | PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG edge 
              |               | values for given Frequency/DLY_TAP values.                                            
              |               | (Synchronized to clk100 domain to indicate when CSA_SYNCDDC_CAL_RB is safe to read)   
        ------+---------------+---------------------------------------------------------------------------------------
        12:08 | NEGCNT        | Number of 1's captured on positive edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+---------------------------------------------------------------------------------------
        04:00 | POSCNT        | Number of 1's captured on negative edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSA_SYNCTRIG_CAL']='''

    0x0614:    CSA_SYNCTRIG_CAL - Slave SYNCTRIG calibration control

        Calibration register to determine the phase relationship between the Master/Slave DSP clock domains.

        ------+---------------+---------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                           
        ------+---------------+---------------------------------------------------------------------------------------
           31 | PULSE_DET_BSY | This bit indicates that cal pulse dectection logic is actively capturing POS/NEG edge 
              |               | values for given Frequency/DLY_TAP values.                                            
              |               | (Synchronized to clk100 domain to indicate when CSA_SYNCTRIG_CAL_RB is safe to read)  
        ------+---------------+---------------------------------------------------------------------------------------
        12:08 | NEGCNT        | Number of 1's captured on positive edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+---------------------------------------------------------------------------------------
        04:00 | POSCNT        | Number of 1's captured on negative edge of DSP_CLK                                    
              |               | (Will always read bask as 0's if  CSA_CSR.CAL_ENABLE is cleared)                      
        ------+---------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CSA_IDLY_RB']='''

    0x0638:    DBG_CSA_IDLY_RB - CSA debug IDELAY readback

        Debug readback of active CSA IDELAY tap values

        ------+------------+---------------------------------------------
          Bit | Name       | Description                                 
        ------+------------+---------------------------------------------
        29:25 | SYNCDDC    | Readback of active SYNCDDC IDELAY value     
        ------+------------+---------------------------------------------
        24:20 | SYNCTRIG   | Readback of active SYNCTRIG IDELAY value    
        ------+------------+---------------------------------------------
        19:15 | LSFIFORST  | Readback of active LS FIFORST IDELAY value  
        ------+------------+---------------------------------------------
        14:10 | HS1FIFORST | Readback of active HS1 FIFORST IDELAY value 
        ------+------------+---------------------------------------------
        09:05 | HS0FIFORST | Readback of active HS0 FIFORST IDELAY value 
        ------+------------+---------------------------------------------
        04:00 | FIFORST    | Readback of active FIFORST IDELAY value     
        ------+------------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CSA_IOMUX']='''

    0x0624:    DBG_CSA_IOMUX - IO Mux Select

        Debug register to allow selected CSA signals to be output on IO will allow for signals to be compared for EDVT and debug purposes.

        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           11 | SEL1_WE |                                                                                
        ------+---------+--------------------------------------------------------------------------------
        10:06 | SEL1    | See SEL0                                                                       
        ------+---------+--------------------------------------------------------------------------------
           05 | SEL0_WE |                                                                                
        ------+---------+--------------------------------------------------------------------------------
        04:00 | SEL0    | 0: dsp_clk_in             (clock after i/o ring straight to output mux)        
              |         | 1: hs0_dry                  (clock after i/o ring straight to output mux)      
              |         | 2: hs1_dry                  (clock after i/o ring straight to output mux)      
              |         | 3: adc_ls_dclk_in       (clock after i/o ring straight to output mux)          
              |         | 4: fifo_rst0 (hs_adc0) (fifo reset after alignment to hs0_dry)                 
              |         | 5: fifo_rst1 (hs_adc1) (fifo reset after alignment to hs1_dry)                 
              |         | 6: adc_ls_rst               (fifo reset after alignment to adc_ls_dclk_in)     
              |         | 7: fifo_rst                   (fifo reset after alignment to local dsp_clk_in) 
              |         | 8: slv_start (trigger)   (post synchronizer trigger after alignment to         
              |         | local dsp_clk_in)                                                              
              |         | 9 : ddc_reset               (post synchronizer trigger after alignment to      
              |         | local dsp_clk_in)                                                              
              |         | 10 : fpga_out_fiforst_pre_1 (2 of 3 pipeline output to HB2)                    
              |         | 11 : fpga_out_synctrig_pre_1 (2 of 3 pipeline output to HB2)                   
              |         | 12 : fpga_out_ddcrst_pre_1  (2 of 3 pipeline output to HB2)                    
              |         | 13 : fiforst_in  (HB1: output from calmux; HB2:input from HB1)                 
              |         | 14 : synctrig_in (HB1: output from calmux; HB2:input from HB1)                 
              |         | 15 : ddcrst_in (HB1: output from calmux; HB2:input from HB1)                   
              |         | 16 : adc_hs_pwd[1]  (HS1 ADC Powerdown)                                        
              |         | 17 : adc_hs_pwd[0]  (HS0 ADC Powerdown)                                        
              |         | 18 : adc_ls_pwd       (LS ADC Powerdown)                                       
              |         | 19 : adchs0_fifo_empty (CH0 adchs fifo empty)                                  
              |         | 20 : adchs0_fifo_valid (CH0 adchs fifo data valid)                             
              |         | 21 : adchs1_fifo_empty (CH1 adchs fifo empty)                                  
              |         | 22 : adchs1_fifo_valid (CH1 adchs fifo data valid)                             
              |         | 23 : csa_dbg_dav_p4[1] ( adctrig_ch1 dav_p4)                                   
              |         | 24 : csa_dbg_dav_p4[0] ( adctrig_ch0 dav_p4)                                   
              |         | 25-31: RSVD (tied low)                                                         
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CSA_IO_OVRD']='''

    0x0628:    DBG_CSA_IO_OVRD - Debug register to test CSA I/O connectivity

        Debug register to allow selected CSA signals to be driven HB #1 - and gt; HB #2  Valid only when CSA_MODE=1, CAL_EN=0:

        ------+-----------------+---------------------------------------------------------------
          Bit | Name            | Description                                                   
        ------+-----------------+---------------------------------------------------------------
           11 | DDCRST_SEL_WE   |                                                               
        ------+-----------------+---------------------------------------------------------------
        10:09 | DDCRST_SEL      | IO Override for SYNC DDC0 IO pin                              
              |                 | 00 - Mission mode:  Master - output port,  Slave - input port 
              |                 | 10 - Drive 0 (Master port only)                               
              |                 | 11 - Drive 1 (Master port only)                               
        ------+-----------------+---------------------------------------------------------------
           08 | DDCRST_RDVAL    | Read value on SYNC DDC0 input pin (fpga_in_in)                
              |                 | Control bits - 2                                              
        ------+-----------------+---------------------------------------------------------------
           07 | SYNCTRIG_SEL_WE |                                                               
        ------+-----------------+---------------------------------------------------------------
        06:05 | SYNCTRIG_SEL    | IO Override for SYNCTRIG IO pin                               
              |                 | 00 - Mission mode:  Master - output port,  Slave - input port 
              |                 | 10 - Drive 0 (Master port only)                               
              |                 | 11 - Drive 1 (Master port only)                               
        ------+-----------------+---------------------------------------------------------------
           04 | SYNCTRIG_RDVAL  | Read value on SYNCTRIG input pin (fpga_in_in)                 
              |                 | Control bits - 1                                              
        ------+-----------------+---------------------------------------------------------------
           03 | FIFORST_SEL_WE  |                                                               
        ------+-----------------+---------------------------------------------------------------
        02:01 | FIFORST_SEL     | IO Override for FIFORST IO pin                                
              |                 | 00 - Mission mode:  Master - output port,  Slave - input port 
              |                 | 10 - Drive 0 (Master port only)                               
              |                 | 11 - Drive 1 (Master port only)                               
        ------+-----------------+---------------------------------------------------------------
           00 | FIFORST_RDVAL   | Read value on FIFORST input pin (fpga_in_in)                  
              |                 | Control bits - 0                                              
        ------+-----------------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CSA_MEM']='''

    0x0630:    DBG_CSA_MEM - CSA debug hydrant

        This table contains various locations and fields to support debug.
        NOTE: This register is not implemented in FW.

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        15:00 | DAT   | Locations 0-5 contain RTC timestamp for the last event output from the alignment module. The RTC 
              |       | timestamp is reset by CAL_PULSE_INIT. It is offset between segments but the offset should be     
              |       | maintained. There is a 16bit counter per clock domain.                                           
              |       | 0: DDCRST                                                                                        
              |       | 1: SYNCTRIG                                                                                      
              |       | 2: LSRST                                                                                         
              |       | 3: HS1RST                                                                                        
              |       | 4: HS0RST                                                                                        
              |       | 5: FIFORST                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_CSA_MEM_P']='''

    0x0634:    DBG_CSA_MEM_P - CSA debug hydrant pointer

        Address pointer for DBG_CSA_MEM.
        NOTE: This register is not implemented in FW.
        The address pointer will auto-increment for each Read/Write of CSA_CALTBL.

        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
        02:00 | ADR   | Address pointer for the DBG_CSA_MEM hydrant 
        ------+-------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_UTP_TDLY']='''

    0x059C:    DBG_UTP_TDLY - Debug delay for UTP trigger

        This register is intended for FW/SW debug of the delay value used for additional delay of trigger beyond the hard-coded decimation compensation
        delay. These are applied to the stage set in the STAGE field. Writes can be done in one cycle, while reads will require a write of the STAGE
        before reading, since the STAGE field does NOT auto-increment.

        ------+-------------+----------------------------------------------------------------------------
          Bit | Name        | Description                                                                
        ------+-------------+----------------------------------------------------------------------------
           18 | STAGE_WE    |                                                                            
        ------+-------------+----------------------------------------------------------------------------
        17:15 | STAGE       | 0 = Stage 1, 7= Stage 8                                                    
        ------+-------------+----------------------------------------------------------------------------
           14 | TRIG_DLY_WE |                                                                            
        ------+-------------+----------------------------------------------------------------------------
        13:00 | TRIG_DLY    | Delay cycles to add to decimation compensation delay for STAGE decimation. 
        ------+-------------+---------------------------------------------------------------------------- 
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
registry['help']['reg']['DDC_DEBUG']='''

    0x0590:    DDC_DEBUG - HBDIG DDC Debug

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
        This regiser is only accessabile via Seg1 HBDIG FPGA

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
        This regiser is only accessabile via Seg1 HBDIG FPGA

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
        This regiser is only accessabile via Seg1 HBDIG FPGA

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
        This regiser is only accessabile via Seg1 HBDIG FPGA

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
        This regiser is only accessabile via Seg1 HBDIG FPGA

        ------+-------+-----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                               
        ------+-------+-----------------------------------------------------------------------------------------------------------
           10 | SW_WE |                                                                                                           
        ------+-------+-----------------------------------------------------------------------------------------------------------
        09:00 | SW    | Switches for DDS - The switch time (digital + Analog) is negligible thus no busy bits are associated with 
              |       | this field.                                                                                               
              |       | 0x300 : External Clock                                                                                    
              |       | 0x00A: less than or equal to 200 MHz                                                                      
              |       | 0x029: less than or equal to 300 MHz                                                                      
              |       | 0x019: less than or equal to 400 MHz                                                                      
              |       | 0x0A5: less than or equal to 600 MHz                                                                      
              |       | 0x055: less than or equal to 800 MHz                                                                      
        ------+-------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDS_DEL']='''

    0x0214:    DDS_DEL - DDS Delay Value

        Contains the DDS Delay post last write to DDS Serial Interface  Delay only enforced on reads or writes to registers in page 2 space.  (0x2xx)
        This regiser is only valid on Seg1 HBDIG FPGA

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
registry['help']['reg']['DSPDAT']='''

    0x0438:    DSPDAT - DSPDAT Read register

        Data from External DDR3 Memory through DSP modules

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

        Part of HBDig PAx-AC-Plus

        ------+-------------+---------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                   
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           31 | DSP_CMPL    | 1-Data out of Decimation Mux is Complex, 0-Is Real                                                            
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           30 | PARKREQ     | 0-no request to park DSP PLL, 1-Request DSP PLL to go to park state of 250MHz.  Never set to 1 while          
              |             | capture is in process.  Need to set when DECIM is greater than 0 -or- DDC_ENA is set -or- FILT_ENA is set.    
              |             | Need to clear when finish reading all channels of DSPDAT.  Can take 10's of nS to park or un-park.            
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           29 | PARK        | 1-PLL is parked at 250MHz and DSPDAT enabled and ready                                                        
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           28 | DECIM_WE    |                                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
        27:24 | DECIM       | Number Stages of decimation 0=none, 1-8 legal                                                                 
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           23 | DDC_ENA_WE  |                                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           22 | DDC_ENA     | 1-Enable DDC for DSPDAT (convert Real to Complex)                                                             
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           21 | FILT_ENA_WE |                                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           20 | FILT_ENA    | 1-Programmed FIR is enabled.  Register setup in FILT_CSR                                                      
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           19 | MEM_CMPL_WE |                                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           18 | MEM_CMPL    | 1-Data being read from memory is Complex, 0-Is Real                                                           
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           17 | LPRB_WE     |                                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           16 | LPRB        | Low (16-bit) Precision readback on DSPDAT.  Requires the data to by 23-bits maximum resolution or             
              |             | saturation occurs. Two real data words or IandQ will be packed into a single 32-bit word.  Lower bits in real 
              |             | mode will be the first sample, upper bits the second.   In complex, lower bits are I, upper bits are Q  1=ON  
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           15 | SWOVER_WE   | WE [14:12]                                                                                                    
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           14 | SWCTL       | 0- Bits 13 and 12 are under firmware control and are read only,                                               
              |             | 1-Bits 13 and 12 are under software control and are read/write.                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           13 | BACK_IGN    | 1- backup from the first data sample (going back to the end of the capture as defined in                      
              |             | DSPDAT_BLEN) when reading from memory on DSPDAT  and then Ignore/do not return the first VAL number of data   
              |             | samples received by the DSPADAT, 0-Bypass                                                                     
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           12 | DIVBY_ENA   | 1- DIVBY bits utilized in divider, 0- Divide by 1 (bypass)                                                    
        ------+-------------+---------------------------------------------------------------------------------------------------------------
           11 | DIVBY_WE    |                                                                                                               
        ------+-------------+---------------------------------------------------------------------------------------------------------------
        08:00 | DIVBY       | Number to divide by (plus 1) to divide the UTP AVG value.  Converts the 32-bit value into a 23-bit            
              |             | value                                                                                                         
              |             | Write 0 for 1, Write 127 for 128                                                                              
        ------+-------------+--------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPDAT_ENA']='''

    0x0430:    DSPDAT_ENA - DSPDAT Enable

        Part of HBDig PAx-AC-Plus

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

        Pointer for MEMPRT (External DDR3 Memory).  Accesses external DDR3; read will start queing read fifo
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

        Part of HBDig PAx-AC-Plus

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

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        05:04 | CUR   | Current Status of the Digitization                                                         
              |       | 0-IDLE,  1-ARM (waiting for start),  2-RUN,                                                
              |       | 3-RunWait (waiting for data to be sent to DDR3, last loop only)                            
        ------+-------+--------------------------------------------------------------------------------------------
           01 | STRT  | 1-A Capture has started (armed and start trig) on CH defined by resource (sticky, reset by 
              |       | software only; assumed cleared prior to any ARM)                                           
        ------+-------+--------------------------------------------------------------------------------------------
           00 | OVR   | 1-Overrange occurred on CH defined by resource (sticky, during or outside of a capture)    
        ------+-------+-------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['EVENT']='''

    0x0594:    EVENT - Event Bus Setup (DiamondX)

        Resource selects CH
        This is the Event Bus Enable and Selection used on the Native DiamondX version of HBDig (Not using X-Adaptor/X-Native)

        ------+--------------+----------------------------------------------------------------------------------
          Bit | Name         | Description                                                                      
        ------+--------------+----------------------------------------------------------------------------------
           31 | STRAP_DMDX   | 1-DMDx Strapping  0-XSeries Strapping                                            
        ------+--------------+----------------------------------------------------------------------------------
           30 | STRAP_FPGA   | 1- FPGA CH3 and CH4, 0-CH1 and CH2                                               
        ------+--------------+----------------------------------------------------------------------------------
           21 | STOP_EN_WE   |                                                                                  
        ------+--------------+----------------------------------------------------------------------------------
           20 | STOP_EN      | 1- Enable stop Event Trig, Disable stop Sync Trig                                
              |              | 0- Disable Stop Event Trigger                                                    
        ------+--------------+----------------------------------------------------------------------------------
           19 | STOP_SEL_WE  |                                                                                  
        ------+--------------+----------------------------------------------------------------------------------
        18:16 | STOP_SEL     | Which Event line to select for StopTrigger                                       
        ------+--------------+----------------------------------------------------------------------------------
           13 | ARM_EN_WE    |                                                                                  
        ------+--------------+----------------------------------------------------------------------------------
           12 | ARM_EN       | 1- Enable Arm Event Trig, Disable Arm Sync Trig                                  
              |              | 0- Disable Arm Event Trigger                                                     
        ------+--------------+----------------------------------------------------------------------------------
           11 | ARM_SEL_WE   |                                                                                  
        ------+--------------+----------------------------------------------------------------------------------
        10:08 | ARM_SEL      | Which Event line to select for Arm Trigger                                       
        ------+--------------+----------------------------------------------------------------------------------
           05 | START_EN_WE  |                                                                                  
        ------+--------------+----------------------------------------------------------------------------------
           04 | START_EN     | 1- As long as envelope trigger is off (See Reg CPU)- Enable Start Event Trigger, 
              |              | Disable Start Sync Trigger                                                       
              |              | 0- Disable Start Event Trigger                                                   
        ------+--------------+----------------------------------------------------------------------------------
           03 | START_SEL_WE |                                                                                  
        ------+--------------+----------------------------------------------------------------------------------
        02:00 | START_SEL    | Which Event line to select for Start Trigger                                     
        ------+--------------+---------------------------------------------------------------------------------- 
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
registry['help']['reg']['FILT']='''

    0x0574:    FILT - Pre-DDC FIR Filter Coef Tap Data

        Part of HBDig PAx-AC-Plus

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
        Part of HBDig PAx-AC-Plus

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

        Part of HBDig PAx-AC-Plus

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

    0x000C:    FPGA_DIAG - FieldNames: B0, B1, B2, B3


        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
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
           12 | ADC400           | 0:Use ADC-HR (250MHz),  1:Use ADC-HS(400MHz)                                                    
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
registry['help']['reg']['HBDIG_P2']='''

    0x0588:    HBDIG_P2 - HBDIG PAx-AC-Plus Enable

        Part of HBDig PAx-AC-Plus
        Resource selects CH

        ------+--------+-------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                               
        ------+--------+-------------------------------------------------------------------------------------------
           01 | HBP_WE |                                                                                           
        ------+--------+-------------------------------------------------------------------------------------------
           00 | HBP    | Write a 1 to enable PAx-AC-Plus variations.  Specifically:                                
              |        | ADCHS data written to memory is 4x larger than previous (This allows for larger precision 
              |        | through Decimating filters)                                                               
              |        | This does not clear automatically.                                                        
        ------+--------+------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['MEMDAT']='''

    0x0408:    MEMDAT - Memory Read or Write Data

        Data to and from External DDR3 Memory

        ------+-------+-------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------
        31:00 | DAT   | A read (if not started already) will cache read data starting at MEMPTR_P and return a          
              |       | single 32-bit sample.  A write will write data at location MEMPTR_P                             
              |       | If LOOP_CNT is greater than 1, and the value in SMP_LEN is not modulo-16, there will be NULL    
              |       | samples present between loops that will force the starting memory location of the next LOOP_CNT 
              |       | to be on a modulo-16 address location.                                                          
        ------+-------+------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['NUM_AVG']='''

    0x051C:    NUM_AVG - Number of times to UTP Average

        Resource selects CH

        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        09:00 | DAT   | Number of times to accumulate full LOOP_LEN (averaging is done in software) 
              |       | 0-raw sample (no loops),                                                    
              |       | 1-accumulate to first DDR3 raw sample once (2 loops).                       
              |       | 2- accumulate to first raw sample twice (3 loops), etc                      
        ------+-------+----------------------------------------------------------------------------- 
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
registry['help']['reg']['PWRDAT']='''

    0x0568:    PWRDAT - Power Data

        Power Data from window of last capture.  Separate data register per resource.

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

        Window (count of decimated ADC samples) ignored prior to using PWRWIN, Part of HBDig PAx-AC-Plus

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

        Window (count of decimated ADC samples) used for power data , Part of HBDig PAx-AC-Plus

        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | VAL   | Number of Decimated ADC samples (both complex and real combined into a single power number)   
              |       | to calculate towards the power window.    Value of 0 is Illegal and will be interpreted as 1. 
        ------+-------+----------------------------------------------------------------------------------------------- 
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

    0x0010:    RSRC_MSK - Resource Mask hydrant

        This Register is not implemented and will always read 0 and writes will be dropped.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['RSRC_MSK_P']='''

    0x0014:    RSRC_MSK_P - Resource Mask Hydrant pointer


        ------+---------------+---------------------------------------------------------------------------------
          Bit | Name          | Description                                                                     
        ------+---------------+---------------------------------------------------------------------------------
        15:13 | MAXR          | Max Resource Number set by module strapping (design hardwire).                  
              |               | 0= no resources, 1=16, 2=32, 3=64, ... 7= 1024                                  
        ------+---------------+---------------------------------------------------------------------------------
           09 | SBUS_LFSR_ERR | This error is asserted when the value being written to SBUS_LFSR does not match 
              |               | the LFSR value produced using the current value of SBUS_LFSR.                   
        ------+---------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSSI']='''

    0x0558:    RSSI - Envelope RSSI

        RSSI Logic for envelope trigger, Part of HBDig PAx-AC-Plus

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
           03 | DSP_CLK_ENA_WE |                                                               
        ------+----------------+---------------------------------------------------------------
           02 | DSP_CLK_ENA    | DSP Domain enable = 1, at reset = 0                           
              |                | Must disable and enable only when sample (dsp) clock is clean 
        ------+----------------+---------------------------------------------------------------
           01 | MEM            | 1-Issue a reset pulse to Memory Domain                        
        ------+----------------+--------------------------------------------------------------- 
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
registry['help']['reg']['SBUS_LFSR']='''

    0x0008:    SBUS_LFSR - Segbus LFSR test register

        This register is intended for SpiBus data robustness testing with the BusSmash mechanism.

        ------+-------+-------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------
        15:00 | SEED  | Current value for the 32-bit LFSR represented by the polynomial 2**(16) + 2**(15) +             
              |       | 2**(13) + 2**(4) + 1. Bit 0 is the LSB. :Reading this register causes it to advance to the next 
              |       | number in the sequence. Writing to this register updates the SEED and generates an error if the 
              |       | write value does not equal the next value in the sequence. See RSRC_MSK_P for the latched error 
              |       | bit.                                                                                            
        ------+-------+------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['SLV']='''

    0x0108:    SLV - Master Slave Control (Determines if CH2 is

        This register is not used when CSA_CSR: CSA_MODE (Cross-Segment Alignment) mode is enabled.
        SOFTWARE SHOULD NOT MODIFY THIS REGISTER ON EITHER SEGEMENT WHEN CSA IS ENABLED.

        ------+------------+-------------------------------------------------------------------------------
          Bit | Name       | Description                                                                   
        ------+------------+-------------------------------------------------------------------------------
           05 | FPGASLV_WE |                                                                               
        ------+------------+-------------------------------------------------------------------------------
           04 | FPGASLV    | CH1andCH2 use trigger settings from Master fpga (arm, start, stop, ddc reset) 
              |            | NOT in POR of HBDig nor PaxACPlus design.                                     
              |            | (Will not be implemented)                                                     
        ------+------------+-------------------------------------------------------------------------------
           01 | CH1TRG_WE  |                                                                               
        ------+------------+-------------------------------------------------------------------------------
           00 | CH1TRG     | 1-CH1 uses trigger settings from CH0 (arm, start, stop,UTPTrig)               
        ------+------------+------------------------------------------------------------------------------- 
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
              |       | block size of 64Bytes.                                                                           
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
              |       | If Sample clock is:                                                                           
              |       | 250Mhz and less, valid range = 16 to 0x8000000                                                
              |       | Greater than 250Mhz, valid range = 0x800 (2K) to 0x8000000                                    
        ------+-------+----------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['START_SEL']='''

    0x0028:    START_SEL - Start Trigger SyncBus Selection


        ------+--------+---------------------------------------
          Bit | Name   | Description                           
        ------+--------+---------------------------------------
           15 | CH3_WE |                                       
        ------+--------+---------------------------------------
        14:12 | CH3    | Sync Bus Selection for CH3 Start Trig 
        ------+--------+---------------------------------------
           11 | CH2_WE |                                       
        ------+--------+---------------------------------------
        10:08 | CH2    | Sync Bus Selection for CH2 Start Trig 
        ------+--------+---------------------------------------
           07 | CH1_WE |                                       
        ------+--------+---------------------------------------
        06:04 | CH1    | Sync Bus Selection for CH1 Start Trig 
        ------+--------+---------------------------------------
           03 | CH0_WE |                                       
        ------+--------+---------------------------------------
        02:00 | CH0    | Sync Bus Selection for CH0 Start Trig 
        ------+--------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STAT']='''

    0x0100:    STAT - Global status


        ------+-------------+----------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                            
        ------+-------------+----------------------------------------------------------------------------------------
           23 | LOCK_LS_ERR | 1-ADC LS PLL internal to FPGA not locked                                               
        ------+-------------+----------------------------------------------------------------------------------------
           22 | LOCK_HS_ERR | 1-ADC HS PLL internal to FPGA not locked                                               
        ------+-------------+----------------------------------------------------------------------------------------
           21 | OVR1        | 1-Overrange occurred on CH1 (sticky, during or outside of a capture)                   
              |             | Cleared with register DSP_CSR                                                          
        ------+-------------+----------------------------------------------------------------------------------------
           20 | OVR0        | 1-Overrange occurred on CH0 (sticky, during or outside of a capture)                   
              |             | Cleared with register DSP_CSR                                                          
        ------+-------------+----------------------------------------------------------------------------------------
           19 | MEM_OU      | 1-Memory Domain FIFO has an Overflow or Underflow                                      
              |             | Cleared with register MEM_CSR                                                          
        ------+-------------+----------------------------------------------------------------------------------------
           18 | BIST_ER     | 1-BIST turned on while CPU or Digitization in progress (sticky) Cleared with register  
              |             | MEM_CSR                                                                                
        ------+-------------+----------------------------------------------------------------------------------------
           17 | CPU_ERR     | 1-rd or wr to DDR3 from CPU path while Digitization or BIST in progress (sticky)       
              |             | Cleared with register MEM_CSR                                                          
        ------+-------------+----------------------------------------------------------------------------------------
           16 | LOCK_ERR    | 1-CLK100 MMCM internal to FPGA not locked                                              
        ------+-------------+----------------------------------------------------------------------------------------
           11 | CPUEMPTY_N  | 1-A fifo in the CPU read/write logic has data in it                                    
        ------+-------------+----------------------------------------------------------------------------------------
           10 | UTPEMPTY_N  | 1-A fifo in the UTP domain (either ch) has data in it.                                 
        ------+-------------+----------------------------------------------------------------------------------------
           09 | STRT1       | 1-A Capture has started (armed and start trig) on CH1 (sticky, reset by software only) 
              |             | Cleared with register DSP_CSR                                                          
        ------+-------------+----------------------------------------------------------------------------------------
           08 | STRT0       | 1-A Capture has started (armed and start trig) on CH0 (sticky, reset by software only) 
              |             | Cleared with register DSP_CSR                                                          
        ------+-------------+----------------------------------------------------------------------------------------
        07:06 | DSP1_CUR    | Current Status of the Digitization CH1                                                 
              |             | 0-IDLE,  1-ARM (waiting for start),  2-RUN,                                            
              |             | 3-RunWait (waiting for all data to be sent to DDR3, last loop only)                    
        ------+-------------+----------------------------------------------------------------------------------------
        05:04 | DSP0_CUR    | Current Status of the Digitization CH0                                                 
              |             | 0-IDLE,  1-ARM (waiting for start),  2-RUN ,                                           
              |             | 3-RunWait (waiting for all data to be sent to DDR3, last loop only)                    
        ------+-------------+----------------------------------------------------------------------------------------
           03 | DDR_BUSY    | 1- DDR Training Not complete or PLL Not Locked                                         
        ------+-------------+----------------------------------------------------------------------------------------
           02 | BIST_BUSY   | 1-DDR Bist has been started and has not finished yet                                   
        ------+-------------+----------------------------------------------------------------------------------------
           01 | REL_BUSY    | 1-Relay Page 3 has an overall busy status                                              
        ------+-------------+----------------------------------------------------------------------------------------
           00 | DDS_BUSY    | 1-DDS Page 2 has an overall busy status                                                
        ------+-------------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STATUS']='''

    0x0000:    STATUS - Module status register

        Status returned for the HBDIG CPLD will be the SlotID and CageID of the X-Series Backplane.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        06:05 | CAGEID | None         
        ------+--------+--------------
        04:00 | SLOTID | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['STOP_SEL']='''

    0x0030:    STOP_SEL - Stop Trigger SyncBus Selection


        ------+--------+--------------------------------------
          Bit | Name   | Description                          
        ------+--------+--------------------------------------
           15 | CH3_WE |                                      
        ------+--------+--------------------------------------
        14:12 | CH3    | Sync Bus Selection for CH3 Stop Trig 
        ------+--------+--------------------------------------
           11 | CH2_WE |                                      
        ------+--------+--------------------------------------
        10:08 | CH2    | Sync Bus Selection for CH2 Stop Trig 
        ------+--------+--------------------------------------
           07 | CH1_WE |                                      
        ------+--------+--------------------------------------
        06:04 | CH1    | Sync Bus Selection for CH1 Stop Trig 
        ------+--------+--------------------------------------
           03 | CH0_WE |                                      
        ------+--------+--------------------------------------
        02:00 | CH0    | Sync Bus Selection for CH0 Stop Trig 
        ------+--------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SW_DEL']='''

    0x0218:    SW_DEL - DDS SW Delay Value

        Contains the DDS SW post last write Busy Delay prior to releasing DDS Busy.  Logically or'ed with DDS_DEL.
        This regiser is only valid on Seg1 HBDIG FPGA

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
registry['help']['reg']['SYNC']='''

    0x0508:    SYNC - SyncSel and Ena for Arm, Start, Stop,

        Resource selects CH
        This is the SyncBus Selection used on the X-Series and X-Adapted on DiamondX Version of HBDig (Not Native DiamondX)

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
registry['help']['reg']['SYN_EXT_RCV']='''

    0x0024:    SYN_EXT_RCV - SyncBus External Receiver On


        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        07:00 | SEL   | Set the bit to enable the backplane xcvr for the associated synch line 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SYN_INT_RCV']='''

    0x0020:    SYN_INT_RCV - SyncBus Interal Receiver On


        ------+-------+-------------------------------------------------------------
          Bit | Name  | Description                                                 
        ------+-------+-------------------------------------------------------------
        07:00 | SEL   | Set the bit to enable the FPGA on the associated synch line 
        ------+-------+------------------------------------------------------------- 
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
registry['help']['reg']['THRESHOLD1']='''

    0x0550:    THRESHOLD1 - Envelope Threshold 1

        Threshold 1 for envelope trigger, Part of HBDig PAx-AC-Plus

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

        Threshold 2 for envelope trigger, Part of HBDig PAx-AC-Plus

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

        Part of HBDig PAx-AC-Plus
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

        Part of HBDig PAx-AC-Plus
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

        Resource selects CH (NOT USED IN PAX-AC-Plus, all calculations done by FW.  Register kept for legacy purposes)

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
              |        | negative delay can be added with TRG_POS.  In HBDig, SW used this register to compensate for 
              |        | decimation stages.                                                                           
        ------+--------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_NEG']='''

    0x0580:    TRG_NEG - Negative User Trigger Delay

        Part of HBDig PAx-AC-Plus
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

        Part of HBDig PAx-AC-Plus
        Resource selects CH

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        19:00 | POS   | This count is a count of DSP Clocks between 0 and 1,035,665 (HBDIG Revision greater than         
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

        ------+-------+-------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------
        31:00 | DATL  | Lower 32-bits of the 48-bit DDC Tuning word to be used on the Sine/Cosine Generator.  A         
              |       | write to this register will pulse a reset to this CH DDC and if SLV is on, both DDCs            
              |       | simultaneously.                                                                                 
              |       | CSA mode: A write to this register in segment 1 should be done last, since it will send a reset 
              |       | pulse to all slave channels, including those in segment 2.                                      
        ------+-------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['UTP_TRIG']='''

    0x0528:    UTP_TRIG - UTP Sync Triggering Count

        Resource selects CH

        ------+--------+------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                    
        ------+--------+------------------------------------------------------------------------------------------------
           31 | ENA_WE |                                                                                                
        ------+--------+------------------------------------------------------------------------------------------------
           30 | ENA    | 1: Enable DSPCNT for channel specified by RSRC                                                 
              |        | 0: Use Start triggers without using dspcnt                                                     
        ------+--------+------------------------------------------------------------------------------------------------
           28 | CNT_WE |                                                                                                
        ------+--------+------------------------------------------------------------------------------------------------
        27:00 | CNT    | This is a count between 2 and 268,435,455 (256Meg - 1) DSP Clock cycles.  Note, the count      
              |        | is not in data words, just DSP Clock cycles, so adjustment by software may be required during  
              |        | different DSP modes of operation, real/complex etc.  What is generated is an internal pulse in 
              |        | hardware that will be set for 1 dsp clock period every DSPCNT dsp clocks.  This pulse is then  
              |        | used to delay/synchronize The Start trigger either from CPU or the sync bus to this internally 
              |        | generated pulse.                                                                               
              |        | Value of 1 is illegal and can be accomplished by setting ENA to 0.  Value of 0 is illegal.     
        ------+--------+------------------------------------------------------------------------------------------------ 
'''
#################################################################################
registry['help']['regs']='''
Name               |  Address | Description                                                       
-------------------+ ---------+-------------------------------------------------------------------
ADCHSCSR           |  0x0540  | ADC HS CSR IDELAY Control                                         
ADCSPI_CSR         |  0x0530  | ADC HR SPI CSR                                                    
ADCSPI_RD          |  0x0538  | ADC HR SPI Read                                                   
ADCSPI_RD_DMA      |  0x053c  | ADC HR SPI Read DMA                                               
ADCSPI_WR          |  0x0534  | ADC HR SPI Write                                                  
ADCTAP             |  0x0544  | ADC Data Window Tap Control                                       
ADC_MAX            |  0x0598  | ADC Raw Code Max Value                                            
ARM_SEL            |  0x002c  | Arm Trigger SyncBus Selection                                     
CALBUS             |  0x0020  | CSR for CALBUS control and timer                                  
CKR_RST            |  0x0018  | Generate global and downstream reset                              
CPU                |  0x050c  | Request Arm, Start, Stop, DDC(Sine/Cos Gen                        
CSA_CALTBL         |  0x061c  | Calibration table                                                 
CSA_CALTBL_P       |  0x0620  | Calibration table address pointer                                 
CSA_CSR            |  0x0600  | Cross Segment Align CSR                                           
CSA_FIFORST_CAL    |  0x0604  | Slave FIFORST Calibration                                         
CSA_HS0FIFORST_CAL |  0x0608  | HS0 FIFORST calibration control                                   
CSA_HS1FIFORST_CAL |  0x060c  | HS1 FIFORST calibration control                                   
CSA_LSFIFORST_CAL  |  0x0610  | LS FIFORST calibration control                                    
CSA_SYNCDDCRST_CAL |  0x0618  | Slave SYNCDDCRST calibration control                              
CSA_SYNCTRIG_CAL   |  0x0614  | Slave SYNCTRIG calibration control                                
DBG_CSA_IDLY_RB    |  0x0638  | CSA debug IDELAY readback                                         
DBG_CSA_IOMUX      |  0x0624  | IO Mux Select                                                     
DBG_CSA_IO_OVRD    |  0x0628  | Debug register to test CSA I/O connectivity                       
DBG_CSA_MEM        |  0x0630  | CSA debug hydrant                                                 
DBG_CSA_MEM_P      |  0x0634  | CSA debug hydrant pointer                                         
DBG_UTP_TDLY       |  0x059c  | Debug delay for UTP trigger                                       
DCSYNC_CLK         |  0x001c  | CLK_DCSYNC Frequency Setting                                      
DDC_DEBUG          |  0x0590  | HBDIG DDC Debug                                                   
DDR_BIST_CSR       |  0x0414  | Memory BIST Control and Status                                    
DDR_BIST_DPTH      |  0x0418  | Memory BIST Depth                                                 
DDR_BIST_EADR      |  0x041c  | Memory BIST Error Address                                         
DDR_BIST_EDAT      |  0x0420  | Memory BIST Error Bits                                            
DDSCSR             |  0x0200  | DDS CSR                                                           
DDSDAT0            |  0x0208  | DDS Data0                                                         
DDSDAT1            |  0x020c  | DDS Data1                                                         
DDSINST            |  0x0204  | DDS INST                                                          
DDSSW              |  0x0210  | DDS switch control                                                
DDS_DEL            |  0x0214  | DDS Delay Value                                                   
DSPDAT             |  0x0438  | DSPDAT Read register                                              
DSPDAT_CSR         |  0x0424  | DSPDAT CSR                                                        
DSPDAT_ENA         |  0x0430  | DSPDAT Enable                                                     
DSPDAT_LEN         |  0x0428  | DSPDAT Length of Capture                                          
DSPDAT_P           |  0x0434  | DSPDAT Address pointer                                            
DSPDAT_RESEQ       |  0x042c  | DSPDAT Resequencer                                                
DSP_CSR            |  0x0500  | DSP CSR                                                           
DSP_DBG            |  0x0504  | DSP Debug                                                         
ELOGTRG            |  0x0228  | Event Log trigger control                                         
ELTRG_HO           |  0x0230  | Event Log Trigger hold off value                                  
EMSYNC_OP          |  0x0208  | Master Sync pulse Operation                                       
ERTC               |  0x0270  | Readback of Event Run Time Counter                                
ERXLOG             |  0x0238  | Event Receiver Log Ram                                            
ERXLOGFTR          |  0x0240  | Event RX Log Ram write filter                                     
ERXLOG_P           |  0x023c  | Event RX Log Ram pointer                                          
ERXLTMSK           |  0x0248  | Event RX Log Ram trigger mask                                     
ERXLTRG            |  0x0244  | Event RX Log Ram trigger on value                                 
ERX_CSR            |  0x0204  | Event Receiver control                                            
ERX_ECTR           |  0x0210  | Event Receiver Error Counter                                      
ERX_EDAT           |  0x0214  | Event Receiver Error Data                                         
ERX_SOC            |  0x020c  | Event Receiver stop on error count                                
ETFRCERR           |  0x0220  | Event Transmit PRBS value for error injection                     
ETFRCXOR           |  0x0224  | Event Transmit PRBS XOR field                                     
ETPRBS             |  0x021c  | Event Transmit PRBS start value                                   
ETST_CSR           |  0x0218  | Event TX/RX test control                                          
ETXLOG             |  0x0250  | Event Transmitter Log Ram                                         
ETXLOGFTR          |  0x0258  | Event TX Log Ram write filter                                     
ETXLOG_P           |  0x0254  | Event TX Log Ram pointer                                          
ETXLTMSK           |  0x0260  | Event TX Log Ram trigger mask                                     
ETXLTRG            |  0x025c  | Event TX Log Ram trigger on value                                 
ETX_CSR            |  0x0200  | Event transmitter control                                         
EV1DBG             |  0x0264  | Event Interface for Segment 1 Debug                               
EV1FRMCTR          |  0x027c  | Frame Event Counter for segment 1 slave                           
EV2DBG             |  0x0268  | Event Interface for Segment 2 Debug                               
EV2FRMCTR          |  0x0280  | Frame Event Counter for segment 2 slave                           
EVDONE_DBG         |  0x0278  | Readback of the segment shared done flags                         
EVENT              |  0x0594  | Event Bus Setup (DiamondX)                                        
EVFRM_DBG          |  0x0274  | Readback of the segment shared frame flags                        
FILT               |  0x0574  | Pre-DDC FIR Filter Coef Tap Data                                  
FILT_CSR           |  0x056c  | Pre-DDC FIR Filter CSR                                            
FILT_P             |  0x0570  | Pre-DDC FIR Filter Coef Tap pointer                               
FPGA_DIAG          |  0x000c  | FieldNames: B0, B1, B2, B3                                        
FPGA_REV           |  0x00fc  | FPGA Revision                                                     
GLBLMODE           |  0x052c  | Global Mode Settings                                              
HBDIG_P2           |  0x0588  | HBDIG PAx-AC-Plus Enable                                          
IPP_LOG_CMP0       |  0x0308  | IPP TLP Log Trigger Compare DW0 (SegZero only)                    
IPP_LOG_CMP1       |  0x030c  | IPP TLP Log Trigger Compare DW1 (SegZero only)                    
IPP_LOG_CMP2       |  0x0310  | IPP TLP Log Trigger Compare DW2 (SegZero only)                    
IPP_LOG_CMP3       |  0x0314  | IPP TLP Log Trigger Compare DW3 (SegZero only)                    
IPP_LOG_CSR        |  0x0300  | IPP TLP Log Capture Setup (SegZero only)                          
IPP_LOG_FILT       |  0x0304  | IPP TLP Log Capture Filter (SegZero only)                         
IPP_LOG_MSK0       |  0x0318  | IPP TLP Log Trigger Mask DW0 (SegZero only)                       
IPP_LOG_MSK1       |  0x031c  | IPP TLP Log Trigger Mask DW1 (SegZero only)                       
IPP_LOG_MSK2       |  0x0320  | IPP TLP Log Trigger Mask DW2 (SegZero only)                       
IPP_LOG_MSK3       |  0x0324  | IPP TLP Log Trigger Mask DW3 (SegZero only)                       
IPP_LOG_PTR        |  0x0328  | IPP TLP Log Read  and amp; Write Addresses (SegZero only)         
IPP_LOG_RDAT       |  0x0330  | IPP TLP Log Read Data (SegZero only)                              
IPP_PKT_ERR        |  0x0334  | IPP Packet Error Status                                           
ITR_CTL            |  0x0144  | Interrupt Control Register                                        
LOOP_CNT           |  0x0518  | Number of loops to run                                            
MEMDAT             |  0x0408  | Memory Read or Write Data                                         
MEMDAT_P           |  0x0404  | Address Location for MEMDAT                                       
MEM_CSR            |  0x0400  | Memory CSR                                                        
MEM_DBG            |  0x0410  | Memory Debug                                                      
MIR_CPUL           |  0x0148  | Memory Request Write Address (lower 32-bits)                      
MIR_CPUU           |  0x014c  | Memory Request Write Address (upper 32-bits)                      
NUM_AVG            |  0x051c  | Number of times to UTP Average                                    
OPA_LOG_CMP0       |  0x0340  | OPA TLP Log Trigger Compare DW0 (SegZero only)                    
OPA_LOG_CMP1       |  0x0344  | OPA TLP Log Trigger Compare DW1 (SegZero only)                    
OPA_LOG_CMP2       |  0x0348  | OPA TLP Log Trigger Compare DW2 (SegZero only)                    
OPA_LOG_CMP3       |  0x034c  | OPA TLP Log Trigger Compare DW3 (SegZero only)                    
OPA_LOG_CSR        |  0x0338  | IPP TLP Log Capture Setup (SegZero only)                          
OPA_LOG_FILT       |  0x033c  | OPA TLP Log Capture Filter (SegZero only)                         
OPA_LOG_MSK0       |  0x0350  | OPA TLP Log Trigger Mask DW0 (SegZero only)                       
OPA_LOG_MSK1       |  0x0354  | OPA TLP Log Trigger Mask DW1 (SegZero only)                       
OPA_LOG_MSK2       |  0x0358  | OPA TLP Log Trigger Mask DW2 (SegZero only)                       
OPA_LOG_MSK3       |  0x035c  | OPA TLP Log Trigger Mask DW3 (SegZero only)                       
OPA_LOG_PTR        |  0x0360  | OPA TLP Log Read  and amp; Write Addresses (SegZero only)         
OPA_LOG_RDAT       |  0x0368  | OPA TLP Log Read Data (SegZero only)                              
OPA_PKT_ERR        |  0x036c  | OPA Packet Error Status                                           
PWRDAT             |  0x0568  | Power Data                                                        
PWRDAT_P           |  0x0564  | Power Data Pointer                                                
PWRHLD             |  0x055c  | Power Data Hold Off ADC Samples                                   
PWRWIN             |  0x0560  | Power Data Window of ADC Sample                                   
REL_CHN            |  0x0304  | Channel specific relay connections                                
REL_CSR            |  0x0300  | Status and Busy                                                   
REL_DLY            |  0x030c  | Analog Settling Time                                              
REL_GBL            |  0x0308  | Global relay connections                                          
RSRC_MSK           |  0x0010  | Resource Mask hydrant                                             
RSRC_MSK_P         |  0x0014  | Resource Mask Hydrant pointer                                     
RSSI               |  0x0558  | Envelope RSSI                                                     
RST                |  0x0104  | Reset Control and Domain Enable                                   
RTC                |  0x026c  | Readback for Run Time Counter                                     
SBUS_LFSR          |  0x0008  | Segbus LFSR test register                                         
SEG0STATS_MAXIOCTR |  0x03fc  | Max infifo and ReadAssembler records                              
SEG0_CTL           |  0x0010  | Segment 0 control register                                        
SEG0_STATL         |  0x0008  | Segment Status (lower 32-bits)                                    
SEG0_STATU         |  0x000c  | Segment Status (upper 32-bits)                                    
SEG_DIAG           |  0x0000  | Tag and Delay Accum value                                         
SLV                |  0x0108  | Master Slave Control (Determines if CH2 is                        
SMP_ADR            |  0x0514  | Sample Address (where to store sample in DDR3                     
SMP_LEN            |  0x0510  | Sample Length                                                     
SQR_BIST_CSR       |  0x0370  | Sequencer RAM Built In Self Test Control and Status (SegZero only)
SQR_BIST_DPTH      |  0x0374  | Sequencer RAM Built In Self Test Depth (SegZero only)             
SQR_BIST_EADR      |  0x0378  | Sequencer RAM Built In Self Test Error Address (SegZero only)     
SQR_BIST_EDAT      |  0x037c  | Sequencer RAM Built In Self Test Error Bits (SegZero only)        
SQR_CSR_ADR        |  0x0384  | Sequencer RAM IP CSR interface address (SegZero only)             
SQR_CSR_DAT        |  0x0388  | Sequencer RAM IP CSR interface data (SegZero only)                
SQR_ERR            |  0x0380  | Sequencer RAM Error Register                                      
SQR_SG0_DPADR      |  0x03f0  | Sequencer RAM Data Port Address (SegZero only)                    
SQR_SG0_DPDAT      |  0x03f4  | Sequencer RAM Data Port Data (SegZero only)                       
START_SEL          |  0x0028  | Start Trigger SyncBus Selection                                   
STAT               |  0x0100  | Global status                                                     
STATUS             |  0x0000  | Module status register                                            
STOP_SEL           |  0x0030  | Stop Trigger SyncBus Selection                                    
SW_DEL             |  0x0218  | DDS SW Delay Value                                                
SYNC               |  0x0508  | SyncSel and Ena for Arm, Start, Stop,                             
SYN_EXT_RCV        |  0x0024  | SyncBus External Receiver On                                      
SYN_INT_RCV        |  0x0020  | SyncBus Interal Receiver On                                       
TAGDELAY           |  0x0004  | Diag 32bit debug register                                         
THRESHOLD1         |  0x0550  | Envelope Threshold 1                                              
THRESHOLD2         |  0x0554  | Envelope Threshold 2                                              
TRG_ANEG           |  0x0578  | Actual Negative Trigger Delay                                     
TRG_APOS           |  0x057c  | Actual PositiveTrigger Delay                                      
TRG_DEL            |  0x0548  | Positive User Trigger Delay                                       
TRG_NEG            |  0x0580  | Negative User Trigger Delay                                       
TRG_POS            |  0x0584  | Positive User Trigger Delay                                       
TUNE_H             |  0x0524  | Tuning Word High Word                                             
TUNE_L             |  0x0520  | Tuning Word Low Word                                              
UTP_TRIG           |  0x0528  | UTP Sync Triggering Count                                         
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/HBDIG/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
