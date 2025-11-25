#!/usr/bin/python3
# Tue Jun 25 15:53:27 2019
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['ADC_CONF']='''

    0x0009:    ADC_CONF - Port/Dist CPLD ADC A Configuration Register

        This register resides in the Port/Dist Module CPLD.  (0x09)
        Minimum MSB Gated clocks required for a write to this register: 1000
        A write to this register will:
        1) Initiate a Convert for read data (Data is not stored in the ADC_DAT)
        2) Update the ADC configuration with the contents of this register.
        A read of this register is the mirror contents of the AD7949 stored in the RF32PD.
        If bit 13 is written to a 0, the actual ADC7949 configuration register will not be updated until bit 13 is written to a 1 again.  The contents
        in this register will update, though.
        A write to this register automatically writes to the ADC twice by the firmware.  (Four times if this was the first write after an initial power
        up)ls
        Back to back writes are not allowed to this register without up to 30uS between write commands.  If the time has not elapsed, the second write
        may not occur. (No damage to the interface or ADC)

        ------+---------------+-------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                     
        ------+---------------+-------------------------------------------------------------------------------------------------
           13 | CONFIG_UPDATE | 0 = keep current configuration settings.                                                        
              |               | 1 = overwrite contents of register. (Suggested)                                                 
        ------+---------------+-------------------------------------------------------------------------------------------------
        12:10 | CHAN_CONFIG   | 0/1 = Bipolar Diff Pairs (data in 2's compl)                                                    
              |               | 2 = Bipolar, Inx reference to COM =Vref/2 (data in 2's compl)                                   
              |               | 3 = Temperature Sensor                                                                          
              |               | 4/5 = Unipolar diff pairs (data in binary)                                                      
              |               | 6 = Unipolar, Inx referenced to COM=GND (data in binary)                                        
              |               | 7 = Unipolar, Inx ref to GND (data in binary) (Suggested)                                       
        ------+---------------+-------------------------------------------------------------------------------------------------
        09:07 | CHAN_SEL      | Input channel selection in binary fashion.                                                      
              |               | 0=IN0, 1=IN1 .... 6=IN6, 7=IN7                                                                  
        ------+---------------+-------------------------------------------------------------------------------------------------
           06 | BANDWIDTH     | 0 = 1/4 of BW, uses an additional series resistor to further bandwidth limit the noise. Maximum 
              |               | throughput must also be reduced to 1/4.                                                         
              |               | 1 = full BW. (Suggested)                                                                        
        ------+---------------+-------------------------------------------------------------------------------------------------
        05:03 | REF_BUF_SEL   | Selection of internal, external, external buffered, and enabling of the on-chip temperature     
              |               | sensor.                                                                                         
              |               | 0-internal ref = 2.5V                                                                           
              |               | 1-internal ref = 4.096V (Suggested)                                                             
        ------+---------------+-------------------------------------------------------------------------------------------------
        02:01 | SEQUENCER     | Allows for scanning channels in an IN0 to IN 7:0 fashion.                                       
              |               | 0 = disable (Suggested)                                                                         
        ------+---------------+-------------------------------------------------------------------------------------------------
           00 | READ_CONFIG   | 0 = (NOT CURRENTLY SUPPORTED) read back current configuration at end of data.                   
              |               | 1 = do not read back contents of configuration. (Suggested)                                     
        ------+---------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CONFIG']='''

    0x0040:    ADC_CONFIG - MSB ADC Configuration Register

        This register resides in the MSB FPGA. Address location: 0x040.
        A write to this register will:
        1) Initiate a Convert for read data (Data is not stored in the MSB_ADC_DATA_REG)
        2) Update the ADC configuration with the contents of this register.
        A read of this register is the mirror contents of the AD7949 stored in the MSB.
        If bit 13 is written to a 0, the actual ADC7949 configuration register will not be updated until bit 13 is written to a 1 again.  The contents
        in this register will update, though.
        A write to this register automatically writes to the ADC twice by the firmware.  (Four times if this was the first write after an initial power
        up)
        Back to back writes are not allowed to this register without 30uS between write commands.  If the time has not elapsed, the second write will
        not occur. (No damage to the interface or ADC)

        ------+-------------+--------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------------------
           13 | UPDATE      | 0 : keep current configuration settings.                                                               
              |             | 1 : overwrite contents of register.                                                                    
        ------+-------------+--------------------------------------------------------------------------------------------------------
        12:10 | CHAN_CFG    | 0,1: Bipolar Diff Pairs (data in 2's compl)                                                            
              |             | 2 : Bipolar, Inx reference to COM =Vref/2 (data in 2's compl)                                          
              |             | 3 : Temperature Sensor                                                                                 
              |             | 4,5 : Unipolar diff pairs (data in binary)                                                             
              |             | 6 : Unipolar, Inx referenced to COM=GND (data in binary)                                               
              |             | 7 : Unipolar, Inx referenced to GND (data in binary)                                                   
        ------+-------------+--------------------------------------------------------------------------------------------------------
        09:07 | CHAN_SEL    | Input channel selection in binary fashion.                                                             
              |             | 0=IN0, 1=IN1 .... 6=IN6, 7=IN7                                                                         
        ------+-------------+--------------------------------------------------------------------------------------------------------
           06 | BANDWIDTH   | 0: one-quarter of BW, uses an additional series resistor to further bandwidth limit the noise. Maximum 
              |             | throughput must also be reduced to one-quarter.                                                        
              |             | 1: full BW.                                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------------------
        05:03 | REF_BUF_SEL | Selection of internal, external, external buffered, and enabling of the on-chip temperature sensor.    
              |             | 0: internal ref = 2.5V                                                                                 
              |             | 1:internal ref = 4.096V                                                                                
        ------+-------------+--------------------------------------------------------------------------------------------------------
        02:01 | SEQUENCER   | Allows for scanning channels in an IN0 to IN 7 to 0 fashion.                                           
              |             | 0 = disable                                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------------------
           00 | READ_CFG    | 0 : (NOT CURRENTLY SUPPORTED) read back current configuration at end of data.                          
              |             | 1 : do not read back contents of configuration.                                                        
        ------+-------------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_DAT']='''

    0x000A:    ADC_DAT - Port/Dist CPLD ADC A Read Data Register

        This register resides in the Port/Dist Module CPLD. (0x0A)
        Minimum MSB Gated clocks required for a write to this register: 1000
        A write to this register will request a sample from the ADC_A then if bit 13 of RF32PD_ADCCONFA is 1, the update to the ADC will occur.
        When reading from this register, the data is only valid if bits 15 + 14 are at a logic high state.

        ------+----------+--------------------------------------------------------------------------
          Bit | Name     | Description                                                              
        ------+----------+--------------------------------------------------------------------------
           15 | SOFTINIT | 1: Software Initialization complete                                      
              |          | 0: need to write to register 0x09 then 0x0A for a proper initialization. 
        ------+----------+--------------------------------------------------------------------------
           14 | DATVAL   | 1 : Data is valid for current sample if bit 15 is set as well            
              |          | 0: Data is not yet valid for current sample                              
        ------+----------+--------------------------------------------------------------------------
        13:00 | DATA     | ADC Data returned when DATVAL and SOFTINIT is asserted                   
        ------+----------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_DATA']='''

    0x0041:    ADC_DATA - MSB ADC Data Sample Register

        This register resides in the MSB FPGA. Address location: 0x041.
        A write to this register will request a sample from the ADC then if bit 13 of MSB_ADC_CONFIG_REG is 1, the update to the ADC will occur.
        When reading from this register, the data is only valid if bits 15 + 14 are at a logic high state.

        ------+-----------------------+--------------------------------------------------------------------------------------------------------
          Bit | Name                  | Description                                                                                            
        ------+-----------------------+--------------------------------------------------------------------------------------------------------
           15 | MSB_ADC_SOFTINIT_DONE | 1: Software Initialization complete                                                                    
              |                       | 0: need to write to register 0x40 then 0x41 twice each for a proper initialization as specified in the 
              |                       | ad7949 spec.  When writing to this register, need to wait for DV (bit[14])                             
        ------+-----------------------+--------------------------------------------------------------------------------------------------------
           14 | MSB_ADC_DATVAL        | 1 : Data is valid for current sample                                                                   
              |                       | 0: Data is not yet valid for current sample                                                            
        ------+-----------------------+--------------------------------------------------------------------------------------------------------
        13:00 | MSB_ADC_DATA          | ADC Data returned when DV is asserted                                                                  
        ------+-----------------------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ANA_MUX']='''

    0x001A:    ANA_MUX - Port CPLD Analog Mux pins

        This register resides in the Port Module CPLD.   (0x1A)
        Only 1 Mux enable should be enabled at any point in time otherwise board contention will occur in rev0 of port module.  -- Minimum MSB Gated
        clocks required for a write to this register: 70

        ------+-------------+-------------------
          Bit | Name        | Description       
        ------+-------------+-------------------
           14 | ANAMUX_C_WE | WE [13:10]        
        ------+-------------+-------------------
           13 | ANAMUX_EN_C | 1: Disable Output 
              |             | 0: Enable Output  
        ------+-------------+-------------------
        12:10 | ANAMUX_A_C  | 0: CH1 Select     
              |             | 1: CH2 Select     
              |             | .....             
              |             | 7: CH8 Select     
        ------+-------------+-------------------
           09 | ANAMUX_B_WE | WE [8:5]          
        ------+-------------+-------------------
           08 | ANAMUX_EN_B | 1: Disable Output 
              |             | 0: Enable Output  
        ------+-------------+-------------------
        07:05 | ANAMUX_A_B  | 0: CH1 Select     
              |             | 1: CH2 Select     
              |             | .....             
              |             | 7: CH8 Select     
        ------+-------------+------------------- 
'''

#################################################################################
registry['help']['reg']['ATTEN']='''

    0x0058:    ATTEN - Attenuator Control

        This register resides in the MSB FPGA. Address location: 0x058.

        ------+-------------+----------------------------------------------------------------------------------
          Bit | Name        | Description                                                                      
        ------+-------------+----------------------------------------------------------------------------------
           13 | ATEN_LE     | Attenuator O_DSA_X_LE will be written                                            
              |             | Where X is determined by ATTEN_SEL field                                         
              |             | Write to 1 to create LE signal, bit is automatically cleared to 0                
        ------+-------------+----------------------------------------------------------------------------------
           12 | ATEN_SEL_WE |                                                                                  
        ------+-------------+----------------------------------------------------------------------------------
        11:08 | ATEN_SEL    | Select which DSA to access.                                                      
              |             | Only values 1 through 4 are valid, connected to output pins. 1 selects DSA1, ... 
              |             | and 4 selects DSA4.                                                              
        ------+-------------+----------------------------------------------------------------------------------
           07 | ATEN_DAT_WE |                                                                                  
        ------+-------------+----------------------------------------------------------------------------------
        06:00 | ATEN_DAT    | Data for Attenuator(s) (DSA_DAT). LSB is 0.25dB - value 0 means 0 dB             
              |             | attenuation, value 0x7F means 31.75dB attenuation.                               
        ------+-------------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BDID']='''

    0x0000:    BDID - MSB ID register reads BOARD ID

        This register resides in the MSB FPGA.   Address location: 0x000

        ------+--------------+-------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                     
        ------+--------------+-------------------------------------------------------------------------------------------------
           14 | MANUFACTURER | 0 - If manufactured by LTX.                                                                     
              |              | 1 - If manufactured by any third party manufacturer.                                            
        ------+--------------+-------------------------------------------------------------------------------------------------
        13:00 | BOARD_ID     | If LTX manufactured:                                                                            
              |              | This data field identifies the board part number.  It contains the 4 middle numbers of the LTX  
              |              | part number.  ie The middle 4 digits of the board part number will be stored in this field.  IE 
              |              | If the board part number is 956-1010-00, the middle digits of 1010 decimal will be stored in    
              |              | this field.                                                                                     
              |              | else if Third Party manufacturer:                                                               
              |              | Bit [13:7] identifies up to 128 different vendors.                                              
              |              | Bit [6:0] vendor specific                                                                       
        ------+--------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BRD_CSR']='''

    0x0009:    BRD_CSR - MSB Board Control and Status Register

        This register resides in the MSB FPGA.   Address location: 0x009

        ------+--------------+--------------------------------------------
          Bit | Name         | Description                                
        ------+--------------+--------------------------------------------
           15 | MSB_FPGA_RST | None                                       
        ------+--------------+--------------------------------------------
           00 | ALL_MOD_RST  | Reset all Modules/CPLDs (Reload and Reset) 
        ------+--------------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DET_ENA']='''

    0x0006:    DET_ENA - Port/Dist CPLD Detect Enable pins

        This register resides in the Port/Dist Module CPLD.  (0x06)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+----------------------------
          Bit | Name     | Description                
        ------+----------+----------------------------
           05 | DETEN_WE | WE [4:0]                   
        ------+----------+----------------------------
           04 | DETECT_5 | NOT Available in Dist CPLD 
        ------+----------+----------------------------
           03 | DETECT_4 | NOT Available in Dist CPLD 
        ------+----------+----------------------------
           02 | DETECT_3 | NOT Available in Dist CPLD 
        ------+----------+----------------------------
           01 | DETECT_2 | None                       
        ------+----------+----------------------------
           00 | DETECT_1 | None                       
        ------+----------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['DIGIPOT0']='''

    0x0018:    DIGIPOT0 - Port CPLD Digital Potentiometer 0 Register

        (0x18)
        A write to this register will update potentiometer 0 with the contents of this register. A read is the mirror contents stored in the CPLD.
        Minimum MSB Gated clocks required for a write to this register: 6500

        ------+--------------+-------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                     
        ------+--------------+-------------------------------------------------------------------------------------------------
           09 | DP0_RDACBIT  | RDAC sub-address select bit                                                                     
              |              | 1 : Channel 2, 0 : Channel 1                                                                    
        ------+--------------+-------------------------------------------------------------------------------------------------
           08 | DP0_SHUTDOWN | 1: Shutdown causes an open circuit at Terminal A while shorting the wiper to Terminal B. This   
              |              | operation yields almost 0 ohm in rheostat mode or 0 V in potentiometer mode. It does not change 
              |              | the contents of the wiper register.                                                             
        ------+--------------+-------------------------------------------------------------------------------------------------
        07:00 | DP0_SCALE    | Data Byte to write to digital Potentiometer                                                     
              |              | 0xFF : Full Scale 0x80 : Mid Scale 0x00 : Zero Scale                                            
        ------+--------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIGIPOT1']='''

    0x0019:    DIGIPOT1 - Port CPLD Digital Potentiometer 1 Register

        (0x19)
        A write to this register will update potentiometer 1 with the contents of this register. A read is the mirror contents stored in the CPLD.
        Minimum MSB Gated clocks required for a write to this register: 6500

        ------+--------------+-------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                     
        ------+--------------+-------------------------------------------------------------------------------------------------
           09 | DP1_RDACBIT  | RDAC sub-address select bit                                                                     
              |              | 1 : Channel 2, 0 : Channel 1                                                                    
        ------+--------------+-------------------------------------------------------------------------------------------------
           08 | DP1_SHUTDOWN | 1: Shutdown causes an open circuit at Terminal A while shorting the wiper to Terminal B. This   
              |              | operation yields almost 0 ohm in rheostat mode or 0 V in potentiometer mode. It does not change 
              |              | the contents of the wiper register.                                                             
        ------+--------------+-------------------------------------------------------------------------------------------------
        07:00 | DP1_SCALE    | Data Byte to write to digital Potentiometer                                                     
              |              | 0xFF : Full Scale 0x80 : Mid Scale 0x00 : Zero Scale                                            
        ------+--------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSA_CH']='''

    0x0054:    DSA_CH - DSA Data Register

        This register resides in the MSB FPGA. Address location: 0x054. This is a shadow register containing data written to individual DSA devices on
        the modules or the MSB itself. DSA_CH_P register ADR field selects which DSA data to access. Also, reading the DSA_CH register takes 2 read
        commands. Each ATTEN register has capacity to access 16 DSA devices. It supports the ATTEN_ATEN_SEL and ATTEN_ATEN_DAT fields being written
        independently. It supports broadcast writes to multiple modules simultaneously.

        ------+-------+------------------------------------------------------------------------------
          Bit | Name  | Description                                                                  
        ------+-------+------------------------------------------------------------------------------
        06:00 | DAT   | Data written to DSA pointed to by DSA_CH_P_ADR field. Data is only stored    
              |       | when the ATTEN_LE bit is true in the register write data field. Note this is 
              |       | read only.                                                                   
        ------+-------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DSA_CH_P']='''

    0x0052:    DSA_CH_P - DSA Data pointer Register

        This register resides in the MSB FPGA. Address location: 0x052.

        ------+-------+--------------------------------------------------------------------------
          Bit | Name  | Description                                                              
        ------+-------+--------------------------------------------------------------------------
        07:00 | ADR   | Address of DSA_CH ram where:                                             
              |       | 3:0: identifies which DSA to access. 0 selects DSA1, 1 selects DSA2 etc. 
              |       | 7:4: identifies the CPLD port 0-7 as well as MSB.                        
              |       | 0-7 for CPLD module 0-7 respectively,                                    
              |       | 8 for MSB,                                                               
              |       | 9-15 RESERVED                                                            
        ------+-------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['D_IN_MODE']='''

    0x000C:    D_IN_MODE - Dist CPLD input mode pins

        This register resides in the Dist Module CPLD. (0x0C)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           07 | SW116_WE |              
        ------+----------+--------------
           06 | SW116    | None         
        ------+----------+--------------
           05 | SW115_WE |              
        ------+----------+--------------
           04 | SW115    | None         
        ------+----------+--------------
           03 | SW112_WE |              
        ------+----------+--------------
           02 | SW112    | None         
        ------+----------+--------------
           01 | SW111_WE |              
        ------+----------+--------------
           00 | SW111    | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['D_OUT_MODE1']='''

    0x000D:    D_OUT_MODE1 - Dist CPLD output mode1 pins

        This register resides in the Dist Module CPLD.  (0x0D)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           13 | SW129_WE |              
        ------+----------+--------------
           12 | SW129    | None         
        ------+----------+--------------
           11 | J1_WE    | WE [10:8]    
        ------+----------+--------------
           10 | SW125    | None         
        ------+----------+--------------
           09 | SW126    | None         
        ------+----------+--------------
           08 | SW128    | None         
        ------+----------+--------------
           05 | SW134_WE |              
        ------+----------+--------------
           04 | SW134    | None         
        ------+----------+--------------
           03 | J2_WE    | WE [2:0]     
        ------+----------+--------------
           02 | SW130    | None         
        ------+----------+--------------
           01 | SW131    | None         
        ------+----------+--------------
           00 | SW133    | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['D_OUT_MODE2']='''

    0x000E:    D_OUT_MODE2 - Dist CPLD output mode2 pins

        This register resides in the Dist Module CPLD. (0x0E)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           13 | SW139_WE |              
        ------+----------+--------------
           12 | SW139    | None         
        ------+----------+--------------
           11 | J3_WE    | WE [10:8]    
        ------+----------+--------------
           10 | SW135    | None         
        ------+----------+--------------
           09 | SW136    | None         
        ------+----------+--------------
           08 | SW138    | None         
        ------+----------+--------------
           05 | SW144_WE |              
        ------+----------+--------------
           04 | SW144    | None         
        ------+----------+--------------
           03 | J4_WE    | WE [2:0]     
        ------+----------+--------------
           02 | SW140    | None         
        ------+----------+--------------
           01 | SW141    | None         
        ------+----------+--------------
           00 | SW143    | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['EEPROM_REV']='''

    0x0001:    EEPROM_REV - MSB EEProm and FPGA Revision Register

        This register resides in the MSB FPGA.   Address location: 0x001

        ------+----------------+-------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                     
        ------+----------------+-------------------------------------------------------------------------------------------------
        15:08 | FPGA_REV       | None                                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------
           07 | BRD_I2C_RD_DAT | None                                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------
           02 | BRD_I2C_WR_EN  | I2C write enable for board ID EEprom and thermometer.                                           
              |                | 0 - Write Disabled                                                                              
              |                | 1 - Write Enabled                                                                               
              |                | Note: The output signal must be inverted in the FPGA.                                           
        ------+----------------+-------------------------------------------------------------------------------------------------
           01 | BRD_I2C_SCLK   | I2C serial clock for board ID EEprom and thermometer.  Must write alternating 1 and 0 to clock  
              |                | devices.  See bit 0.                                                                            
        ------+----------------+-------------------------------------------------------------------------------------------------
           00 | BRD_I2C_WR_DAT | I2C write data for the boards ID EEprom and thermometer.  See device specs for details.   Atmel 
              |                | AT24C164, 2Kx8 EEProm and Maxim DS1621 temperature sensor.                                      
              |                | When read, bit value is derived from the register, not the serial device.  See bit 07 in this   
              |                | register                                                                                        
        ------+----------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['INVENTORY']='''

    0x001F:    INVENTORY - !-Internal Use Only-! Port/Dist Inventory EEPROM Register

        !!!!! FOR LTXC INTERNAL USE - DEBUG ONLY !!!!!
        Minimum MSB Gated clocks required for a write to this register: 70 (0x1F)
        Writes to this register should be made only from the MSB FPGA generated via writes to registers 0x10-0x17 in the MSB register map.
        Direct writes or reads to/from this register are for debug use only by LTXC.
        !!!!! FOR LTXC INTERNAL USE - DEBUG ONLY !!!!!

        ------+------------+------------------------------------------------------
          Bit | Name       | Description                                          
        ------+------------+------------------------------------------------------
           01 | EEPROM_SCL | Serial clock to Inventory EEPROM - LTXC Internal use 
        ------+------------+------------------------------------------------------
           00 | EEROM_SDA  | Serial Data to Inventory EEPROM - LTXC Internal use  
        ------+------------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['JTAG_OVER']='''

    0x0038:    JTAG_OVER - CPLD JTAG Chain Override Register

        Override register to allow for remote programming via the JTAG chain of the CPLDs in the modules initiated by the CPU/SBC bus.
        This register resides in the MSB FPGA. Address location: 0x038.

        ------+-------+--------------------------------------------------------
          Bit | Name  | Description                                            
        ------+-------+--------------------------------------------------------
           07 | ENA   | 1:FPGA is driving JTAG chain.                          
              |       | 0:FPGA is tri-stating all pins connected to JTAG chain 
        ------+-------+--------------------------------------------------------
           03 | TDI   | Data input to CPLD JTAG chain.                         
        ------+-------+--------------------------------------------------------
           02 | TDO   | Data output from CPLD JTAG chain.                      
        ------+-------+--------------------------------------------------------
           01 | TMS   | Mode Select input to CPLD JTAG chain.                  
        ------+-------+--------------------------------------------------------
           00 | TCK   | Clock input to CPLD JTAG chain.                        
        ------+-------+-------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD0_BASE_ADDR']='''

    0x0100:    MOD0_BASE_ADDR - Module 0 Read/Write 32 Address Space Offset

        |Format       |SW Addr   |HW Addr     |HW Name                        |SW Name                        |Description                                       |
        |             |(dec)     |(hex)       |                               |                               |                                                  |
        |FMTBIG       |256       |0100        |MOD0_BASE_ADDR                 |MOD0_BASE_ADDR                 |Module 0 Rd/Wr Base Address                       |
        No register resides in the MSB FPGA. Address location: 0x100 through 0x11F
        Registers are used for writing to or reading from module 0 CPLD.  (in x-system) A read or write to SBC 0x100 accesses module 0 physical location
        0x00, to SBC 0x101 to module 0 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD0_CLKCNTS']='''

    0x00C8:    MOD0_CLKCNTS - Module 0 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0C8.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD0_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD0_CLKCNTV']='''

    0x00C0:    MOD0_CLKCNTV - Module 0 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C0.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD0_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD0_EEPROM']='''

    0x0010:    MOD0_EEPROM - Module 0 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA.   Address location:0x010

        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           07 | M0I2CRDAT | MOD0_I2C_READ_DATA                                                                               
        ------+-----------+--------------------------------------------------------------------------------------------------
           01 | M0I2CSCLK | MOD0_I2C_SCLK:                                                                                   
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 
              |           | 0.                                                                                               
        ------+-----------+--------------------------------------------------------------------------------------------------
           00 | M0I2CWDAT | MOD0_I2C_WRITE_DATA:                                                                             
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8   
              |           | EEProm and Maxim DS1621 temperature sensor.                                                      
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this    
              |           | register                                                                                         
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD1_BASE_ADDR']='''

    0x0120:    MOD1_BASE_ADDR - Module 1 Read/Write 32 Address Space Offset

        No register resides in the MSB FPGA. Address location: 0x120 through 0x13F
        Registers are used for writing to or reading from module 1 CPLD.  (in x-sys) A read or write to SBC 0x120 accesses module 1 physical location
        0x00, to SBC 0x121 to module 1 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD1_CLKCNTS']='''

    0x00C9:    MOD1_CLKCNTS - Module 1 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0C9.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD1_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD1_CLKCNTV']='''

    0x00C1:    MOD1_CLKCNTV - Module 1 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C1.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD1_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD1_EEPROM']='''

    0x0011:    MOD1_EEPROM - Module 1 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA.   Address location: 0x011

        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           07 | M1I2CRDAT | MOD1_I2C_READ_DATA                                                                               
        ------+-----------+--------------------------------------------------------------------------------------------------
           01 | M1I2CSCLK | MOD1_I2C_SCLK:                                                                                   
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 
              |           | 0.                                                                                               
        ------+-----------+--------------------------------------------------------------------------------------------------
           00 | M1I2CWDAT | MOD1_I2C_WRITE_DATA:                                                                             
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8   
              |           | EEProm and Maxim DS1621 temperature sensor.                                                      
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this    
              |           | register                                                                                         
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD2_BASE_ADDR']='''

    0x0140:    MOD2_BASE_ADDR - Module 2 Read/Write 32 Address Space Offset

        No register resides in the MSB FPGA. Address location: 0x140 through 0x15F
        Registers are used for writing to or reading from module 2 CPLD.  (in x-sys) A read or write to SBC 0x140 accesses module 2 physical location
        0x00, to SBC 0x141 to module 2 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD2_CLKCNTS']='''

    0x00CA:    MOD2_CLKCNTS - Module 2 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0CA.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD2_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD2_CLKCNTV']='''

    0x00C2:    MOD2_CLKCNTV - Module 2 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C2.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD2_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD2_EEPROM']='''

    0x0012:    MOD2_EEPROM - Module 2 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA.   Address location: 0x012.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           07 | M2I2CRDAT | MOD2_I2C_READ_DATA                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | M2I2CSCLK | MOD2_I2C_SCLK:                                                                                            
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 0.       
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | M2I2CWDAT | MOD2_I2C_WRITE_DATA:                                                                                      
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8 EEProm and 
              |           | Maxim DS1621 temperature sensor.                                                                          
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this register    
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD3_BASE_ADDR']='''

    0x0160:    MOD3_BASE_ADDR - Module 3 Read/Write 32 Address Space Offset

        |Format       |SW Addr   |HW Addr     |HW Name                        |SW Name                        |Description                                       |
        |             |(dec)     |(hex)       |                               |                               |                                                  |
        |FMTBIG       |352       |0160        |MOD3_BASE_ADDR                 |MOD3_BASE_ADDR                 |Module 3 Rd/Wr Base Address                       |
        No register resides in the MSB FPGA. Address location: 0x160 through 0x17F
        Registers are used for writing to or reading from module 3 CPLD.  (in x-sys) A read or write to SBC 0x160 accesses module 3 physical location
        0x00, to SBC 0x161 to module 3 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD3_CLKCNTS']='''

    0x00CB:    MOD3_CLKCNTS - Module 3 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0CB.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD3_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD3_CLKCNTV']='''

    0x00C3:    MOD3_CLKCNTV - Module 3 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C3.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD3_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD3_EEPROM']='''

    0x0013:    MOD3_EEPROM - Module 3 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA. Address location: 0x013.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           07 | M3I2CRDAT | MOD3_I2C_READ_DATA                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | M3I2CSCLK | MOD3_I2C_SCLK:                                                                                            
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 0.       
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | M3I2CWDAT | MOD3_I2C_WRITE_DATA:                                                                                      
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8 EEProm and 
              |           | Maxim DS1621 temperature sensor.                                                                          
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this register    
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD4_BASE_ADDR']='''

    0x0180:    MOD4_BASE_ADDR - Module 4 Read/Write 32 Address Space Offset

        No register resides in the MSB FPGA. Address location: 0x180 through 0x19F
        Registers are used for writing to or reading from module 4 CPLD.  (in x-sys) A read or write to SBC 0x180 accesses module 4 physical location
        0x00, to SBC 0x181 to module 4 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD4_CLKCNTS']='''

    0x00CC:    MOD4_CLKCNTS - Module 4 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0CC.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD4_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD4_CLKCNTV']='''

    0x00C4:    MOD4_CLKCNTV - Module 4 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C4.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD4_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD4_EEPROM']='''

    0x0014:    MOD4_EEPROM - Module 4 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA. Address location: 0x014.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           07 | M4I2CRDAT | MOD4_I2C_READ_DATA                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | M4I2CSCLK | MOD4_I2C_SCLK:                                                                                            
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 0.       
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | M4I2CWDAT | MOD4_I2C_WRITE_DATA:                                                                                      
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8 EEProm and 
              |           | Maxim DS1621 temperature sensor.                                                                          
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this register    
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD5_BASE_ADDR']='''

    0x01A0:    MOD5_BASE_ADDR - Module 5 Read/Write 32 Address Space Offset

        No register resides in the MSB FPGA. Address location: 0x1A0 through 0x1BF
        Registers are used for writing to or reading from module 5 CPLD.  (in x-sys) A read or write to SBC 0x1A0 accesses module 5 physical location
        0x0, to SBC 0x1A1 to module 5 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD5_CLKCNTS']='''

    0x00CD:    MOD5_CLKCNTS - Module 5 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0CD.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD5_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD5_CLKCNTV']='''

    0x00C5:    MOD5_CLKCNTV - Module 5 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C4.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD5_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD5_EEPROM']='''

    0x0015:    MOD5_EEPROM - Module 5 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA. Address location: 0x015.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           07 | M5I2CRDAT | MOD5_I2C_READ_DATA                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | M5I2CSCLK | MOD5_I2C_SCLK:                                                                                            
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 0.       
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | M5I2CWDAT | MOD5_I2C_WRITE_DATA:                                                                                      
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8 EEProm and 
              |           | Maxim DS1621 temperature sensor.                                                                          
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this register    
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD6_BASE_ADDR']='''

    0x01C0:    MOD6_BASE_ADDR - Module 6 Read/Write 32 Address Space Offset

        No register resides in the MSB FPGA. Address location: 0x1C0 through 0x1DF
        Registers are used for writing to or reading from module 6 CPLD.  (in x-sys) A read or write to SBC 0x1C0 accesses module 6 physical location
        0x0, to SBC 0x1C1 to module 6 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD6_CLKCNTS']='''

    0x00CE:    MOD6_CLKCNTS - Module 6 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0CE.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD6_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD6_CLKCNTV']='''

    0x00C6:    MOD6_CLKCNTV - Module 6 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C6.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD6_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD6_EEPROM']='''

    0x0016:    MOD6_EEPROM - Module 6 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA. Address location: 0x016.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           07 | M6I2CRDAT | MOD6_I2C_READ_DATA                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | M6I2CSCLK | MOD6_I2C_SCLK                                                                                             
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 0.       
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | M6I2CWDAT | MOD6_I2C_WRITE_DATA                                                                                       
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8 EEProm and 
              |           | Maxim DS1621 temperature sensor.                                                                          
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this register    
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD7_BASE_ADDR']='''

    0x01E0:    MOD7_BASE_ADDR - Module 7 Read/Write 32 Address Space Offset

        No register resides in the MSB FPGA. Address location: 0x1E0 through 0x1FF
        Registers are used for writing to or reading from module 7 CPLD.  (in x-sys)A read or write to SBC 0x1E0 accesses module 7 physical location
        0x0, to SBC 0x1E1 to module 7 physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD7_CLKCNTS']='''

    0x00CF:    MOD7_CLKCNTS - Module 7 Clock Count Status

        This register resides in the MSB FPGA. Address location: 0x0CF.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
        15:00 | MOD7_CLKCNTS | Number of 33MHz clock ticks remaining to be sent to the module CPLD. 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD7_CLKCNTV']='''

    0x00C7:    MOD7_CLKCNTV - Module 7 Clock Count Value

        This register resides in the MSB FPGA. Address location: 0x0C7.

        ------+--------------+------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------
        15:00 | MOD7_CLKCNTV | Number of 33MHz clock ticks to send to the module on every write command to the module CPLD prior to 
              |              | removing the clock to the CPLD.  Allows for slow external peripherals to complete prior to removing  
              |              | the clock.  (default 195uS)                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MOD7_EEPROM']='''

    0x0017:    MOD7_EEPROM - Module 7 CPLD REV and Inventory ID PROM

        This register resides in the MSB FPGA. Address location:0x017.

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           07 | M7I2CRDAT | MOD7_I2C_READ_DATA                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           01 | M7I2CSCLK | MOD7_I2C_SCLK                                                                                             
              |           | I2C serial clock for board ID EEprom.  Must write alternating 1 and 0 to clock devices.  See bit 0.       
        ------+-----------+-----------------------------------------------------------------------------------------------------------
           00 | M7I2CWDAT | MOD7_I2C_WRITE_DATA                                                                                       
              |           | I2C write data for the boards ID EEprom.  See device specs for details.   Atmel AT24C164, 2Kx8 EEProm and 
              |           | Maxim DS1621 temperature sensor.                                                                          
              |           | When read, bit value is derived from the register, not the serial device.  See bit 07 in this register    
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD_ALL_STAT']='''

    0x00D0:    MOD_ALL_STAT - Module (all 8) Clock Status Register

        This register resides in the MSB FPGA. Address location: 0x0D0.

        ------+-----------------+-----------------------------------------------------
          Bit | Name            | Description                                         
        ------+-----------------+-----------------------------------------------------
           07 | MOD7_CLK_ACTIVE | 1- Module 7 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           06 | MOD6_CLK_ACTIVE | 1- Module 6 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           05 | MOD5_CLK_ACTIVE | 1- Module 5 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           04 | MOD4_CLK_ACTIVE | 1- Module 4 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           03 | MOD3_CLK_ACTIVE | 1- Module 3 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           02 | MOD2_CLK_ACTIVE | 1- Module 2 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           01 | MOD1_CLK_ACTIVE | 1- Module 1 has an active clock, 0- no active clock 
        ------+-----------------+-----------------------------------------------------
           00 | MOD0_CLK_ACTIVE | 1- Module 0 has an active clock, 0- no active clock 
        ------+-----------------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOD_BWR_BASE']='''

    0x00E0:    MOD_BWR_BASE - Module Broadcast Write 32 Address Offset

        No register resides in the MSB FPGA. Address location: 0x0E0-0x0FF
        Registers are used for simultaneously writing to 1 or more modules the same data to the same address within each of the module's CPLDs.  Modules
        have physical address space 0x00 through 0x1F.  A write to SBC 0x0E0 read or writes to module physical location 0x00, to SBC 0x0E1 writes to
        module physical location 0x01, etc.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        15:00 | UNUSED | None         
        ------+--------+-------------- 
'''

#################################################################################
registry['help']['reg']['MOD_BWR_CFG']='''

    0x00DF:    MOD_BWR_CFG - MSB Write Select for Module Broadcast Register

        This register resides in the MSB FPGA. Address location: 0x0DF.

        ------+--------------+------------------------------------------------------
          Bit | Name         | Description                                          
        ------+--------------+------------------------------------------------------
           07 | MOD7_BWR_SEL | 1 : Select Module CPLD 7 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           06 | MOD6_BWR_SEL | 1 : Select Module CPLD 6 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           05 | MOD5_BWR_SEL | 1 : Select Module CPLD 5 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           04 | MOD4_BWR_SEL | 1 : Select Module CPLD 4 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           03 | MOD3_BWR_SEL | 1 : Select Module CPLD 3 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           02 | MOD2_BWR_SEL | 1 : Select Module CPLD 2 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           01 | MOD1_BWR_SEL | 1 : Select Module CPLD 1 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------
           00 | MOD0_BWR_SEL | 1 : Select Module CPLD 0 for a broadcast write cycle 
        ------+--------------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PWR_ENA']='''

    0x0008:    PWR_ENA - Port/Dist CPLD Power Enable pins

        This register resides in the Port/Dist Module CPLD. (0x08)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+-----------------+----------------------------
          Bit | Name            | Description                
        ------+-----------------+----------------------------
           09 | POWER_10V_LO_WE |                            
        ------+-----------------+----------------------------
           08 | POWER_10V_LO    | NOT Available in Dist CPLD 
        ------+-----------------+----------------------------
           07 | POWER_10V_IF_WE |                            
        ------+-----------------+----------------------------
           06 | POWER_10V_IF    | NOT Available in Dist CPLD 
        ------+-----------------+----------------------------
           05 | POWER_4P5V_WE   |                            
        ------+-----------------+----------------------------
           04 | POWER_4P5V      | NOT Available in Dist CPLD 
        ------+-----------------+----------------------------
           03 | POWER_8V_WE     |                            
        ------+-----------------+----------------------------
           02 | POWER_8V        | NOT Available in Dist CPLD 
        ------+-----------------+----------------------------
           01 | POWER_10V_WE    |                            
        ------+-----------------+----------------------------
           00 | POWER_10V       | Also (_LNA)                
        ------+-----------------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['P_P11P5_SW_CTRL']='''

    0x001B:    P_P11P5_SW_CTRL - Port CPLD P11P5_SW_CTRL

        This register resides in the Port/Dist Module CPLD. (0x1B)
        Only 1 Mux enable should be enabled at any point in time otherwise board contention will occur in rev0 of port module. -- Minimum MSB Gated
        clocks required for a write to this register: 70

        ------+----------+------------------------
          Bit | Name     | Description            
        ------+----------+------------------------
           01 | P11P5_WE |                        
        ------+----------+------------------------
           00 | P11P5    | 1: Drive 1  0: Drive 0 
        ------+----------+------------------------ 
'''

#################################################################################
registry['help']['reg']['REV_RESET']='''

    0x0001:    REV_RESET - Port/Dist CPLD Revision and Reset Register

        This register resides in the Port/Dist Module CPLD.  (0x01)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+-----------+---------------------------------------------------------------------
          Bit | Name      | Description                                                         
        ------+-----------+---------------------------------------------------------------------
           15 | RESET     | 1: If write 1, Hard Reset of entire cpld will occur (self clearing) 
        ------+-----------+---------------------------------------------------------------------
           14 | UFMCLK_WE |                                                                     
        ------+-----------+---------------------------------------------------------------------
           13 | UFMCLK    | 0=UFM Clock OFF, 1=UFM Clock ON                                     
        ------+-----------+---------------------------------------------------------------------
        10:08 | MODREV    | 0=Dist Module, 1=Port Module                                        
        ------+-----------+---------------------------------------------------------------------
        07:00 | REV       | Revision of the CPLD                                                
        ------+-----------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH0']='''

    0x0030:    SWITCH0 - MSB Switch outputs register 0

        This register resides in the MSB FPGA. Address location: 0x030.

        ------+------------------------------+--------------
          Bit | Name                         | Description  
        ------+------------------------------+--------------
           14 | CTRL_PMD_U23_SW223_FLT_IN_WE | WE [13:12]   
        ------+------------------------------+--------------
           13 | CTRL_PMD_U23_SW223_V2_FLT_IN | None         
        ------+------------------------------+--------------
           12 | CTRL_PMD_U23_SW223_V1_FLT_IN | None         
        ------+------------------------------+--------------
           10 | CTRL_PMC_U20_SW220_FLT_IN_WE | WE [9:8]     
        ------+------------------------------+--------------
           09 | CTRL_PMC_U20_SW220_V2_FLT_IN | None         
        ------+------------------------------+--------------
           08 | CTRL_PMC_U20_SW220_V1_FLT_IN | None         
        ------+------------------------------+--------------
           06 | CTRL_PMB_U18_SW218_FLT_IN_WE | WE [5:4]     
        ------+------------------------------+--------------
           05 | CTRL_PMB_U18_SW218_V2_FLT_IN | None         
        ------+------------------------------+--------------
           04 | CTRL_PMB_U18_SW218_V1_FLT_IN | None         
        ------+------------------------------+--------------
           02 | CTRL_PMA_U16_SW216_FLT_IN_WE | WE [1:0]     
        ------+------------------------------+--------------
           01 | CTRL_PMA_U16_SW216_V2_FLT_IN | None         
        ------+------------------------------+--------------
           00 | CTRL_PMA_U16_SW216_V1_FLT_IN | None         
        ------+------------------------------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH1']='''

    0x0031:    SWITCH1 - MSB Switch outputs register 1

        This register resides in the MSB FPGA. Address location:0x031.

        ------+-----------------------+--------------
          Bit | Name                  | Description  
        ------+-----------------------+--------------
           15 | CTRL_SPDT_U8_SW208_WE |              
        ------+-----------------------+--------------
           14 | CTRL_SPDT_U8_SW208    | None         
        ------+-----------------------+--------------
           13 | CTRL_SPDT_U6_SW206_WE |              
        ------+-----------------------+--------------
           12 | CTRL_SPDT_U6_SW206    | None         
        ------+-----------------------+--------------
           11 | CTRL_SPDT_U4_SW204_WE |              
        ------+-----------------------+--------------
           10 | CTRL_SPDT_U4_SW204    | None         
        ------+-----------------------+--------------
           09 | CTRL_SPDT_U3_SW203_WE |              
        ------+-----------------------+--------------
           08 | CTRL_SPDT_U3_SW203    | None         
        ------+-----------------------+--------------
           04 | CTRL_SP4T_U1_SW201_WE | WE [3:2]     
        ------+-----------------------+--------------
           03 | CTRL_SP4T_U1_SW201_V2 | None         
        ------+-----------------------+--------------
           02 | CTRL_SP4T_U1_SW201_V1 | None         
        ------+-----------------------+--------------
           01 | CTRL_SPDT_U2_SW202_WE |              
        ------+-----------------------+--------------
           00 | CTRL_SPDT_U2_SW202    | None         
        ------+-----------------------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH2']='''

    0x0032:    SWITCH2 - MSB Switch outputs register 2

        This register resides in the MSB FPGA. Address location: 0x032.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH3']='''

    0x0033:    SWITCH3 - MSB Switch outputs register 3

        This register resides in the MSB FPGA. Address location: 0x033.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH4']='''

    0x0034:    SWITCH4 - MSB Switch outputs register 4

        This register resides in the MSB FPGA. Address location: 0x034.

        ------+-------------------------------+--------------
          Bit | Name                          | Description  
        ------+-------------------------------+--------------
           14 | CTRL_PMD_WE                   | WE [13:12]   
        ------+-------------------------------+--------------
           13 | CTRL_PMD_U24_SW224_V2_FLT_OUT | None         
        ------+-------------------------------+--------------
           12 | CTRL_PMD_U24_SW224_V1_FLT_OUT | None         
        ------+-------------------------------+--------------
           10 | CTRL_PMC_WE                   | WE [9:8]     
        ------+-------------------------------+--------------
           09 | CTRL_PMC_U22_SW222_V2_FLT_OUT | None         
        ------+-------------------------------+--------------
           08 | CTRL_PMC_U22_SW222_V1_FLT_OUT | None         
        ------+-------------------------------+--------------
           06 | CTRL_PMB_WE                   | WE [5:4]     
        ------+-------------------------------+--------------
           05 | CTRL_PMB_U19_SW219_V2_FLT_OUT | None         
        ------+-------------------------------+--------------
           04 | CTRL_PMB_U19_SW219_V1_FLT_OUT | None         
        ------+-------------------------------+--------------
           02 | CTRL_PMA_WE                   | WE [1:0]     
        ------+-------------------------------+--------------
           01 | CTRL_PMA_U17_SW217_V2_FLT_OUT | None         
        ------+-------------------------------+--------------
           00 | CTRL_PMA_U17_SW217_V1_FLT_OUT | None         
        ------+-------------------------------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_A']='''

    0x0010:    SWITCH_A - Port CPLD Switch A control

        This register resides in the Port Module CPLD.  (0x10)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+-------------+--------------
          Bit | Name        | Description  
        ------+-------------+--------------
           09 | NOISE_ON_WE |              
        ------+-------------+--------------
           08 | NOISE_ON    | None         
        ------+-------------+--------------
           07 | SWA_1_WE    | WE [6:4]     
        ------+-------------+--------------
           06 | SW01        | None         
        ------+-------------+--------------
           05 | SW15        | None         
        ------+-------------+--------------
           04 | SW16        | None         
        ------+-------------+--------------
           03 | SWA_0_WE    | WE [2:0]     
        ------+-------------+--------------
           02 | SW10        | None         
        ------+-------------+--------------
           01 | SW17        | None         
        ------+-------------+--------------
           00 | SW18        | None         
        ------+-------------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_B']='''

    0x0011:    SWITCH_B - Port CPLD Switch B control

        This register resides in the Port Module CPLD.  (0x11)

        ------+---------+--------------
          Bit | Name    | Description  
        ------+---------+--------------
           11 | GRP_WE  | WE [10:8]    
        ------+---------+--------------
           10 | SW11    | None         
        ------+---------+--------------
           09 | SW12    | None         
        ------+---------+--------------
           08 | SW19    | None         
        ------+---------+--------------
           07 | SW09_WE |              
        ------+---------+--------------
           06 | SW09    | None         
        ------+---------+--------------
           05 | SW02_WE |              
        ------+---------+--------------
           04 | SW02    | None         
        ------+---------+--------------
           03 | SW08_WE |              
        ------+---------+--------------
           02 | SW08    | None         
        ------+---------+--------------
           01 | SW04_WE |              
        ------+---------+--------------
           00 | SW04    | None         
        ------+---------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_C']='''

    0x0012:    SWITCH_C - Port CPLD Switch C control

        This register resides in the Port Module CPLD.  (0x12)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           15 | SWC_3_WE | WE [14:12]   
        ------+----------+--------------
           14 | SW20     | None         
        ------+----------+--------------
           13 | SW21     | None         
        ------+----------+--------------
           12 | SW22     | None         
        ------+----------+--------------
           11 | SWC_2_WE | WE [10:8]    
        ------+----------+--------------
           10 | SW23     | None         
        ------+----------+--------------
           09 | SW24     | None         
        ------+----------+--------------
           08 | SW25     | None         
        ------+----------+--------------
           07 | SWC_1_WE | WE [6:4]     
        ------+----------+--------------
           06 | SW26     | None         
        ------+----------+--------------
           05 | SW27     | None         
        ------+----------+--------------
           04 | SW28     | None         
        ------+----------+--------------
           03 | SWC_0_WE | WE [2:0]     
        ------+----------+--------------
           02 | SW29     | None         
        ------+----------+--------------
           01 | SW30     | None         
        ------+----------+--------------
           00 | SW31     | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_D']='''

    0x0013:    SWITCH_D - Port CPLD Switch D control

        This register resides in the Port Module CPLD.  (0x13)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+---------+--------------
          Bit | Name    | Description  
        ------+---------+--------------
           05 | SW32_WE |              
        ------+---------+--------------
           04 | SW32    | None         
        ------+---------+--------------
           03 | SW33_WE |              
        ------+---------+--------------
           02 | SW33    | None         
        ------+---------+--------------
           01 | SW34_WE |              
        ------+---------+--------------
           00 | SW34    | None         
        ------+---------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_E']='''

    0x0014:    SWITCH_E - Port CPLD Switch E control

        This register resides in the Port Module CPLD.  (0x14)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+---------+--------------
          Bit | Name    | Description  
        ------+---------+--------------
           15 | SW35_WE |              
        ------+---------+--------------
           14 | SW35    | None         
        ------+---------+--------------
           13 | SW36_WE |              
        ------+---------+--------------
           12 | SW36    | None         
        ------+---------+--------------
           11 | SW37_WE |              
        ------+---------+--------------
           10 | SW37    | None         
        ------+---------+--------------
           09 | SW38_WE |              
        ------+---------+--------------
           08 | SW38    | None         
        ------+---------+--------------
           07 | SW07_WE |              
        ------+---------+--------------
           06 | SW07    | None         
        ------+---------+--------------
           05 | SW06_WE |              
        ------+---------+--------------
           04 | SW06    | None         
        ------+---------+--------------
           03 | SW05_WE |              
        ------+---------+--------------
           02 | SW05    | None         
        ------+---------+--------------
           01 | SW03_WE |              
        ------+---------+--------------
           00 | SW03    | None         
        ------+---------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_F']='''

    0x0015:    SWITCH_F - Port  CPLD Switch F control

        This register resides in the Port Module CPLD.  (0x15)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           13 | SWF_3_WE | WE [12:11]   
        ------+----------+--------------
           12 | SW39_V1  | None         
        ------+----------+--------------
           11 | SW40_V1  | None         
        ------+----------+--------------
           10 | SWF_2_WE | WE [9:8]     
        ------+----------+--------------
           09 | SW39_V2  | None         
        ------+----------+--------------
           08 | SW40_V2  | None         
        ------+----------+--------------
           07 | SWF_1_WE | WE [6:4]     
        ------+----------+--------------
           06 | SW43     | None         
        ------+----------+--------------
           05 | SW44     | None         
        ------+----------+--------------
           04 | SW45     | None         
        ------+----------+--------------
           03 | SWF_0_WE | WE [2:0]     
        ------+----------+--------------
           02 | SW46     | None         
        ------+----------+--------------
           01 | SW47     | None         
        ------+----------+--------------
           00 | SW48     | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_G']='''

    0x0016:    SWITCH_G - Port CPLD Switch G control

        This register resides in the Port Module CPLD.  (0x16)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           04 | SW49_WE  |              
        ------+----------+--------------
           03 | SW49     | None         
        ------+----------+--------------
           02 | SWF_2_WE | WE [1:0]     
        ------+----------+--------------
           01 | SW50     | None         
        ------+----------+--------------
           00 | SW51     | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['SWITCH_H']='''

    0x0017:    SWITCH_H - Port CPLD Switch H control

        This register resides in the Port Module CPLD.  (0x17)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           15 | SWH_3_WE | WE [14:13]   
        ------+----------+--------------
           14 | SW56_V3  | None         
        ------+----------+--------------
           13 | SW58_V3  | None         
        ------+----------+--------------
           12 | SWH_2_WE | WE [11:10]   
        ------+----------+--------------
           11 | SW13_V3  | None         
        ------+----------+--------------
           10 | SW14_V3  | None         
        ------+----------+--------------
           09 | SWH_1_WE | WE [8:5]     
        ------+----------+--------------
           08 | SW58_V1  | None         
        ------+----------+--------------
           07 | SW56_V1  | None         
        ------+----------+--------------
           06 | SW56_V2  | None         
        ------+----------+--------------
           05 | SW58_V2  | None         
        ------+----------+--------------
           04 | SWH_0_WE | WE [3:0]     
        ------+----------+--------------
           03 | SW13_V2  | None         
        ------+----------+--------------
           02 | SW13_V1  | None         
        ------+----------+--------------
           01 | SW14_V2  | None         
        ------+----------+--------------
           00 | SW14_V1  | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['TEST']='''

    0x0020:    TEST - Test register for read/write test data

        This register resides in the MSB FPGA. Address location: 0x020.

        ------+-------+---------------------------
          Bit | Name  | Description               
        ------+-------+---------------------------
        15:00 | TEST  | Generic R/W test register 
        ------+-------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['TEST_REG2']='''

    0x0051:    TEST_REG2 - Test Register

        This register resides in the MSB FPGA. Address location: 0x051.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | TR2   | None         
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['UFM_RDAT']='''

    0x0004:    UFM_RDAT - Port/Dist CPLD UFM (Flash Memory) Read Data Register

        This register resides in the Port/Dist Module CPLD. (0x04)
        Minimum MSB Gated clocks required for a write to this register: Not Applicable (N/A)

        ------+-----------------+----------------------------------------------------------------------------
          Bit | Name            | Description                                                                
        ------+-----------------+----------------------------------------------------------------------------
        15:00 | RF32PD_UFM_RDAT | Data returned from a UFM Read cycle (Not valid until Data valid bit set in 
              |                 | register 0x002)                                                            
        ------+-----------------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['UFM_SETUP']='''

    0x0002:    UFM_SETUP - Port/Dist CPLD UFM (Flash Memory) Setup Register

        This register resides in the Port/Dist Module CPLD.  (0x02)
        Minimum MSB Gated clocks required for a write to this register: 70
        The flash memory is a write once, read many times, erase a couple thousand times memory.  Once a location is written, if there is a need to
        write to the same location again, the entire memory must be erased prior to re-writing that same location.  There are 512, 16-bit locations of
        data available for storage.
        When writing to this register, the reading (bit13) writing (bit12) and erasing (bit11) must be done individually or harm may occur to the Flash
        memory.  The busy indicator (bit15) notifies the controller when it is safe to issue a new command. (Another read, write, or erase).  Issuing a
        new command prior to busy being removed could harm the device. (Erase takes approximately 500mS, write approximately 100uS)

        ------+-------------+--------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           15 | UFM_BUSY    | 1: UFM is busy, no new commands allowed                                                          
        ------+-------------+--------------------------------------------------------------------------------------------------
           14 | UFM_DV      | 1: After issuing a read, bit will be set when data is valid                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           13 | UFM_RD_REQ  | 1: Request to Read from UFM (after bit[14] becomes set by CPLD, data will be available in        
              |             | register 0x046) (self clearing)                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
           12 | UFM_WR_REQ  | 1: Request to Write to UFM (needs data to be already written in register 0x045, up to 100uS to   
              |             | complete) (self clearing)                                                                        
        ------+-------------+--------------------------------------------------------------------------------------------------
           11 | UFM_ER_REQ  | 1: Request to Erase entire User space in UFM (up to 500mS to complete) (self clearing)           
              |             | The Flash memory is partitioned into 2 sectors.  Erasing both sectors is required to fully erase 
              |             | the flash.  The MSbit of the address field selects the sector of memeory.                        
        ------+-------------+--------------------------------------------------------------------------------------------------
           09 | UFM_ADDR_WE |                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
        08:00 | UFM_ADDR    | Address to read or write the UFM                                                                 
        ------+-------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['UFM_WDAT']='''

    0x0003:    UFM_WDAT - Port/Dist CPLD UFM (Flash Memory) Write Data Register

        This register resides in the Port/Dist Module CPLD.  (0x03)
        Minimum MSB Gated clocks required for a write to this register: 70

        ------+----------+-------------------------------------------
          Bit | Name     | Description                               
        ------+----------+-------------------------------------------
        15:00 | UFM_WDAT | Data to Write to UFM during a write cycle 
        ------+----------+------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name            |  Address | Description                                              
----------------+ ---------+----------------------------------------------------------
ADC_CONF        |  0x0009  | Port/Dist CPLD ADC A Configuration Register              
ADC_CONFIG      |  0x0040  | MSB ADC Configuration Register                           
ADC_DAT         |  0x000a  | Port/Dist CPLD ADC A Read Data Register                  
ADC_DATA        |  0x0041  | MSB ADC Data Sample Register                             
ANA_MUX         |  0x001a  | Port CPLD Analog Mux pins                                
ATTEN           |  0x0058  | Attenuator Control                                       
BDID            |  0x0000  | MSB ID register reads BOARD ID                           
BRD_CSR         |  0x0009  | MSB Board Control and Status Register                    
DET_ENA         |  0x0006  | Port/Dist CPLD Detect Enable pins                        
DIGIPOT0        |  0x0018  | Port CPLD Digital Potentiometer 0 Register               
DIGIPOT1        |  0x0019  | Port CPLD Digital Potentiometer 1 Register               
DSA_CH          |  0x0054  | DSA Data Register                                        
DSA_CH_P        |  0x0052  | DSA Data pointer Register                                
D_IN_MODE       |  0x000c  | Dist CPLD input mode pins                                
D_OUT_MODE1     |  0x000d  | Dist CPLD output mode1 pins                              
D_OUT_MODE2     |  0x000e  | Dist CPLD output mode2 pins                              
EEPROM_REV      |  0x0001  | MSB EEProm and FPGA Revision Register                    
INVENTORY       |  0x001f  | !-Internal Use Only-! Port/Dist Inventory EEPROM Register
JTAG_OVER       |  0x0038  | CPLD JTAG Chain Override Register                        
MOD0_BASE_ADDR  |  0x0100  | Module 0 Read/Write 32 Address Space Offset              
MOD0_CLKCNTS    |  0x00c8  | Module 0 Clock Count Status                              
MOD0_CLKCNTV    |  0x00c0  | Module 0 Clock Count Value                               
MOD0_EEPROM     |  0x0010  | Module 0 CPLD REV and Inventory ID PROM                  
MOD1_BASE_ADDR  |  0x0120  | Module 1 Read/Write 32 Address Space Offset              
MOD1_CLKCNTS    |  0x00c9  | Module 1 Clock Count Status                              
MOD1_CLKCNTV    |  0x00c1  | Module 1 Clock Count Value                               
MOD1_EEPROM     |  0x0011  | Module 1 CPLD REV and Inventory ID PROM                  
MOD2_BASE_ADDR  |  0x0140  | Module 2 Read/Write 32 Address Space Offset              
MOD2_CLKCNTS    |  0x00ca  | Module 2 Clock Count Status                              
MOD2_CLKCNTV    |  0x00c2  | Module 2 Clock Count Value                               
MOD2_EEPROM     |  0x0012  | Module 2 CPLD REV and Inventory ID PROM                  
MOD3_BASE_ADDR  |  0x0160  | Module 3 Read/Write 32 Address Space Offset              
MOD3_CLKCNTS    |  0x00cb  | Module 3 Clock Count Status                              
MOD3_CLKCNTV    |  0x00c3  | Module 3 Clock Count Value                               
MOD3_EEPROM     |  0x0013  | Module 3 CPLD REV and Inventory ID PROM                  
MOD4_BASE_ADDR  |  0x0180  | Module 4 Read/Write 32 Address Space Offset              
MOD4_CLKCNTS    |  0x00cc  | Module 4 Clock Count Status                              
MOD4_CLKCNTV    |  0x00c4  | Module 4 Clock Count Value                               
MOD4_EEPROM     |  0x0014  | Module 4 CPLD REV and Inventory ID PROM                  
MOD5_BASE_ADDR  |  0x01a0  | Module 5 Read/Write 32 Address Space Offset              
MOD5_CLKCNTS    |  0x00cd  | Module 5 Clock Count Status                              
MOD5_CLKCNTV    |  0x00c5  | Module 5 Clock Count Value                               
MOD5_EEPROM     |  0x0015  | Module 5 CPLD REV and Inventory ID PROM                  
MOD6_BASE_ADDR  |  0x01c0  | Module 6 Read/Write 32 Address Space Offset              
MOD6_CLKCNTS    |  0x00ce  | Module 6 Clock Count Status                              
MOD6_CLKCNTV    |  0x00c6  | Module 6 Clock Count Value                               
MOD6_EEPROM     |  0x0016  | Module 6 CPLD REV and Inventory ID PROM                  
MOD7_BASE_ADDR  |  0x01e0  | Module 7 Read/Write 32 Address Space Offset              
MOD7_CLKCNTS    |  0x00cf  | Module 7 Clock Count Status                              
MOD7_CLKCNTV    |  0x00c7  | Module 7 Clock Count Value                               
MOD7_EEPROM     |  0x0017  | Module 7 CPLD REV and Inventory ID PROM                  
MOD_ALL_STAT    |  0x00d0  | Module (all 8) Clock Status Register                     
MOD_BWR_BASE    |  0x00e0  | Module Broadcast Write 32 Address Offset                 
MOD_BWR_CFG     |  0x00df  | MSB Write Select for Module Broadcast Register           
PWR_ENA         |  0x0008  | Port/Dist CPLD Power Enable pins                         
P_P11P5_SW_CTRL |  0x001b  | Port CPLD P11P5_SW_CTRL                                  
REV_RESET       |  0x0001  | Port/Dist CPLD Revision and Reset Register               
SWITCH0         |  0x0030  | MSB Switch outputs register 0                            
SWITCH1         |  0x0031  | MSB Switch outputs register 1                            
SWITCH2         |  0x0032  | MSB Switch outputs register 2                            
SWITCH3         |  0x0033  | MSB Switch outputs register 3                            
SWITCH4         |  0x0034  | MSB Switch outputs register 4                            
SWITCH_A        |  0x0010  | Port CPLD Switch A control                               
SWITCH_B        |  0x0011  | Port CPLD Switch B control                               
SWITCH_C        |  0x0012  | Port CPLD Switch C control                               
SWITCH_D        |  0x0013  | Port CPLD Switch D control                               
SWITCH_E        |  0x0014  | Port CPLD Switch E control                               
SWITCH_F        |  0x0015  | Port  CPLD Switch F control                              
SWITCH_G        |  0x0016  | Port CPLD Switch G control                               
SWITCH_H        |  0x0017  | Port CPLD Switch H control                               
TEST            |  0x0020  | Test register for read/write test data                   
TEST_REG2       |  0x0051  | Test Register                                            
UFM_RDAT        |  0x0004  | Port/Dist CPLD UFM (Flash Memory) Read Data Register     
UFM_SETUP       |  0x0002  | Port/Dist CPLD UFM (Flash Memory) Setup Register         
UFM_WDAT        |  0x0003  | Port/Dist CPLD UFM (Flash Memory) Write Data Register    
'''
