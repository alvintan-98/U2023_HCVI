#!/usr/bin/python3
# Tue Oct  8 13:12:56 2024
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['CLK_CAL_MUX_Kayak']='''

    0x0240:    CLK_CAL_MUX_Kayak - Calibration mux control


        ------+--------+--------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                      
        ------+--------+--------------------------------------------------------------------------------------------------
           02 | SEL_WE |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
        01:00 | SEL    | Calibration mux control.                                                                         
              |        | 0  -  Nothing going to CAL mux.                                                                  
              |        | 1  -  Reserved                                                                                   
              |        | 2  -  CAL mux selects DIG                                                                        
              |        | 3  -  Illegal                                                                                    
              |        | Note that SEL[1] as the DIG CAL_MUX bit.                                                         
              |        | IMPORTANT NOTE: THE DRIVE_EN BITS IN THE CLK_DIG_CTRL REGISTERS HAVE NO EFFECT ON THIS REGISTER. 
        ------+--------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_CSR_Kayak']='''

    0x0200:    CLK_DDS_CSR_Kayak - CLK1074, DIG DDS control

        This register, together with registers CLK_DDS_INS and CLK_DDS_DATA0/1/2/3 are used to read and write registers in one of the three DDS devices specified in the DDS field.

        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                           
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | DDS_RST_WE |                                                                                                                                                                       
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | DDS_RST    | Reset control for the AD9912-based CLK1074 (power-of-2) DDS and DIG DDS.                                                                                              
              |            | 0  -  Deassert DDS reset.                                                                                                                                             
              |            | 1  -  Assert DDS reset.                                                                                                                                               
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | BUSY       | Asserted operation is initiated.  Returns low when the high when a DDS DDS operation is complete.  This bit is mirrored in the KAYAK_STATUS register as CLK_DDS_BUSY. 
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DDS_SEL_WE |                                                                                                                                                                       
        ------+------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | DDS_SEL    | Selects one of the three DDSs on the clock subsystem for access using CLK_DDS_INS, CLK_DDS_DATA0,1,2,3:                                                               
              |            | 0  -  No DDS target selected                                                                                                                                          
              |            | 1  -  CLK1074 DDS                                                                                                                                                     
              |            | 2  -  Reserved                                                                                                                                                        
              |            | 3  -  DIG DDS                                                                                                                                                         
        ------+------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_DATA0_Kayak']='''

    0x0208:    CLK_DDS_DATA0_Kayak - DDS data bits 15-0

        Data register (bits 15 to 0) associated with registers CLK_DDS_CSR and CLK_DDS_INS.

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        15:00 | DAT   | DDS Data Bits (15 to 0)                                                                                    
              |       | TBD: THE FOLLOWING IS COPIED FROM HUMMINGBIRD AND NEEDS TO BE UPDATED FOR SWORDFISH.                       
              |       | DDS instructions and required data for the Main  DDS  are listed below ( See AD9912 registers for details) 
              |       | Inst.    (Data1    ), (Data0  )                                                                            
              |       | 0x10    0x----,0000, 1902,0099 Serial Config (05:00,6Bytes)                                                
              |       | 0x11    0x----,----, 0000,0090 Power/Reset (13:10,4B)                                                      
              |       | 0x12    0x----,----, --06,0012 Clock (22:20,3B)                                                            
              |       | 0x13    0x----,----, --00,0000 CMOS divider (106:104,3B)                                                   
              |       | 0x14    0x0000,17D7, 8400,0000 FreqTuning Word (1AD:1A6,8B)                                                
              |       | Example: 100MHz (Formula = 2^18 * FreqInHz)                                                                
              |       | Using DEFAULTs for the following:                                                                          
              |       | 0x15    0x----,----, ----,0005 Doubler/Driver (201:200,2B)                                                 
              |       | 0x16    0x----,----, ----,01FF DAC calibration (40C:40B,2B)                                                
              |       | 0x17    0x----,--00, 0000,0000 Spur A (504:500,5B)                                                         
              |       | 0x18    0x----,--00, 0000,0000 Spur B (509:505,5B)                                                         
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_DATA1_Kayak']='''

    0x020C:    CLK_DDS_DATA1_Kayak - DDS data bits 31-16

        Data register (bits 31 to 16) associated with registers CLK_DDS_CSR and CLK_DDS_INS.

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        15:00 | DAT   | DDS Data Bits (31 to 16) 
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_DATA2_Kayak']='''

    0x0210:    CLK_DDS_DATA2_Kayak - DDS data bits 47-32

        Data register (bits 47 to 32) associated with registers CLK_DDS_CSR and CLK_DDS_INS.

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        15:00 | DAT   | DDS Data Bits (47 to 32) 
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_DATA3_Kayak']='''

    0x0214:    CLK_DDS_DATA3_Kayak - DDS data bits 63-48

        Data register (bits 63 to 48) associated with registers CLK_DDS_CSR and CLK_DDS_INS.

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        15:00 | DAT   | DDS Data Bits (63 to 48) 
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_INS_Kayak']='''

    0x0204:    CLK_DDS_INS_Kayak - DDS read/write control and instruction

        A write to this register will initiate a serial transaction with the DDS device specified in the DDS field.
        For a write transaction, write data should be written to registers CLK_DDS_DATA0/1/2/3 before writing to this register to initiate the SPI transaction.
        For a read, when the SPI operation is complete and the CLK_DDS_BUSY bit has desserted low, the read data resulting from the operation is available in registers CLK_DDS_DATA0/1/2/3.
        The KAYAK_STATUS register CLK_DDS_BUSY bit should be polled to determine when a SPI transaction is complete before writing another transaction.
        Note that writing this register while a DDS SPI transaction is in progress will have no effect.

        ------+---------+---------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                 
        ------+---------+---------------------------------------------------------------------------------------------
           09 | RW_WE   |                                                                                             
        ------+---------+---------------------------------------------------------------------------------------------
           08 | RW      | Specifies whether the SPI transaction is a read or a write.                                 
              |         | 0  -  A write transaction will be performed.                                                
              |         | 1  -  A read transaction will be performed.                                                 
        ------+---------+---------------------------------------------------------------------------------------------
           07 | INST_WE |                                                                                             
        ------+---------+---------------------------------------------------------------------------------------------
        06:00 | INST    | The following AD9912 Main DDS instructions are provided (see AD9912 data sheet for details) 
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
        ------+---------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DDS_SETTLE_Kayak']='''

    0x0230:    CLK_DDS_SETTLE_Kayak - Settle time for the DIG DDS


        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | TIME_WE |                                                                                                                                                                                                                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | TIME    | Settle time specification for both the DIG DDS in units of 1usec. When the DIG loop gain changes from a zero value to a non-zero value following a change to the frequency of the DDS, the KAYAK_STATUS register DIG_CLK_BUSY bit is asserted for the time interval specified in this register. 
              |         | A value of 0 for the TIME field is interpreted as a settling time specification of 1024usec.                                                                                                                                                                                                    
              |         | The config driver needs to update this to a hardware-specified value.                                                                                                                                                                                                                           
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DIG_CTRL_Kayak']='''

    0x0228:    CLK_DIG_CTRL_Kayak - Clock Module DIG path direct digital control


        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                                                                                      
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | DRIVE_EN_WE      |                                                                                                                                                                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | DRIVE_EN         | Enables drive for the LOOP_GAIN field, SPEEPUP bit, and CLK_CAL_MUX register SEL bit.                                                                                                                            
              |                  | Control bits - 1                                                                                                                                                                                                 
              |                  | 0  -  Drive not enabled; LOOP_GAIN field, SPEEDUP bit, and CAL_MUX bit not driven to Clock Module; Clock Module LOOP_GAIN, SPEEDUP and CAL_MUX pins logic levels can be read from the CLK_DIG_CTRL_RD register.. 
              |                  | 1  -  Drive enabled; LOOP_GAIN field, SPEEDUP bit, and CAL_MUX bit are driven to the Clock Module; CLK_DIG_CTRL_RD register contents are invalid.                                                                
              |                  | IMPORTANT NOTE  -  THIS BIT IS FOR DCV USE ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                        
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | GAIN_OVERRIDE_WE |                                                                                                                                                                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | GAIN_OVERRIDE    | 0  -  Clock Module DIG loop gain controlled by either CLK_DIG_FREQ register GAIN_ZERO control or gain table look-up.                                                                                             
              |                  | 1  -  Clock Module loop gain set by the CLK_DIG_CTRL register LOOP_GAIN field.                                                                                                                                   
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | LOOP_GAIN_WE     |                                                                                                                                                                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:04 | LOOP_GAIN        | DIG DDS loop gain control when GAIN_OVERRIDE is a logic 1.                                                                                                                                                       
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | SPEEDUP_WE       |                                                                                                                                                                                                                  
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SPEEDUP          | DIG DDS speedup bit.                                                                                                                                                                                             
        ------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CLK_DIG_CTRL_RD_Kayak']='''

    0x022C:    CLK_DIG_CTRL_RD_Kayak - Clock Module DIG path readback


        ------+-----------+--------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                        
        ------+-----------+--------------------------------------------------------------------------------------------------------------------
        05:02 | LOOP_GAIN | DIG DDS loop gain control pins value read from Clock Module when CLK_DIG_CTRL register LOOP_GAIN_EN is a logic 0.  
        ------+-----------+--------------------------------------------------------------------------------------------------------------------
           01 | SPEEDUP   | DIG DDS speedup pin value read from Clock Module when CLK_DIG_CTRL register SPEEDUP_EN is a logic 0.               
        ------+-----------+--------------------------------------------------------------------------------------------------------------------
           00 | CAL_MUX   | DIG calibration mux selection pin value read from Clock Module when CLK_DIG_CTRL register CAL_MUX_EN is a logic 0. 
        ------+-----------+-------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DIG_FREQ_Kayak']='''

    0x0234:    CLK_DIG_FREQ_Kayak - DIG DDS frequency specification


        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                                                                                                                                                                                                                                                              
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | GAIN_ZERO_WE |                                                                                                                                                                                                                                                                                                                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | GAIN_ZERO    | Used to set the DIG DDS loop gain in register CLK_DIG_CTRL to zero when changing the DIG DDS frequency, providing the CLK_DIG_CTRL register GAIN_OVERRIDE bit is a logic 0.                                                                                                                                                                                                              
              |              | 0  -  If GAIN_OVERRIDE is a logic 0, Clock Module DIG loop gain set by the Gain Table (register CLK  look-up value                                                                                                                                                                                                                                                                       
              |              | 1  -  If GAIN_OVERRIDE is a logic 0, Clock Module DIG loop set to 0                                                                                                                                                                                                                                                                                                                      
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | VAL_WE       |                                                                                                                                                                                                                                                                                                                                                                                          
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        05:00 | VAL          | The desired DIG frequency setting in units of 0.1GHz. This register is written as part of the sequence of operations when changing the DIG DDS frequency.  The VAL field is used at the end of the frequency change sequence to tell the firmware what the DIG DDS has been set to so that the correct DDS loop gain setting can be retrieved from the CLK_DIG_GAIN_TABLE look-up table. 
              |              | VAL is an index directly into the Gain Table.                                                                                                                                                                                                                                                                                                                                            
        ------+--------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CLK_DIG_GAIN_TABLE_Kayak']='''

    0x0238:    CLK_DIG_GAIN_TABLE_Kayak - Frequency-gain lookup table for the DIG DDS

        Hydrant for accessing the frequency-gain lookup table. This is a 64-deep table ordered in terms of increasing frequency.  For example, the gain entry at address 0 corresponds to frequency range 0  -  0.999. That at address 1 corresponds to a frequency range 1.0  -  1.999. That at address 2 corresponds to frequency range 2.0  -  2.999, etc.
        If the CLK_DIG_FREQ register GAIN_ZERO bit is a logic 0, and the CLK_DIG_CTRL register GAIN_OVERRIDE is a logic 0, the value driven on the Clock Module loop gain pins is selected from the Gain Table using the CLK_DIG_FREQ register VAL field as an index.
        The default settings to be loaded by software are:
        Frequencies    Table Addresses    Gain Value
        0GHz-1.4999GHz    0 to 14    3
        1.5GHz-1.6999GHz    15 to 16    2
        1.7GHz-1.7999GHz    17    3
        1.8GHz-2.1999GHz    18 to 21    2
        2.2GHz-2.3999GHz    22 to 23    3
        2.4GHz-6.3999GHz    24 to 63    6

        ------+-------+---------------
          Bit | Name  | Description   
        ------+-------+---------------
        03:00 | GAIN  | Gain Setting. 
        ------+-------+--------------- 
'''

#################################################################################
registry['help']['reg']['CLK_DIG_GAIN_TABLE_P_Kayak']='''

    0x023C:    CLK_DIG_GAIN_TABLE_P_Kayak - Address pointer for CLK_DIG_GAIN_TABLE

        Address pointer for the CLK_DIG_FREQ_GAIN hydrant.

        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        05:00 | ADR   | Address for the next read or write operation using hydrant register CLK_DIG_GAIN_TABLE. 
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_JESD_ADR_Kayak']='''

    0x021C:    CLK_JESD_ADR_Kayak - JESD clock buff/div SPI address


        ------+--------+--------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                        
        ------+--------+--------------------------------------------------------------------------------------------------------------------
           13 | ADR_WE |                                                                                                                    
        ------+--------+--------------------------------------------------------------------------------------------------------------------
        12:00 | ADR    | Register address in the target JESD clock buffer/divider device that will be accessed on the next SPI transaction. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_JESD_CSR_Kayak']='''

    0x0218:    CLK_JESD_CSR_Kayak - JESD clock buff/div SPI control

        Together with registers CLK_JESD_ADR, CLK_JESD_WDATA, and CLK_JESD_RDATA, this register is used to initiate SPI transactions with DIG JESD clock buffer/divider chips.
        The procedure for performing a read or write operation with the JESD clock buff/divider is as follows:
        1  -  Write the address of the HMC7043-internal register in the CLK_JESD_ADR register.
        2  -  For a write operation, store the data to be written in register CLK_JESD_WDATA.
        3  -  Write the CLK_JESD_CSR register JESD_SEL field to specify the JESD clock buff/divider target for this operation.
        4  -  Write the CLK_JESD_CSR register RW bit with a 1 for a read operation or a 0 for a write operation. Note that writing the RW_WE bit with a 1 initiates the read or write operation. Note that the CLK_JESD_CSR register JESD_SEL field can be written at the same time as the RW bit.
        5  -  Poll the STATUS register CLK_JESD_BUSY bit to determine when the read or write operation is complete.
        6  -  For a read operation, once the STATUS register CLK_JESD_BUSY bit is deasserted low, the read data is available in register CLK_JESD_RDATA.
        IMPORTANT NOTE 1: ANY ATTEMPT TO WRITE THIS REGISTER WHILE A SPI TRANSACTION IS IN PROGRESS WILL HAVE NO EFFECT. THE WRITE IS ESSENTIALLY DISCARDED; AS IF IT NEVER HAPPENED.
        IMPORTANT NOTE 2: THE ONLY ACTION THAT INITIATES A SPI TRANSACTION IS WRITING THE RW_WE BIT WITH A LOGIC 1 WHILE NO SPI TRANSACTION IS CURRENTLY IN PROGRESS.
        IMPORTANT NOTE 3: IF THE DIG_JESD_CLK_RST IS A LOGIC 1 AND JESD_SEL IS A LOGIC ONE A WRITE OF A LOGIC ONE TO THE RW_WE BIT WILL HAVE NO EFFECT; IT WILL NOT CHANGE THE RW BIT VALUE AND WILL NOT INITIATE A SPI TRANSCATION.
        IMPORTANT NOTE 4: IF AN RST BIT IS CLEARED IN THE SAME WRITE THAT INITIATES A SPI TRANSACTION BY WRITING THE RW_WE BIT A LOGIC 1, THEN A SPI TRANSACTION WILL BE INITIATED.

        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                                                                                                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | DIG_JESD_CLK_RST_WE |                                                                                                                                                                                                                                                                   
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | DIG_JESD_CLK_RST    | Reset for the DIG Clock subsystem JESD buff/divider.                                                                                                                                                                                                              
              |                     | 0  -  Reset deasserted.                                                                                                                                                                                                                                           
              |                     | 1  -  Reset asserted.                                                                                                                                                                                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | RW_WE               |                                                                                                                                                                                                                                                                   
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | RW                  | 0  -  Write operation.                                                                                                                                                                                                                                            
              |                     | 1  -  Read operation.                                                                                                                                                                                                                                             
              |                     | While the read or write operation is in progress, the STATUS register CLK_JESD_BUSY bit is asserted high. When a SPI transaction is complete, the CLK_JESD_BUSY bit is deasserted low and read data, if applicable, can be read from the CLK_JESD_RDATA register. 
              |                     | Note that the JESD_SEL bit can be written in the same CPU write that writes the RW bit.                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | JESD_SEL_WE         |                                                                                                                                                                                                                                                                   
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | JESD_SEL            | Specifies whether the DIG JESD clock buffer/divider is the target for the next SPI operation                                                                                                                                                                      
              |                     | 0  -  No target specified for the next SPI transaction.                                                                                                                                                                                                           
              |                     | 1  -  Next SPI transaction is with the DIG JESD clock buffer/divider.                                                                                                                                                                                             
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_JESD_RDATA_Kayak']='''

    0x0224:    CLK_JESD_RDATA_Kayak - JESD clock buff/div SPI read data


        ------+-------+---------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------
        07:00 | VAL   | Data read back from the target JESD clock buffer/divider device following the latest write transaction. 
        ------+-------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLK_JESD_WDATA_Kayak']='''

    0x0220:    CLK_JESD_WDATA_Kayak - JESD clock buff/div SPI write data


        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | VAL_WE |                                                                                                                                                          
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | VAL    | Data to be written to the register at the address specified in CLK_JESD_ADR on the next SPI transaction initiated with a write to register CLK_JESD_CSR. 
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DBG_DIG_DCV']='''

    0x020C:    DBG_DIG_DCV - Resource-based register for DCV

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE

        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        31:00 | VAL   | This is a general-purpose resource-based read/write registers for DCV. 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DCV_SYNC_MON_Kayak']='''

    0x0108:    DCV_SYNC_MON_Kayak - Sync Bus monitor

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM THIS REGISTER WILL ALWAYS READ BACK 0.

        ------+-----------+-------------------------
          Bit | Name      | Description             
        ------+-----------+-------------------------
           15 | IN_CLK_8  | Sync Bus input clock 8. 
        ------+-----------+-------------------------
           14 | IN_CLK_7  | Sync Bus input clock 7. 
        ------+-----------+-------------------------
           13 | IN_CLK_6  | Sync Bus input clock 6. 
        ------+-----------+-------------------------
           12 | IN_CLK_5  | Sync Bus input clock 5. 
        ------+-----------+-------------------------
           11 | IN_CLK_4  | Sync Bus input clock 4. 
        ------+-----------+-------------------------
           10 | IN_CLK_3  | Sync Bus input clock 3. 
        ------+-----------+-------------------------
           09 | IN_CLK_2  | Sync Bus input clock 2. 
        ------+-----------+-------------------------
           08 | IN_CLK_1  | Sync Bus input clock 1. 
        ------+-----------+-------------------------
           07 | IN_EVNT_8 | Sync Bus input event 8. 
        ------+-----------+-------------------------
           06 | IN_EVNT_7 | Sync Bus input event 7. 
        ------+-----------+-------------------------
           05 | IN_EVNT_6 | Sync Bus input event 6. 
        ------+-----------+-------------------------
           04 | IN_EVNT_5 | Sync Bus input event 5. 
        ------+-----------+-------------------------
           03 | IN_EVNT_4 | Sync Bus input event 4. 
        ------+-----------+-------------------------
           02 | IN_EVNT_3 | Sync Bus input event 3. 
        ------+-----------+-------------------------
           01 | IN_EVNT_2 | Sync Bus input event 2. 
        ------+-----------+-------------------------
           00 | IN_EVNT_1 | Sync Bus input event 1. 
        ------+-----------+------------------------- 
'''

#################################################################################
registry['help']['reg']['DCV_TRIG_FRC_SEG1_Kayak']='''

    0x010C:    DCV_TRIG_FRC_SEG1_Kayak - Segment 1 Trigger bus force levels control

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY READ OF THIS REGISTER WILL ALWAYS RETURN 0.
        This register is used to drive the ARM, START and STOP trigger bus from the Kayak FPGA to the Sailboat FPGA on segment 1.

        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                             
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | CH2_STOP_PULSE  | Pulse the CH2 stop trigger high for one clk33 cycle, if the SEG1_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.  
              |                 | Note that if the SEG1_VAL field bit 5 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | CH1_STOP_PULSE  | Pulse the CH1 stop trigger high for one clk33 cycle, if the SEG1_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.  
              |                 | Note that if the SEG1_VAL field bit 4 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | CH2_ARM_PULSE   | Pulse the CH2 arm trigger high for one clk33 cycle, if the SEG1_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.   
              |                 | Note that if the SEG1_VAL field bit 3 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | CH1_ARM_PULSE   | Pulse the CH1 arm trigger high for one clk33 cycle, if the SEG1_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.   
              |                 | Note that if the SEG1_VAL field bit 2 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | CH2_START_PULSE | Pulse the CH2 start trigger high for one clk33 cycle, if the SEG1_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1. 
              |                 | Note that if the SEG1_VAL field bit 1 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | CH1_START_PULSE | Pulse the CH1 start trigger high for one clk33 cycle, if the SEG1_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1. 
              |                 | Note that if the SEG1_VAL field bit 0 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SEG1_FRC_WE     |                                                                                                                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | SEG1_FRC        | Force segment 1 trigger and clock lines to the BiDi I/O in the Kayak FPGA using the values in the SEG1_VAL field or the write-only PULSE bits listed above.             
              |                 | Note that the value forced onto the trigger lines is the logical OR of the PULSE bit listed in bits [15:10] above and the corresponding SEG1_VAL field bit.             
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | SEG1_VAL_WE     |                                                                                                                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        06:00 | SEG1_VAL        | Force segment 1 start, arm, stop, and clk33 pins.                                                                                                                       
              |                 | Bit                                                                                                                                                                     
              |                 | 6 ... Segment 1, 33MHz trigger clock logic level.                                                                                                                       
              |                 | 5 ... CH2 Stop trigger logic level.                                                                                                                                     
              |                 | 4 ... CH1 Stop trigger logic level.                                                                                                                                     
              |                 | 3 ... CH2 Arm trigger logic level.                                                                                                                                      
              |                 | 2 ... CH1 Arm trigger logic level.                                                                                                                                      
              |                 | 1 ... CH2 Start trigger logic level.                                                                                                                                    
              |                 | 0 ... CH1 Start trigger logic level.                                                                                                                                    
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DCV_TRIG_FRC_SEG2_Kayak']='''

    0x0114:    DCV_TRIG_FRC_SEG2_Kayak - Segment 2 Trigger bus force levels control

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY READ OF THIS REGISTER WILL ALWAYS RETURN 0.
        This register is used to drive the ARM, START and STOP trigger bus from the Kayak FPGA to the Sailboat FPGA on segment 2.

        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                             
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | CH2_STOP_PULSE  | Pulse the CH2 stop trigger high for one clk33 cycle, if the SEG2_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.  
              |                 | Note that if the SEG2_VAL field bit 5 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | CH1_STOP_PULSE  | Pulse the CH1 stop trigger high for one clk33 cycle, if the SEG2_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.  
              |                 | Note that if the SEG2_VAL field bit 4 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | CH2_ARM_PULSE   | Pulse the CH2 arm trigger high for one clk33 cycle, if the SEG2_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.   
              |                 | Note that if the SEG2_VAL field bit 3 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | CH1_ARM_PULSE   | Pulse the CH1 arm trigger high for one clk33 cycle, if the SEG2_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1.   
              |                 | Note that if the SEG2_VAL field bit 2 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | CH2_START_PULSE | Pulse the CH2 start trigger high for one clk33 cycle, if the SEG2_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1. 
              |                 | Note that if the SEG2_VAL field bit 1 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | CH1_START_PULSE | Pulse the CH1 start trigger high for one clk33 cycle, if the SEG2_FRC bit is a logic 1. This bit allows emulation of a trigger pulse to the Sailboat FPGA on segment 1. 
              |                 | Note that if the SEG2_VAL field bit 0 is a logic one a write of a logic 1 to this bit will have no effect.                                                              
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SEG2_FRC_WE     |                                                                                                                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | SEG2_FRC        | Force segment 2 trigger and clock lines to the BiDi I/O in the Kayak FPGA using the values in the SEG2_VAL field or the write-only PULSE bits listed above.             
              |                 | Note that the value forced onto the trigger lines is the logical OR of the PULSE bit listed in bits [15:10] above and the corresponding SEG2_VAL field bit.             
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | SEG2_VAL_WE     |                                                                                                                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        06:00 | SEG2_VAL        | Force segment 2 start, arm, stop, and clk33 pins.                                                                                                                       
              |                 | Bit                                                                                                                                                                     
              |                 | 6 ... Segment 2, 33MHz trigger clock logic level.                                                                                                                       
              |                 | 5 ... CH2 Stop trigger logic level.                                                                                                                                     
              |                 | 4 ... CH1 Stop trigger logic level.                                                                                                                                     
              |                 | 3 ... CH2 Arm trigger logic level.                                                                                                                                      
              |                 | 2 ... CH1 Arm trigger logic level.                                                                                                                                      
              |                 | 1 ... CH2 Start trigger logic level.                                                                                                                                    
              |                 | 0 ... CH1 Start trigger logic level.                                                                                                                                    
        ------+-----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DCV_TRIG_MON_SEG1_Kayak']='''

    0x0110:    DCV_TRIG_MON_SEG1_Kayak - Segment 1 Trigger bus monitor

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY READ OF THIS REGISTER WILL ALWAYS RETURN 0.
        This register is used to monitor the ARM, START and STOP trigger bus between the Kayak FPGA and the Sailboat FPGA on segment 1.

        ------+------------+-------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                         
        ------+------------+-------------------------------------------------------------------------------------
           08 | SEG1_OE_WE |                                                                                     
        ------+------------+-------------------------------------------------------------------------------------
           07 | SEG1_OE    | Output enable control for segment 1 trigger signals, Clk33, start, arm, and stop.   
              |            | 0 ... Disable output enable. Pins identified in bits [6:0] are inputs only.         
              |            | 1 ... Enable output enable. Pins identified in bits [6:0] are driven by Kayak FPGA. 
        ------+------------+-------------------------------------------------------------------------------------
           06 | SEG1_CLK   | Segment 1 Clk33 input logic level.                                                  
        ------+------------+-------------------------------------------------------------------------------------
           05 | CH2_STOP   | Segment 1 Channel 2 stop trigger input logic level.                                 
        ------+------------+-------------------------------------------------------------------------------------
           04 | CH1_STOP   | Segment 1 Channel 1 stop trigger input logic level.                                 
        ------+------------+-------------------------------------------------------------------------------------
           03 | CH2_ARM    | Segment 1 Channel 2 arm trigger input logic level.                                  
        ------+------------+-------------------------------------------------------------------------------------
           02 | CH1_ARM    | Segment 1 Channel 1 arm trigger input logic level.                                  
        ------+------------+-------------------------------------------------------------------------------------
           01 | CH2_START  | Segment 1 Channel 2 start trigger input logic level.                                
        ------+------------+-------------------------------------------------------------------------------------
           00 | CH1_START  | Segment 1 Channel 1 start trigger input logic level.                                
        ------+------------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DCV_TRIG_MON_SEG2_Kayak']='''

    0x0118:    DCV_TRIG_MON_SEG2_Kayak - Segment 2 Trigger bus monitor

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY READ OF THIS REGISTER WILL ALWAYS RETURN 0.
        This register is used to monitor the ARM, START and STOP trigger bus between the Kayak FPGA and the Sailboat FPGA on segment 2.

        ------+------------+-------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                         
        ------+------------+-------------------------------------------------------------------------------------
           08 | SEG2_OE_WE |                                                                                     
        ------+------------+-------------------------------------------------------------------------------------
           07 | SEG2_OE    | Output enable control for segment 2 trigger signals, Clk33, start, arm, and stop.   
              |            | 0 ... Disable output enable. Pins identified in bits [6:0] are inputs only.         
              |            | 1 ... Enable output enable. Pins identified in bits [6:0] are driven by Kayak FPGA. 
        ------+------------+-------------------------------------------------------------------------------------
           06 | SEG2_CLK   | Segment 2 Clk33 input logic level.                                                  
        ------+------------+-------------------------------------------------------------------------------------
           05 | CH2_STOP   | Segment 2 Channel 2 stop trigger input logic level.                                 
        ------+------------+-------------------------------------------------------------------------------------
           04 | CH1_STOP   | Segment 2 Channel 1 stop trigger input logic level.                                 
        ------+------------+-------------------------------------------------------------------------------------
           03 | CH2_ARM    | Segment 2 Channel 2 arm trigger input logic level.                                  
        ------+------------+-------------------------------------------------------------------------------------
           02 | CH1_ARM    | Segment 2 Channel 1 arm trigger input logic level.                                  
        ------+------------+-------------------------------------------------------------------------------------
           01 | CH2_START  | Segment 2 Channel 2 start trigger input logic level.                                
        ------+------------+-------------------------------------------------------------------------------------
           00 | CH1_START  | Segment 2 Channel 1 start trigger input logic level.                                
        ------+------------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_CFG_MEM']='''

    0x1ED8:    DFA_CFG_MEM - DFA PCIe Link config memory read back

        Read back of PCIe Config Memory space. NOT IMPLEMENTED, reads back 0.

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        31:00 | DAT   | Configuration space read data. 
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_CFG_MEM_P']='''

    0x1EDC:    DFA_CFG_MEM_P - DFA PCIe Link config memory pointer

        Config Memory Space Pointer. Increments on read of  DFA_CFG_MEM.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        09:00 | ADR   | Read Address                               
              |       | Configuration Space Dword-aligned address. 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_CSR']='''

    0x1E00:    DFA_CSR - DFA Control  and amp; Status


        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                    
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | LFSR_ERR  | LFSR Error. Indicates the value written to DFA_LFSR is incorrect, out of sequence.                                                                                             
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | CBEMT     | Capture buffer empty, waiting for Capture write                                                                                                                                
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | LNK_UP    | PCI link is up.                                                                                                                                                                
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | DRST      | DFA DMA reset. This will reset the DMA engine but not touch the PCIe module. Use this for example if the DFADMA_CSR  BSY bit is set after a DMA error.                         
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | REX_WE    |                                                                                                                                                                                
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:04 | REX       | Rate expansion.                                                                                                                                                                
              |           | 0: full rate all other values read the segment data at 1/(REX+1)                                                                                                               
              |           | The effective rate is also affected by the PCIe maxpayload setting after enumeration. Values for four rate classes designated -1, -2, -4, -32 are subject to characterization. 
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DBG_DT_WE |                                                                                                                                                                                
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DBG_DT    | Debug to prevent the descriptor table from being loaded by CPU read memory packets. State machine skips over the loading and goes directly to execution.                       
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | DBG_WE    |                                                                                                                                                                                
        ------+-----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DBG       | Enable read debug access to the internal buffer memories.                                                                                                                      
              |           | DFA_DBG_DTA, DFA_DBG_DCPL, DFA_DBG_DMRX, DFA_DBG_ISDC                                                                                                                          
              |           | After debug reads are completed this should be written back to 0 for normal functional operation.                                                                              
        ------+-----------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_DCPL']='''

    0x1EB8:    DFA_DBG_DCPL - DFA_DMA controller CPL data FIFO data, for debug read access


        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | DATA  | Data read port for DMA Completion Data FIFO. The data returned depends on ADR as shown below: 
              |       | Control bits - 2:0                                                                            
              |       | 0:     DATA = CPLData[31:0]                                                                   
              |       | 1:     DATA = CTR[3:0]                                                                        
              |       | 2:     DATA = CPLData[63:32]                                                                  
              |       | 3:     DATA = CTR[3:0]                                                                        
              |       | 4:     DATA = CPLData[95:64]                                                                  
              |       | 5:     DATA = CTR[3:0]                                                                        
              |       | 6:     DATA = CPLData[127:96]                                                                 
              |       | 7:     DATA = CTR[3:0]                                                                        
              |       | CTR[3:0] increments each time the tag number is re-used.                                      
              |       | The 128 bit CPLDATA matches the 4 DW output from the PCIe3 module.                            
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_DCPL_P']='''

    0x1EBC:    DFA_DBG_DCPL_P - DFA_DMA controller CPL data FIFO pointer, for debug read access


        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        13:00 | ADR   | Pointer register to DMA CPL Data FIFO 
              |       | 13:11 : TAG selection                 
              |       | 10:0 : buffer location                
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_DMRX']='''

    0x1EC0:    DFA_DBG_DMRX - DFA_DMA controller MRX data FIFO data, for debug read access


        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        31:00 | DATA  | Data read port for DMA Memory Request Data FIFO. The data returned depends on ADR as shown below: 
              |       | Control bits - 2:0                                                                                
              |       | 0:     DATA = TPD DW 0                                                                            
              |       | 1:     DATA = TPD DW 1                                                                            
              |       | 2:     DATA = TPD DW 2                                                                            
              |       | 3:     DATA = TPD DW 3                                                                            
              |       | 4:     DATA = TPD TYPE [3:0]                                                                      
              |       | 5-7: DATA = 0                                                                                     
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_DMRX_P']='''

    0x1EC4:    DFA_DBG_DMRX_P - DFA_DMA controller MRX data FIFO pointer, for debug read access


        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        10:00 | ADR   | Pointer register to DMA MRX Data FIFO 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_DTA']='''

    0x1EB0:    DFA_DBG_DTA - DFA_DMA controller descriptor table data, for debug read access


        ------+-------+----------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                
        ------+-------+----------------------------------------------------------------------------------------------------------------------------
        31:00 | DATA  | Data read port for DMA descriptor table. When ADR is even, bits  are returned. When ADR is odd, bits [35:32] are returned. 
              |       | Control bits - 31:0                                                                                                        
        ------+-------+---------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_DTA_P']='''

    0x1EB4:    DFA_DBG_DTA_P - DFA_DMA controller descriptor table pointer, for debug read access


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        12:00 | ADR   | Pointer register to DMA controller descriptor table 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_ISDC']='''

    0x1EC8:    DFA_DBG_ISDC - DFA_DMA controller SDC instruction FIFO data, for debug read access


        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | DATA  | Data read port for DMA SDC Instruction FIFO. The data returned depends on ADR as shown below: 
              |       | Control bits - 1:0                                                                            
              |       | 0:     DATA = SDCInst[31:0]                                                                   
              |       | 1:     DATA = SDCInst[63:32]                                                                  
              |       | 2:     DATA = SDCInst[87:64]                                                                  
              |       | 3:    DATA = 0                                                                                
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DBG_ISDC_P']='''

    0x1ECC:    DFA_DBG_ISDC_P - DFA_DMA controller SDC instruction FIFO pointer, for debug read access


        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        06:00 | ADR   | Pointer register to DMA SDC Instruction FIFO 
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_DMA_CPU_L']='''

    0x1E08:    DFA_DMA_CPU_L - DFA DMA Descriptor table address (lsb)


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
registry['help']['reg']['DFA_DMA_CPU_U']='''

    0x1E0C:    DFA_DMA_CPU_U - DFA DMA Descriptor table address (msb)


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
registry['help']['reg']['DFA_DMA_CSR']='''

    0x1E04:    DFA_DMA_CSR - DFA DMA control  and amp; status


        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                   
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | MRX_ERR | DMA operation terminated due to error detected by the mrx module. This indicates a bug in the FPGA code.                                                                                                                      
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | RDR_ERR | DMA operation terminated due to rdr_err asserted on read data or hardware sequence error in the DMA controller (latter is unlikely).                                                                                          
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | CPL_ERR | 1=completion state machine detected an error. Length field=0 or abort command code. DMA operation is terminated.                                                                                                              
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | SEQ_ERR | 1=DMA detected sequence error. DMA operation is terminated                                                                                                                                                                    
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | BSY     | 1= DMA Busy, Descriptor Position is valid.                                                                                                                                                                                    
              |         | Note the DMA state machine will remain BSY=1 until a read of this register has occurred. This allows the status poller to always expect a read of BSY=1 followed by BSY=0 to detect DMA completion on the falling transition. 
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | EN_WE   |                                                                                                                                                                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | EN      | Set to 1 to enable DMA operation, Set to 0 to terminate DMA operation.  When DMA terminates with the TblEnd or due to a detected error, the hardware clears EN.                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | SZ_WE   |                                                                                                                                                                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        10:00 | SZ      | Number of 64-bit descriptors to download for DMA.                                                                                                                                                                             
        ------+---------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_CMP0']='''

    0x1E48:    DFA_IPP_LOG_CMP0 - IPP TLP Log Trigger Compare DW0

        This register works in conjunction with DFA_IPP_LOG_CSR and DFA_IPP_LOG_MSK0 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW0.                                             
              |       | For CplD packets, this is:                                                    
              |       | {0, Request Completed, LRC, Bytecount[13:0], ErrorCode[3:0],  Address[11:0]}. 
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_CMP1']='''

    0x1E4C:    DFA_IPP_LOG_CMP1 - IPP TLP Log Trigger Compare DW1

        This register works in conjunction with DFA_IPP_LOG_CSR and DFA_IPP_LOG_MSK1 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+-------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                         
        ------+-------+-------------------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW1:                                                   
              |       | {RequesterID{Bus[7:0],DevFunc[7:0]}, 0,Poisoned, CompStatus[2:0], DwordCount[10:0]} 
        ------+-------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_CMP2']='''

    0x1E50:    DFA_IPP_LOG_CMP2 - IPP TLP Log Trigger Compare DW2

        This register works in conjunction with DFA_IPP_LOG_CSR and DFA_IPP_LOG_MSK2 to define the trigger condition which stops logging into the IPP log RAM.

        ------+-------+----------------------------------------------------------
          Bit | Name  | Description                                              
        ------+-------+----------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe header DW2:                        
              |       | For CPLd packets:                                        
              |       | {0, Attr[2:0], TC[2:0], 0, Completer ID[15:0], Tag[7:0]} 
        ------+-------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_CSR']='''

    0x1E40:    DFA_IPP_LOG_CSR - IPP TLP Log Capture Setup

        This register controls the trigger, trigger source, log size and capture enable bits.
        Once capture is enabled, the IPP log RAM is written with headers which conform to the filter settings (see DFA_IPP_LOG_FILT).  The trigger control in DFA_IPP_LOG_CSR only determines the stop condition for logging.  The size field determines how many subsequent headers are logged after the trigger occurs.  A completion stamp is always logged as the last entry.  The capture enable bit clears to 0 when a trigger occurs.  Alternatively, it can be written to 0 to force a trigger.
        The (local) trigger is determined by the DFA_IPP_LOG_CSR and the DFA_IPP_LOG_CMPx and DFA_IPP_LOG_MSKx registers.  The 4 header dwords can be completely specified to define the trigger.  There is also a global trigger source that ORs together triggers from IPP, OPA, if the GBL bit is set.  The IPP can trigger off this global trigger if the SEL bit it set, otherwise it uses the locally-defined trigger.
        The reset value of this register ensures that logging is continuously occurring from reset.  (The DFA_IPP_LOG_FILT reset value also ensures all header types are captured.)

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                                                                                                                
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | SIZE_WE | WE [12:5]                                                                                                                                                                                                                                                                                                                                                                  
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:05 | SIZE    | The number of headers to capture after the trigger, not including the capture completion stamp (or the trigger, if it is written into the log).  The completion stamp is always written regardless of this register's setting. A zero captures the completion stamp only, a 255 captures 255 headers plus the completion stamp                                             
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | TRIG_WE | WE [3:2]                                                                                                                                                                                                                                                                                                                                                                   
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | GBL     | Determines whether the local trigger is also a global trigger source. Set to 1 to pass the local trigger to the global trigger bus, where it is ORed with global triggers from ipp and opa modules.                                                                                                                                                                        
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SEL     | Determines whether trigger source is global or local. Set to 0 to trigger from the local trigger logic or 1 to trigger from the global trigger source.                                                                                                                                                                                                                     
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | EN_WE   |                                                                                                                                                                                                                                                                                                                                                                            
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | EN      | This will cause the log to start capturing based on filter selects, and also listen for a trigger. Once the trigger condition is met and the requested number of entries has been captured, this bit will be cleared. If SW clears this bit from a one to a zero, it will cause a single completion log entry to stamp the last capture point. Reset value is one, enabled 
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_FILT']='''

    0x1E44:    DFA_IPP_LOG_FILT - IPP TLP Log Capture Filter

        This register determines which header types are captured in the IPP log RAM.  The reset value captures all types.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           08 | TYPE_EN_WE | WE [7:2]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | CPLD_EN    | CPLd capture filter enable                                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           06 | CPL_EN     | CPL capture filter enable                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           05 | MW64_EN    | 64bit MRw capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | MW32_EN    | 32bit MRw capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           03 | MR64_EN    | 64bit MRr capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | MR32_EN    | 32bit MRr capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           01 | EN_WE      |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           00 | EN         | Capture filter enable; a low will capture all packets, high will depend on bits of this register 
              |            | Control bits - 7:2                                                                               
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_MSK0']='''

    0x1E58:    DFA_IPP_LOG_MSK0 - IPP TLP Log Trigger Mask DW0


        ------+-------+---------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                   
        ------+-------+---------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW0 trigger compare: A one in any bit enables the compare of the associated bit in DFA_IPP_LOG_CMP0. 
        ------+-------+--------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_MSK1']='''

    0x1E5C:    DFA_IPP_LOG_MSK1 - IPP TLP Log Trigger Mask DW1


        ------+-------+---------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                   
        ------+-------+---------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW1 trigger compare: A one in any bit enables the compare of the associated bit in DFA_IPP_LOG_CMP1. 
        ------+-------+--------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_MSK2']='''

    0x1E60:    DFA_IPP_LOG_MSK2 - IPP TLP Log Trigger Mask DW2


        ------+-------+--------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW2 trigger compare: A one in any bit enables the compare of the associated bit in DFA_IPP_LOG_CMP2 
        ------+-------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_PTR']='''

    0x1E68:    DFA_IPP_LOG_PTR - IPP TLP Log Read  and amp; Write Addresses


        ------+---------+------------------------------------------------------------------------------
          Bit | Name    | Description                                                                  
        ------+---------+------------------------------------------------------------------------------
           31 | WADR_WE |                                                                              
        ------+---------+------------------------------------------------------------------------------
        25:16 | WADR    | Write address for the next entry in the TLP (each entry is 8 dwords)         
        ------+---------+------------------------------------------------------------------------------
           15 | RADR_WE |                                                                              
        ------+---------+------------------------------------------------------------------------------
        12:00 | RADR    | Read address for the next entry to be read from the TLP log in 32-bit words. 
        ------+---------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_LOG_RDAT']='''

    0x1E70:    DFA_IPP_LOG_RDAT - IPP TLP Log Read Data


        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:00 | DATA  | TLP log read back data                                                  
              |       | The two log formats supported are: (cmpln = completion stamp indicator) 
              |       | TLP =                                                                   
              |       | { header DW0,                                                           
              |       | header DW1,                                                             
              |       | header DW2,                                                             
              |       | header DW3,                                                             
              |       | { cmpln, Err, RTC[10:0]},                                               
              |       | 0, 0, 0}                                                                
              |       | Completion stamp =                                                      
              |       | { RTC[19:0],                                                            
              |       | { trig'd, log_en_status, Err_status[5:0]},                              
              |       | status,                                                                 
              |       | 0,                                                                      
              |       | 0,                                                                      
              |       | { cmpln, Err, RTC[10:0]},                                               
              |       | 0, 0, 0}                                                                
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_IPP_PKT_ERR']='''

    0x1E74:    DFA_IPP_PKT_ERR - IPP Packet Error Status


        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
           05 | BYTE  | Byte enables not set to 32bits              
        ------+-------+---------------------------------------------
           04 | TYPE  | Unsupported type received                   
        ------+-------+---------------------------------------------
           03 | POIS  | Detected packet with the poison bit set     
        ------+-------+---------------------------------------------
           02 | LEN   | Length of packet received was not correct   
        ------+-------+---------------------------------------------
           01 | FRM   | Error with SOP or EOP, indicated sync issue 
        ------+-------+---------------------------------------------
           00 | PCIE  | PCIe Interface Error Received               
        ------+-------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_LFSR']='''

    0x1E10:    DFA_LFSR - LFSR data checker for DMA commands

        Reading this register causes it to advance to the next number in the sequence. Writing to this register updates the SEED and generates an error if the write value does not equal the next value in the sequence. The error is set in DFAERR, which can be cleared after the seed is written before further testing.
        For MRwrite testing this provides a seed for the transfer of data from the DFA_LFSR to the CPU. The value written will be the first value transferred to CPU memory.
        For MRread testing this provides a seed for checking the transfer of data from the CPU to the DFA_LFSR. The seed value plus 1 sequence step is the first value expected in the transfer. After the seed value is written the LFSR_ERR bit in DFA_CSR should be cleared before test transfer is executed.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                
        ------+-------+----------------------------------------------------------------------------------------------------------------------------
        31:00 | SEED  | Current value for the 32-bit LFSR represented by the polynomial 2**(32) + 2**(22) + 2**(2) + 2**(1) + 1. Bit 0 is the LSB. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_LINK_STAT0']='''

    0x1ED0:    DFA_LINK_STAT0 - DFA PCIe Link config status

        Read back of cfg_ outputs from the PCIe IP module, indicating link status.

        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                             
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        29:24 | LTSSM     | Shows the current LTSSM state.                                                                                                          
              |           | 00: Detect.Quiet                                                                                                                        
              |           | 01: Detect.Active                                                                                                                       
              |           | 02: Polling.Active                                                                                                                      
              |           | 03: Polling.Compliance                                                                                                                  
              |           | 04: Polling.Configuration                                                                                                               
              |           | 05: Configuration.Linkwidth.Start                                                                                                       
              |           | 06: Configuration.Linkwidth.Accept                                                                                                      
              |           | 07: Configuration.Lanenum.Accept                                                                                                        
              |           | 08: Configuration.Lanenum.Wait                                                                                                          
              |           | 09: Configuration.Complete                                                                                                              
              |           | 0A: Configuration.Idle                                                                                                                  
              |           | 0B: Recovery.RcvrLock                                                                                                                   
              |           | 0C: Recovery.Speed                                                                                                                      
              |           | 0D: Recovery.RcvrCfg                                                                                                                    
              |           | 0E: Recovery.Idle                                                                                                                       
              |           | 10: L0                                                                                                                                  
              |           | 11-16: Reserved                                                                                                                         
              |           | 17: L1.Entry                                                                                                                            
              |           | 18: L1.Idle                                                                                                                             
              |           | 19-1A: Reserved                                                                                                                         
              |           | 20: Disabled                                                                                                                            
              |           | 21: Loopback_Entry_Master                                                                                                               
              |           | 22: Loopback_Active_Master                                                                                                              
              |           | 23: Loopback_Exit_Master                                                                                                                
              |           | 24: Loopback_Entry_Slave                                                                                                                
              |           | 25: Loopback_Active_Slave                                                                                                               
              |           | 26: Loopback_Exit_Slave                                                                                                                 
              |           | 27: Hot_Reset                                                                                                                           
              |           | 28: Recovery_Equalization_Phase0                                                                                                        
              |           | 29: Recovery_Equalization_Phase1                                                                                                        
              |           | 2a: Recovery_Equalization_Phase2                                                                                                        
              |           | 2b: Recovery_Equalization_Phase3                                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        22:18 | LEC       | Local Error Conditions: Error priority is noted and Priority 0                                                                          
              |           | has the highest priority.                                                                                                               
              |           | 00000b - Reserved                                                                                                                       
              |           | 00001b - Physical Layer Error Detected (Priority 16)                                                                                    
              |           | 00010b - Link Replay Timeout (Priority 12)                                                                                              
              |           | 00011b - Link Replay Rollover (Priority 13)                                                                                             
              |           | 00100b - Link Bad TLP Received (Priority 10)                                                                                            
              |           | 00101b - Link Bad DLLP Received (Priority 11)                                                                                           
              |           | 00110b - Link Protocol Error (Priority 9)                                                                                               
              |           | 00111b - Replay Buffer RAM Correctable ECC Error (Priority                                                                              
              |           | 22)                                                                                                                                     
              |           | 01000b - Replay Buffer RAM Uncorrectable ECC Error                                                                                      
              |           | (Priority 3)                                                                                                                            
              |           | 01001b - Receive Posted Request RAM Correctable ECC Error                                                                               
              |           | (Priority 20)                                                                                                                           
              |           | 01010b - Receive Posted Request RAM Uncorrectable ECC                                                                                   
              |           | Error (Priority 1)                                                                                                                      
              |           | 01011b - Receive Completion RAM Correctable ECC Error                                                                                   
              |           | (Priority 21)                                                                                                                           
              |           | 01100b - Receive Completion RAM Uncorrectable ECC Error                                                                                 
              |           | (Priority 2)                                                                                                                            
              |           | 01101b - Receive Posted Buffer Overflow Error (Priority 5)                                                                              
              |           | 01110b - Receive Non Posted Buffer Overflow Error (Priority                                                                             
              |           | 6)                                                                                                                                      
              |           | 01111b - Receive Completion Buffer Overflow Error (Priority                                                                             
              |           | 7)                                                                                                                                      
              |           | 10000b - Flow Control Protocol Error (Priority 8)                                                                                       
              |           | 10001b - Transmit Parity Error Detected (Priority 4)                                                                                    
              |           | 10010b - Unexpected Completion Received (Priority 15)                                                                                   
              |           | 10011b - Completion Timeout Detected (Priority 14)                                                                                      
              |           | 10100b - AXI4ST RQ INTFC Packet Drop (Priority 17)                                                                                      
              |           | 10101b - AXI4ST CC INTFC Packet Drop (Priority 18)                                                                                      
              |           | 10110b - AXI4ST CQ Poisoned Drop (Priority 19)                                                                                          
              |           | 10111b - User Signaled Internal Correctable Error (Priority                                                                             
              |           | 23)                                                                                                                                     
              |           | 11000b - User Signaled Internal Uncorrectable Error (Priority                                                                           
              |           | 0)                                                                                                                                      
              |           | 11001b - 11111b  -  Reserved                                                                                                            
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
           17 | FED       | Fatal Error Detected, sticky bit                                                                                                        
              |           | In the Endpoint mode, the block activates this output for one cycle when it has detected a fatal error and its reporting is not masked. 
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
           16 | NFED      | Non Fatal Error Detected, sticky bit.                                                                                                   
              |           | In the Endpoint mode, the block activates this output                                                                                   
              |           | for one cycle when it has detected a non fatal error and                                                                                
              |           | its reporting is not masked                                                                                                             
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
           15 | CED       | Correctable Error Detected, sticky bit                                                                                                  
              |           | In the Endpoint mode, the Block activates this output                                                                                   
              |           | for one cycle when it has detected a correctable error                                                                                  
              |           | and its reporting is not masked.                                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        14:13 | PWR_STATE | Current power state of the PCI Express link, and is valid                                                                               
              |           | when cfg_phy_link_status[1:0] == 11b (DL Initialization is                                                                              
              |           | complete).                                                                                                                              
              |           | 00: L0                                                                                                                                  
              |           | 01: TX L0s                                                                                                                              
              |           | 10: L1                                                                                                                                  
              |           | 11: L2/3 Ready                                                                                                                          
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        12:10 | MXRDREQ   | Max_Read_Request_Size                                                                                                                   
              |           | This signal outputs the maximum read request size from                                                                                  
              |           | Device Control register bits 14 down to 12. This field sets the                                                                         
              |           | maximum Read Request size for the logic as a Requester.                                                                                 
              |           | The logic must not generate Read Requests with size                                                                                     
              |           | exceeding the set value.                                                                                                                
              |           | 000b: 128 bytes maximum Read Request size                                                                                               
              |           | 001b: 256 bytes maximum Read Request size                                                                                               
              |           | 010b: 512 bytes maximum Read Request size                                                                                               
              |           | 011b: 1024 bytes maximum Read Request size                                                                                              
              |           | 100b: 2048 bytes maximum Read Request size                                                                                              
              |           | 101b: 4096 bytes maximum Read Request size                                                                                              
              |           | Other values are reserved                                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        09:08 | MXPAYLD   | Max_Payload_Size                                                                                                                        
              |           | This signal outputs the maximum payload size from Device                                                                                
              |           | Control register bits 7 down to 5. This field sets the                                                                                  
              |           | maximum TLP payload size. As a Receiver, the logic must                                                                                 
              |           | handle TLPs as large as the set value. As a Transmitter, the                                                                            
              |           | logic must not generate TLPs exceeding the set value.                                                                                   
              |           | 00b: 128 bytes maximum payload size                                                                                                     
              |           | 01b: 256 bytes maximum payload size                                                                                                     
              |           | 10b: 512 bytes maximum payload size                                                                                                     
              |           | 11b: 1024 bytes maximum payload size                                                                                                    
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        07:06 | SPEED     | Current Link Speed                                                                                                                      
              |           | This signal outputs the current link speed of the given PCI                                                                             
              |           | Express Link.                                                                                                                           
              |           | 00b: 2.5 GT/s PCI Express Link Speed                                                                                                    
              |           | 01b: 5.0 GT/s PCI Express Link Speed                                                                                                    
              |           | 10b: 8.0 GT/s PCI Express Link Speed, this is the expected state                                                                        
              |           | 11b: Reserved                                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        05:04 | WIDTH     | Negotiated Link Width                                                                                                                   
              |           | This output indicates the negotiated width of the given PCI                                                                             
              |           | Express Link and is valid when cfg_phy_link_status[1:0] ==                                                                              
              |           | 11b (DL Initialization is complete).                                                                                                    
              |           | Negotiated Link Width values:                                                                                                           
              |           | 000b = x1                                                                                                                               
              |           | 001b = x2                                                                                                                               
              |           | 010b = x4, this is the expected state                                                                                                   
              |           | 011b = x8                                                                                                                               
              |           | 100b = x16                                                                                                                              
              |           | Other values are reserved                                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
        03:02 | STAT      | Status of the PCI Express link.                                                                                                         
              |           | 00b: No receivers detected                                                                                                              
              |           | 01b: Link training in progress                                                                                                          
              |           | 10b: Link up, DL initialization in progress                                                                                             
              |           | 11b: Link up, DL initialization completed, this is the expected state                                                                   
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------
           00 | DWN       | Link Down, expected state is 0                                                                                                          
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_LINK_STAT1']='''

    0x1ED4:    DFA_LINK_STAT1 - DFA PCIe Link config status

        Read back of cfg_ outputs from the PCIe IP module,, indicating link status.

        ------+---------+---------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                   
        ------+---------+---------------------------------------------------------------------------------------------------------------
        11:04 | BUSN    | Bus Number Captured from received CfgWr Type0 is presented. Active only in the Endpoint Configuration. 8 bits 
        ------+---------+---------------------------------------------------------------------------------------------------------------
        03:02 | TXSTATE | Current TX Active State Power Management L0s State:                                                           
              |         | Encoding is listed below and valid when cfg_ltssm_state is                                                    
              |         | indicating L0:                                                                                                
              |         | TX_NOT_IN_L0s = 0 expected state                                                                              
              |         | TX_L0s_ENTRY = 1                                                                                              
              |         | TX_L0s_IDLE = 2                                                                                               
              |         | TX_L0s_FTS = 3                                                                                                
        ------+---------+---------------------------------------------------------------------------------------------------------------
        01:00 | RXSTATE | Current RX Active State Power Management L0s State:                                                           
              |         | Encoding is listed below and valid when cfg_ltssm_state is                                                    
              |         | indicating L0:                                                                                                
              |         | RX_NOT_IN_L0s = 0 expected state                                                                              
              |         | RX_L0s_ENTRY = 1                                                                                              
              |         | RX_L0s_IDLE = 2                                                                                               
              |         | RX_L0s_FTS = 3                                                                                                
        ------+---------+--------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_CMP0']='''

    0x1E80:    DFA_OPA_LOG_CMP0 - OPA TLP Log Trigger Compare DW0

        This register works in conjunction with DFA_OPA_LOG_CSR and DFA_OPA_LOG_MSK0 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        31:00 | CMP   | Compare bits for PCIe DW0: 
              |       | {Address[31:2], 00b}       
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_CMP1']='''

    0x1E84:    DFA_OPA_LOG_CMP1 - OPA TLP Log Trigger Compare DW1

        This register works in conjunction with DFA_OPA_LOG_CSR and DFA_OPA_LOG_MSK1 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        31:00 | CMP   | Compare bits for PCIe DW1: 
              |       | address[63:32]             
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_CMP2']='''

    0x1E88:    DFA_OPA_LOG_CMP2 - OPA TLP Log Trigger Compare DW2

        This register works in conjunction with DFA_OPA_LOG_CSR and DFA_OPA_LOG_MSK2 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe DW2:                                       
              |       | {RequesterID[15:0], PoisonedReq, ReqType[3:0], DwordCount[10:0]} 
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_CMP3']='''

    0x1E8C:    DFA_OPA_LOG_CMP3 - OPA TLP Log Trigger Compare DW3

        This register works in conjunction with DFA_OPA_LOG_CSR and DFA_OPA_LOG_MSK3 to define the trigger condition which stops logging into the OPA log RAM.

        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:00 | CMP   | Compare bits for PCIe DW3:                                              
              |       | {FrcECRC, Attr[2:0], TC[2:0], ReqIDenable, CompleterID[15:0], TAG[7:0]} 
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_CSR']='''

    0x1E78:    DFA_OPA_LOG_CSR - OPA TLP Log Capture Setup

        This register controls the trigger, trigger source, log size and capture enable bits.
        Once capture is enabled, the OPA log RAM is written with headers which conform to the filter settings (see DFA_OPA_LOG_FILT).  The trigger control determines the stop condition for logging.  The size field determines how many subsequent headers are logged after the trigger occurs.  A completion stamp is logged as the last entry.  The capture enable bit clears to 0 when a trigger occurs.  Alternatively, it can be forced to 0 to force a trigger.
        The (local) trigger is determined by the DFA_OPA_LOG_CSR (BAR_MSK, BAR_CMP, SEL) and the DFA_OPA_LOG_CMPx and DFA_OPA_LOG_MSKx registers.  The BAR number and 4 header dwords can be completely specified to define the trigger.  There is also a global trigger source that ORs together triggers from IPP, OPA and Segment, if the GBL bit is set.  The OPA can trigger off this global trigger if the SEL bit it set, otherwise it uses the locally-defined trigger.
        The reset value of this register ensures that logging is continuously occurring from reset, since the default BAR_MSK/BAR_CMP settings are never met and thus the trigger never occurs.  (The DFA_OPA_LOG_FILT reset value also ensures all header types are captured.)

        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                                                                                                                
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | SIZE_WE |                                                                                                                                                                                                                                                                                                                                                                            
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        12:05 | SIZE    | The number of headers to capture after the trigger, not including the capture completion stamp which is always written regardless of this registers setting. A zero will only capture the completion stamp, a 255 will capture 255 headers plus the completion stamp                                                                                                       
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | TRIG_WE | WE [3:2]                                                                                                                                                                                                                                                                                                                                                                   
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | GBL     | Determines whether the local trigger is also a global trigger source. Set to 1 to pass the local trigger to the global trigger bus, where it is ORed with global triggers from other segments, ipp and opa modules.                                                                                                                                                        
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SEL     | Determines whether trigger source is global or local. Set to 0 to trigger from the local trigger logic or 1 to trigger from the global trigger source.                                                                                                                                                                                                                     
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | EN_WE   |                                                                                                                                                                                                                                                                                                                                                                            
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | EN      | This will cause the log to start capturing based on filter selects, and also listen for a trigger. Once the trigger condition is met and the requested number of entries has been captured, this bit will be cleared. If SW clears this bit from a one to a zero, it will cause a single completion log entry to stamp the last capture point. Reset value is one, enabled 
        ------+---------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_FILT']='''

    0x1E7C:    DFA_OPA_LOG_FILT - OPA TLP Log Capture Filter

        This register determines which header types are captured in the OPA log RAM.  A BAR mask can be set such that multiple BAR's headers can be captured.  The reset value captures all types and all BARs.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           08 | TYPE_EN_WE | WE [7:2]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | CPLD_EN    | CPLd capture filter enable NOT APPLICABLE                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           06 | CPL_EN     | CPL capture filter enable NOT APPLICABLE                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           05 | MW64_EN    | 64bit MRw capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | MW32_EN    | 32bit MRw capture filter enable NOT APPLICABLE                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           03 | MR64_EN    | 64bit MRr capture filter enable                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | MR32_EN    | 32bit MRr capture filter enable NOT APPLICABLE                                                   
        ------+------------+--------------------------------------------------------------------------------------------------
           01 | CAP_EN_WE  |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           00 | CAP_EN     | Capture filter enable; a low will capture all packets, high will depend on bits of this register 
              |            | Control bits - 7:2                                                                               
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_MSK0']='''

    0x1E90:    DFA_OPA_LOG_MSK0 - OPA TLP Log Trigger Mask DW0


        ------+-------+--------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW0 trigger compare: A one in any bit enables the compare of the associated bit in DFA_OPA_LOG_CMP0 
        ------+-------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_MSK1']='''

    0x1E94:    DFA_OPA_LOG_MSK1 - OPA TLP Log Trigger Mask DW1


        ------+-------+--------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW1 trigger compare: A one in any bit enables the compare of the associated bit in DFA_OPA_LOG_CMP1 
        ------+-------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_MSK2']='''

    0x1E98:    DFA_OPA_LOG_MSK2 - OPA TLP Log Trigger Mask DW2


        ------+-------+--------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW2 trigger compare: A one in any bit enables the compare of the associated bit in DFA_OPA_LOG_CMP2 
        ------+-------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_MSK3']='''

    0x1E9C:    DFA_OPA_LOG_MSK3 - OPA TLP Log Trigger Mask DW3


        ------+-------+--------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------
        31:00 | MSK   | Mask for DW3 trigger compare: A one in any bit enables the compare of the associated bit in DFA_OPA_LOG_CMP3 
        ------+-------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_PTR']='''

    0x1EA0:    DFA_OPA_LOG_PTR - OPA TLP Log Read  and amp; Write Addresses


        ------+---------+--------------------------------------------------------------------------------
          Bit | Name    | Description                                                                    
        ------+---------+--------------------------------------------------------------------------------
           31 | WADR_WE |                                                                                
        ------+---------+--------------------------------------------------------------------------------
        25:16 | WADR    | Write address for the next entry in the TLP log. Note: each entry is 8 dwords. 
        ------+---------+--------------------------------------------------------------------------------
           15 | RADR_WE |                                                                                
        ------+---------+--------------------------------------------------------------------------------
        12:00 | RADR    | Read address for the next entry to be read from the TLP log in 32bit words     
        ------+---------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_LOG_RDAT']='''

    0x1EA8:    DFA_OPA_LOG_RDAT - OPA TLP Log Read Data


        ------+-------+-------------------------------------------------------------------------
          Bit | Name  | Description                                                             
        ------+-------+-------------------------------------------------------------------------
        31:00 | DATA  | TLP log readback data                                                   
              |       | The two log formats supported are: (cmpln = completion stamp indicator) 
              |       | TLP =                                                                   
              |       | { header DW0,                                                           
              |       | header DW1,                                                             
              |       | header DW2,                                                             
              |       | header DW3,                                                             
              |       | { cmpln, Err, RTC10:0},                                                 
              |       | 0, 0, 0}                                                                
              |       | Completion stamp =                                                      
              |       | { RTC[19:0],                                                            
              |       | { trig'd, log_en_status, Err_status5:0},                                
              |       | status,                                                                 
              |       | 0,                                                                      
              |       | 0,                                                                      
              |       | { cmpln, Err, RTC10:0},                                                 
              |       | 0, 0, 0}                                                                
        ------+-------+------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DFA_OPA_PKT_ERR']='''

    0x1EAC:    DFA_OPA_PKT_ERR - OPA Packet Error Status


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
           01 | LEN   | Error with packet length from DMA 
        ------+-------+-----------------------------------
           00 | CMD   | Bad command received from DMA     
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_ADC_IMM_DATA']='''

    0x0244:    DIG_ADC_IMM_DATA - Latest samples from the dual-ADC device

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.
        Always contains the latest sample data from the dual-ADC device.
        Note that the format of the data in this register may be different from that received on the Xilinx JESD interface IP core.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        15:00 | VAL   | 16-bit sample value 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CAPTURE_ADR']='''

    0x0264:    DIG_CAPTURE_ADR - Capture start address register

        Capture address register.

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                   
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        29:00 | VAL   | The start address in DDR memory for the next capture operation. Note that this represents the memory address for the 32 bit compressed sample location.                       
              |       | VAL must be modulo-16 so that DDR accesses are aligned on 512-bit boundaries.                                                                                                 
              |       | The least significant four bits of VAL when used are fixed at `h0 to enforce the modulo-16 restriction.                                                                       
              |       | Note that any write to this register while a capture operation is in progress will change the value of VAL but will not change the start address used in the current capture. 
              |       | Software is not allowed to change the value of VAL while a capture is in progress.                                                                                            
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CAPTURE_CNT']='''

    0x0268:    DIG_CAPTURE_CNT - The number of samples actually recorded


        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                      
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | The number of samples actually recorded during the last capture.                                                                                                                                                                 
              |       | The value of VAL is cleared to 0 when the capture engine is armed either by a software write of a logic 1 to the DIG_CONTROL register CAPTURE_ARM bit, or a backplane ARM trigger putting the capture engine in the armed state. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CAPTURE_SZ']='''

    0x0260:    DIG_CAPTURE_SZ - Capture size register

        Capture size.

        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                             
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | The number of samples to capture in the next digitize operation.  For real-only data, a sample is a 16-bit real-only value.  For complex data, a sample is a 32-bit I-Q component pair. 
              |       | The value written to this register should be modulo-2 for real-only samples and modulo-1 for complex samples. with a minimum value of 128 (0x80)                                        
              |       | Note that the least significant bit of this register is fixed at `h0 to enforce the modulo-2 requirement for real-only captures. For complex captures, no such restriction is enforced. 
              |       | The maximum number of samples that can be captured for each channel is 2G for real-only data and 1G for complex data.                                                                   
              |       | Any write to this register while a capture operation is in progress will change its value, VAL, but will have no effect on the number of samples to capture in the current operation.   
              |       | Software is not allowed to change the value of VAL while a capture is in progress.                                                                                                      
              |       | Note that if a non modulo-2 value is written (for real-only captures), the least significant bit will be ignored and assumed to be 0.                                                   
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CAP_DATA']='''

    0x0248:    DIG_CAP_DATA - Hydrant for internal FPGA capture memory

        IMPORTANT NOTE: THIS HYDRANT IS INCLUDED FOR DEBUG ONLY.
        This is the hydrant for access to the FPGA-internal capture memory.
        Data access hydrant for on-FPGA waveform capture memory. Note that each data address location stores a single 16-bit two's complement sample.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        15:00 | VAL   | 16-bit sample value 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CAP_DATA_P']='''

    0x024C:    DIG_CAP_DATA_P - Address pointer for DIG_CAP_DATA

        Address pointer for the waveform capture data hydrant, DIG_CAP_DATA

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        09:00 | ADR   | Sample address for waveform capture memory 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_CONTROL']='''

    0x0204:    DIG_CONTROL - Control of DIG operations


        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           31 | DDC_EN_WE          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | DDC_EN             | Enables the corresponding Channel DDC at the input to the decimate-by-2 FIR filter chain. The DDC can be used with any ADC decimation setting but not when the ADC mixers are used. When enabled, the DDC will reduce data from the ADC from multi-rate data (8, 4, or 2 samples per JESD clock for ADC decimations of 1, 2, 3, 4, 6, and 8) to single-rate data (1 sample per JESD clock by discarding 7 out of 8 samples and retaining only every 8th sample.                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           29 | XSEG_START_EN_WE   |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           28 | XSEG_START_EN      | Selects the cross-segment start trigger as the trigger source for data capture for the associated Channel.                                                                                                                                                                                                                                                                                                                                                                                                                                
              |                    | 0 ... Do not use the cross-segment start trigger.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
              |                    | 1 ... Use the cross-segment start trigger.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
              |                    | Note that this bit overrides the START_MODE bit in this register.                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | TEST_DDS_EN_WE     |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | TEST_DDS_EN        | Write this bit with a logic 1 to enable the Test DDS Sine Wave generator in the Sailboat digitizer datapath. A write of a logic 0 to this bit will disable the DDS in the digitizer datapath (the datapath source can then be the Pattern Generator, Ramp Generator, or ADC data) and stop its phase increment process.                                                                                                                                                                                                                   
              |                    | A transition of a logic 0 to a logic 1 for this bit, for all resources in the same register write operation will synchronize the DDS' for channel 2 and Channel 2 if they are programmed to the same frequency; they will operate in-phase.                                                                                                                                                                                                                                                                                               
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | PWR_DEL_COMP_EN_WE |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | PWR_DEL_COMP_EN    | Enables capture engine data delay to compensate for data delays to the power measurement engine when a power envelope capture start trigger is used.  If this bit is asserted, the delay from the sample reorder block to the capture engine is modified to match the delay from the sample reorder block to the power measurement engine.                                                                                                                                                                                                
              |                    | IMPORTANT NOTE: THIS BIT SHOULD BE SET TO A 1 ONLY WHEN THE POWER ENVELOPE START TRIGGER IS IN USE.                                                                                                                                                                                                                                                                                                                                                                                                                                       
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | PATGEN_SYNC_WE     |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | PATGEN_SYNC        | Synchronizes the PATGEN_EN bit with the UTP Sync period when transitioning from a 0 to 1, i.e., when the PATGEN_EN bit is written to change from a 0 to a 1, the PATGEN engine will be enabled at the start of the next UTP synchronization period as specified in register DIG_CAPTURE_SZ register (used to be DIG_UTP_PERIOD register but this changed from FS v0.107 forward when support for modulo-2 (real-only data) and modulo-1 (complex data) sample sizes in capture, UTP averaging, and power measure operations).             
              |                    | 0 ... PATGEN_EN bit enables the PATGEN engine when the register bit transitions from a 0 to a 1.                                                                                                                                                                                                                                                                                                                                                                                                                                          
              |                    | 1 ... PATGEN_EN register bit transition from a 0 to a 1 enables the PATGEN engine synchronously with the start of the next UTP sync period.                                                                                                                                                                                                                                                                                                                                                                                               
              |                    | If PATGEN _SYNC is written from a logic 0 to a logic 1 while the PATGEN engine is running (PATGEN_EN is already a logic 1), it will only have a UTP synchronization effect the next time the PATGEN_EN register bit transitions from a logic 0 to a logic 1.                                                                                                                                                                                                                                                                              
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           21 | DSP_RST            | A write of a logic 1 to this bit will reset the DSP datapath; this includes all decimation FIR filters.                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |                    | This is a self-clearing bit.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           20 | PATGEN_RATE_WE     |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        19:18 | PATGEN_RATE        | Specifies the rate at which the Pattern Generator Address Generator increments in units of JESD (Sailboat DSP datapath) clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                     
              |                    | 0 ... Address Generator increments by 1 every clock cycle.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
              |                    | 1 ... Address Generator increments by 1 every 32 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                    | 2 ... Address Generator increments by 1 every 64 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                    | 3 ... Address Generator increments by 1 every 128 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | PATGEN_EN_WE       |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | PATGEN_EN          | Enables the Pattern Generator for the associated channel. When enabled, the Pattern Generator continually reads through the 8Kx16-bit Pattern Memory from address 0 to address 8191.                                                                                                                                                                                                                                                                                                                                                      
              |                    | 0 ... Pattern Generator not enabled; Sample Reorder block output data used for downstream processing.                                                                                                                                                                                                                                                                                                                                                                                                                                     
              |                    | 1 ... Pattern Generator Enabled. Pattern Generator data replaces Sample Reorder block data for downstream processing.                                                                                                                                                                                                                                                                                                                                                                                                                     
              |                    | Note that the PATGEN engine can be enabled synchronously with the start of the next UTP sync period using the PATGEN_SYNC bit.                                                                                                                                                                                                                                                                                                                                                                                                            
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | TEST_RAMP_EN_WE    |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | TEST_RAMP_EN       | Enables the test ramp generator (see register DIG_TEST_RAMP_GEN).                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
              |                    | When this bit is written, the ramp generator will start at its maximum negative value and count until it reaches its maximum positive value, and then repeat that ramp indefinitely.                                                                                                                                                                                                                                                                                                                                                      
              |                    | Note that the TEST_RAMP_EN bits for the two DIG_CONTROL register resources are OR'd together in the register clock domain so that a single, synchronized enable signal is used for both channels in the JESD clock (DSP datapath clock) domain.                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | ARM_DELAY_EN_WE    |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | ARM_DELAY_EN       | Enable the same delay in the arm trigger path that is used in the start trigger path.                                                                                                                                                                                                                                                                                                                                                                                                                                                     
              |                    | 0 ... Do not apply the start trigger path delay (DIG_TRG_POS_DEL + DIG_DPATH_DEL) to the arm trigger path.                                                                                                                                                                                                                                                                                                                                                                                                                                
              |                    | 1 ... Apply the start trigger path delay (DIG_TRG_POS_DEL + DIG_DPATH_DEL) to the arm trigger path.                                                                                                                                                                                                                                                                                                                                                                                                                                       
              |                    | IMPORTANT NOTE: ALTHOUGH THE ARM TRIGGER CAN BE SUBJECT TO THE SAME POSITIVE DELAY AS THE START TRIGGER, IT IS NOT AFFECTED BY ANY NEGATIVE DELAY SETTINGS; NEGATIVE DELAY SETTINGS DO NOT APPLY TO THE ARM TRIGGER.                                                                                                                                                                                                                                                                                                                      
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | UTP_EN_WE          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | UTP_EN             | Enable multiple UTP captures.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                    | 0 ... UTP captures disabled.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
              |                    | 1 ... UTP captures enabled.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
              |                    | When enabled, the capture will perform a number of successive captures as specified in the DIG_NUM_AVG_REQ register. Each successive capture is under start trigger control with each trigger being delayed to coincide with the start of the next UTP period as specified in register DIG_CAPTURE_SZ (used to be DIG_UTP_PERIOD but this changed in FS v0.107 forward as a result of introducing support for modulo-2 (real-only data) and modulo-1 (complex data) sample sizes in capture, UTP averaging and power measure operations). 
              |                    | Each successive UTP cycle is stored at the next modulo-16 address in capture memory. Each module-16 address stores a 32-bit quantity  -  1 complex sample or 2 real-only samples. Not to be confused with modulo restrictions on capture size, UTP averaging and power measure size.                                                                                                                                                                                                                                                      
              |                    | The CAPTURE_ARM bit will be automatically cleared when all UTP cycle captures are complete.                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | START_MODE_WE      |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | START_MODE         | Select between power envelope start triggering and CPU/Backplane start triggering.                                                                                                                                                                                                                                                                                                                                                                                                                                                        
              |                    | If START_MODE is a logic 0 then, if the CAPTURE_ARM bit is set to a logic 1, either a backplane trigger or a write of a logic 1 to the CAPTURE_START bit will initiate a digitzer capture.                                                                                                                                                                                                                                                                                                                                                
              |                    | 0 ... CPU/Backplane triggering                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                    | 1 ... Power envelope triggering                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
              |                    | Note that this bit can be overridden by the XSEG_START_EN bit in this register; if the XSEG_START_EN bit is set to a logic 1, then the cross-segment start trigger is used as the capture start trigger regardless of whether START_MODE is a logic 0 or a logic 1.                                                                                                                                                                                                                                                                       
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | CAPTURE_ARM_WE     |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CAPTURE_ARM        | Arms the capture and measurement engines so that the next start event (CAPTURE_STOP bit write, backplane trigger, or Power Envelope event) will initiate a capture and a power measurement operation.                                                                                                                                                                                                                                                                                                                                     
              |                    | Arm will remain high until one of the following events occurs, at which time it will be deasserted low:                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |                    | A ... The number of  loops specified in DIG_NUM_LOOPS_REQ have been captured, the number of UTPs specified in DIG_NUM_AVG_REQ have been captured (if UTP captures are enabled), and samples specified in register DIG_CAPTURE_SZ for the final loop/UTP have been captured.                                                                                                                                                                                                                                                               
              |                    | B ... The CAPTURE_ARM bit is cleared by software (this will stop any capture and power measurement in-progress and return the capture engine to the IDLE state).                                                                                                                                                                                                                                                                                                                                                                          
              |                    | C ... The CAPTURE_STOP bit is written with a logic 1, which aborts any capture or power measurement in progress and returns the capture engine to the IDLE state.                                                                                                                                                                                                                                                                                                                                                                         
              |                    | Note that a write of a logic 1 to the CAPTURE_ARM bit while the CAPTURE_ARM bit is already a logic 1 will be ignored.                                                                                                                                                                                                                                                                                                                                                                                                                     
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | ADC_DATA_INVERT_WE |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | ADC_DATA_INVERT    | Controls whether or not samples for the associated ADC have their polarities inverted or not.                                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                    | 0 ... ADC sample polarity not inverted.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |                    | 1 ... ADC sample polarity inverted.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | ADC_OVERRANGE_CLR  | A write of a logic 1 to this bit will clear the DIG_STATUS register ADC_OVERRANGE bit.                                                                                                                                                                                                                                                                                                                                                                                                                                                    
              |                    | This is a self-clearing bit and will always read back 0.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CAPTURE_STOP       | Write a logic 1 to this bit to stop a capture or power measurement that is in-progress and/or clear the CAPTURE_ARM bit and return the capture and power measurement engines to their idle states. When this bit is written with a logic 1, the DIG_STATUS register CAPTURE_BUSY bit should be polled to determine when the capture has been stopped.                                                                                                                                                                                     
              |                    | Any write to this bit while no capture is in-progress will be ignored and will have no effect.                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                    | This is a self-clearing bit and will always read back 0.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
        ------+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CAPTURE_START      | When the CAPTURE_ARM bit is set to a logic 1 and START_MODE is set to "CPU/Backplane", write a logic 1 to this bit to initiate a digitizer capture and power measurement operation.  This is a self-clearing bit.  Any write to this bit while a capture is in progress will be ignored.                                                                                                                                                                                                                                                  
              |                    | A write to this bit while CAPTURE_ARM is a logic 0 will be ignored.                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
              |                    | Note that the CAPTURE_ARM bit can be written in the same register write operation that writes the CAPTURE_START bit with a logic 1.                                                                                                                                                                                                                                                                                                                                                                                                       
              |                    | This is a self-clearing bit and will always read back 0.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DDR_BIST_CSR']='''

    0x021C:    DIG_DDR_BIST_CSR - Capture memory BIST control and status

        BIST for the entire DIG memory completes in less than 1.5 seconds.

        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                                                                                                                                                                                                                                                                                                             
        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | EDAT_PTR_WE |                                                                                                                                                                                                                                                                                                                                                                                         
        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:05 | EDAT_PTR    | Hydrant pointer for EDAT                                                                                                                                                                                                                                                                                                                                                                
        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | ERR         | BIST Error Flag. This is cleared upon the start of any BIST sequence.                                                                                                                                                                                                                                                                                                                   
        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DAT_SEL_WE  |                                                                                                                                                                                                                                                                                                                                                                                         
        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:01 | DAT_SEL     | 0: Alternating Ones and Zeros - most stressful case for SSO                                                                                                                                                                                                                                                                                                                             
              |             | 1: LFSR32  -  random shift register for a low stress test of address uniqueness                                                                                                                                                                                                                                                                                                         
              |             | 2: All zeros  -  used to clear the memory                                                                                                                                                                                                                                                                                                                                               
              |             | 3: All ones  -  used to check for single bit failures in the memory                                                                                                                                                                                                                                                                                                                     
        ------+-------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | START       | Writing a one to this register will start an SDRAM BIST. This bit will auto-clear to zero upon completion and can be used for polling purposes. While a BIST operation is in-progress (START==1), any writes to the BIST registers while a BIST operation is in-progress will have undefined results. Any write to the START bit while a BIST operation is in-progress will be ignored. 
        ------+-------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DDR_BIST_DPTH']='''

    0x0220:    DIG_DDR_BIST_DPTH - Capture memory BIST depth


        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                              
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against, in units of 32-bit words, starting from address zero. To test the entire memory, the value should be set to 0x7FFFFFF0.  (lower 4 bits are ignored, tied to zero). 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DDR_BIST_EADR']='''

    0x0224:    DIG_DDR_BIST_EADR - Capture memory BIST error address


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------
        30:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid only when the ERR bit in register DIG_DDR_BIST_CSR is set to a logic 1. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DDR_BIST_EDAT']='''

    0x0228:    DIG_DDR_BIST_EDAT - Capture memory BIST error bits


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | BITS  | This is the bit compare results for the first comparison between expected and actual values that resulted in a failure.                                                                                                                                            
              |       | Since the DDR4 memory interface is 512 bits wide, this register operates as an 16-deep hydrant.  The value at hydrant address 0 is bits [31:0], that at address 1 is bits [63:32], that at address 2 is bits [95:64], etc.                                         
              |       | A value of one for any bit indicates a compare failure with the corresponding bit in the expected value. A value of zero indicates a successfully comparison for that bit. This register is valid only when the ERR bit in register DIG_DDR_BIST_CSR is a logic 1. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DPATH_DEL']='''

    0x028C:    DIG_DPATH_DEL - ADC and Sailboat capture data path latency


        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                    
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | VAL_WE |                                                                                                                                                                                                                                
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL    | The total datapath delay from the ADC input to the Sailboat capture engine in units of Sailboat JESD clock cycles. This value varies with the ADC operating mode and level of block 2 decimation applied in the Sailboat FPGA. 
              |        | VAL is specified in terms of Sailboat JESD clock cycles.                                                                                                                                                                       
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_DSP']='''

    0x0274:    DIG_DSP - DSP configuration of both ADC and FPGA


        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                  | Description                                                                                                                                                                                                                                        
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           19 | DDC_DBG_WE            |                                                                                                                                                                                                                                                    
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | DDC_DBG               | When set to a logic 1, the output of the DDC will be connected directly to the capture memory input, bypassing the decimation FIR filter chain. This allows DDC output to be analyzed directly.                                                    
              |                       | THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | DDC_TEST_EN_WE        |                                                                                                                                                                                                                                                    
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | DDC_TEST_EN           | When set to a 1, the output from the FPGA DDC is the DDC DDS signal. No mixing with the ADC signals will occur.                                                                                                                                    
              |                       | THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | ADC_MAX_CODE_DETECTED | When this bit is set to a logic 1, a maximum positive or maximum negative ADC code has been received on the JESD link (before any down-conversion or Block 2 decimation has been applied in the Sailboat FPGA).                                    
              |                       | Note that this bit is momentary-cleared each time the capture engine starts capture.                                                                                                                                                               
              |                       | This is a sticky bit. Write this bit with a logic 1 to clear it to 0                                                                                                                                                                               
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | GAIN_2X_OVF_UNF       | This bit is set to a logic 1 if the result of applying the 2X gain specified using the GAIN_2X bit results in arithmetic overflow or underflow. When overflow or underflow is detected positive or negative saturation is applied, as appropriate. 
              |                       | Note that this bit is set only if data captured to capture memory generated an overflow or underflow condition.                                                                                                                                    
              |                       | This is a sticky bit. Write this bit with a logic 1 to clear it.                                                                                                                                                                                   
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | GAIN_2X_WE            |                                                                                                                                                                                                                                                    
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | GAIN_2X               | Apply a 2X (6dB) gain to the sample data received from the ADC device for the Channel corresponding to this resource.                                                                                                                              
              |                       | 0 ... Do not apply 2X gain.                                                                                                                                                                                                                        
              |                       | 1 ... Apply 2X gain.                                                                                                                                                                                                                               
              |                       | Note that the 2X gain is applied after any down conversion or Block 2 decimation that is applied in the FPGA and is applied to both capture data and data used in power envelope measurements/triggers                                             
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | FPGA_PWR_DECIM_WE     |                                                                                                                                                                                                                                                    
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        10:07 | FPGA_PWR_DECIM        | Number of stages of decimation in the FPGA for power data used for both power measurement and power envelope triggering. Each stage provides by-2 decimation.                                                                                      
              |                       | Values of 0 to 9 are legal values for this field.                                                                                                                                                                                                  
              |                       | A value of 0 means no decimation.  A value of 1 means decimate by 2, etc.                                                                                                                                                                          
              |                       | Values of 10 through 15 are illegal values for this field.                                                                                                                                                                                         
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | REAL_OR_CMPLX_WE      |                                                                                                                                                                                                                                                    
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | REAL_OR_CMPLX         | Specifies whether sample data is real-only or complex.                                                                                                                                                                                             
              |                       | 0 ... Real-only samples                                                                                                                                                                                                                            
              |                       | 1 ... Complex samples                                                                                                                                                                                                                              
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | FPGA_DSP_DECIM_WE     |                                                                                                                                                                                                                                                    
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        03:00 | FPGA_DSP_DECIM        | Specifies the number of stages of decimation FIR filters to use. Each stage provides by-2 decimation.                                                                                                                                              
              |                       | Values of 0 to 9 are legal values for this field.                                                                                                                                                                                                  
              |                       | A value of 0 means no decimation.  A value of 1 means decimate by 2, etc.                                                                                                                                                                          
              |                       | A value other than 0 requires decimation of 10 or greater in the ADC.                                                                                                                                                                              
              |                       | Values of 10 through 15 are illegal values for this field.                                                                                                                                                                                         
        ------+-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_JESD_CLK_FREQ']='''

    0x0208:    DIG_JESD_CLK_FREQ - JESD interface clock frequency measurement

        This register is used to measure the frequency of the JESD interface clock internal to the FPGA.  This clock is 1/8th the frequency of the converter clock.

        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                                                                                                                                                                                                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | CNT_OVF   | Indicates whether or not the CNT_RB field saturated at its maximum value.                                                                                                                                                                                                                                                                                 
              |           | 0  -  No saturation occurred.                                                                                                                                                                                                                                                                                                                             
              |           | 1  -  Saturation occurred.                                                                                                                                                                                                                                                                                                                                
              |           | This is a sticky bit. Write with a logic 1 to clear it.                                                                                                                                                                                                                                                                                                   
              |           | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                                                                                                                                                                      
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           24 | BUSY      | Asserted high when CNT_EN is written with a logic 1. Deasserted low when the one-shot clock edge count is complete and the result is available in field CNT_RB.                                                                                                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           23 | CLK_DET   | This bit detects the first occurrence of the JESD interface clock.                                                                                                                                                                                                                                                                                        
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        22:10 | CNT_RB    | The number of JESD interface clock cycles counted within the WINDOW. This count will stop when it reaches the maximum value of 8191. To clear this bit when initiating a measurement, write it with a logic 1 in the same write operation that writes CNT_EN with a 1.                                                                                    
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | WINDOW_WE |                                                                                                                                                                                                                                                                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:01 | WINDOW    | The field defines a window of time in which to allow the clock counter to count in units of 640nsec.                                                                                                                                                                                                                                                      
              |           | IMPORTANT NOTE  -  VALUES OF 0, 1, AND 255 ARE ILLEGAL FOR THIS REGISTER FIELD.  THIS RESTRICTION IS IMPOSED IN SOFTWARE.                                                                                                                                                                                                                                 
              |           | MIN WINDOW SIZE  -  1.280USEC.                                                                                                                                                                                                                                                                                                                            
              |           | MAX WINDOW SIZE  -  162.560USEC                                                                                                                                                                                                                                                                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CNT_EN    | Writing a 1 initiates a capture of the number of JESD clock edges within the window specified in the WINDOW field. This is a self-clearing bit. Note that writing this bit with a logic 1 initiates a one-shot capture of the frequency measurement. Any write to this bit while a capture is in progress (e.g., while BUSY is high) will have no effect. 
              |           | Writing a logic one to this bit will clear the CNT_RB field to 0.                                                                                                                                                                                                                                                                                         
        ------+-----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_JESD_CSR']='''

    0x025C:    DIG_JESD_CSR - JESD receive interface control and status


        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                                   
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | JESD_REG_RST  | Write a logic 1 to this bit to reset the registers internal to the JESD Xilinx IP cores.  This is a self-clearing bit. The DIG_JESD_CSR register JESD_RST_BUSY bit should be polled to determine when the reset process is complete.          
              |               | Note that this bit does not clear the JESD datapath and synchronization status. To reset the JESD datapath and synchronization status use the JESD_RST bit.                                                                                   
              |               | This bit can be written in the same register write operation that writes the JESD_RST bit to reset both the JESD registers and JESD datapath.                                                                                                 
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | JESD_RST_BUSY | Asserted high when either the DIG_JESD_CSR register JESD_RST bit or JESD_REG_RST bit is written with a logic 1. Deasserted low when the reset process (for both JESD_RST and JESD_REG_RST, if both are written at the same time) is complete. 
              |               | This bit is mirrored in the SAIL_STATUS register as DIG_JESD_RST_BUSY.                                                                                                                                                                        
        ------+---------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | JESD_RST      | Write a logic 1 to reset the JESD interface to the dual-ADC device. This is a self-clearing bit. The DIG_JESD_CSR register JESD_RST_BUSY bit should be polled to determine when the reset process is complete.                                
              |               | Note that this bit clears the JESD datapath and synchronization status only.  It does not reset the JESD core internal registers. To reset the JESD core internal registers use the JESD_REG_RST bit.                                         
              |               | This bit can be written in the same register write operation that writes the JESD_RST bit to reset both the JESD registers and JESD datapath.                                                                                                 
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_JESD_INTREG']='''

    0x022C:    DIG_JESD_INTREG - JESD-internal register access hydrant

        Internal register access hydrant for the DIG JESD interface. This hydrant provides direct access to the JESD-internal registers. For more details on the JESD registers refer to the Xilinx document, PG066, JESD204 LogiCORE Product Guide, v7.2, October 4, 2017.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        31:00 | VAL   | DIG JESD-internal register data. 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_JESD_INTREG_P']='''

    0x0230:    DIG_JESD_INTREG_P - Address for DG_JESD_INTREG hydrant

        Address pointer for the DIG JESD data hydrant, DIG_JESD_INTREG. Unlike most hydrant pointers this NOT incremented by read or write access to DIG_JESD_INTREG

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        15:00 | ADR   | JESD-internal register address. 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_JESD_PHY_DAT']='''

    0x026C:    DIG_JESD_PHY_DAT - JESD PHY AXI Lite Interface Hydrant

        Internal register access hydrant for the Xilinx DIG JESD PHY IP core AXI register interface. For more details on the PHY IP core AXI registers refer to the Xilinx document, PG198, JESD204 PHY v4.0, LogicCORE IP Product Guide, October 4, 2017.

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        31:00 | VAL   | DIG JESD PHY AXI register data. 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_JESD_PHY_DAT_P']='''

    0x0270:    DIG_JESD_PHY_DAT_P - Address pointer for DIG_JESD_PHY_DAT hydrant

        Address pointer for the DIG JESD PHY AXI register hydrant, DIG_JESD_PHY_DAT. Unlike most hydrant pointers this pointer is NOT incremented by read or write access to DIG_JESD_PHY_DAT.

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        11:00 | ADR   | JESD PHY AXI register address. 
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_MEMDAT']='''

    0x0214:    DIG_MEMDAT - Hydrant for external DDR4 capture memory

        IMPORTANT NOTE: THIS HYDRANT IS NOT FOR USE IN SPRINT 7 (ADC PHY). INSTEAD, FOR SPRINT 7, THE DIG_CAP_DATA HYDRANT SHOULD BE USED.
        This is the hydrant for access to the DDR4 capture memory.
        Note that this memory is really 1G (x32) deep for each digitizer channel.
        For real-only data capture, each 32-bit address location stores 2 consecutively capture 16-bit samples. The first sample captured is stored in bits [15:0] and the second sample captured is stored in bits [31:16].  Samples are stored as two's complement calues.  Successive pairs of real-only samples are stored at consecutive addresses in 32-bit memory, in order of increasing address.  An example of data organization for digitizer channel CH1 is given below. CH2 has the same data organization.
        Bit 31                  Bit 16   Bit 15                   Bit 0
        Address P+2: | 16-bit CH1 Sample 5 | 16-bit CH1 Sample 4 |      3rd Real-Only Sample pair
        Address P+1: | 16-bit CH1 Sample 3 | 16-bit CH1 Sample 2 |      2nd Real-Only Sample pair
        Address P:     | 16-bit CH1 Sample 1 | 16-bit CH1 Sample 0 |      1st Real-Only Sample pair
        For complex data, each 32-bit data location in capture memory stores a single complex sample. The 16-bit real component is stored in bits [15:0] and the imaginary 16-bit component is stored in bits [31:16].  Successively capture complex samples are stored at consecutive addresses in memory, in order of increasing address.  An example of complex data organization for digitizer channel CH1 is given below. The data organization for CH2 is the same.
        Bit 31                  Bit 16   Bit 15                   Bit 0
        Address P+3: | 16-bit CH1 Q-Sample 3    | 16-bit CH1 I-Sample 3    |    4th Complex Sample
        Address P+2: | 16-bit CH1 Q-Sample 2    | 16-bit CH1 I-Sample 2    |    3rd Complex Sample
        Address P+1: | 16-bit CH1 Q-Sample 1    | 16-bit CH1 I-Sample 1    |    2nd Complex Sample
        Address P:     | 16-bit CH1 Q-Sample 0    | 16-bit CH1 I-Sample 0    |    1st Complex Sample

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                               
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | A read of this register returns the data stored in DIG DDR4 memory at the address (in 32-bit address space) specified in register DIG_MEMDAT_P.                                                                                                                           
              |       | Note that in addition to returning the data stored at the address specified in register DIG_MEMDAT_P, the read operation initiates a cache load of DDR4 data at contiguous locations starting at the DIG_MEMDAT_P address to potentially accelerate subsequent CPU reads. 
              |       | A write to this register stores the write data in DIG DDR4 memory at the address (in 32-bit address space) specified in register DIG_MEMDAT_P.                                                                                                                            
              |       | 30.52uV is the lsb of the DIG capture sample. This is the LSB of the voltage at the ADC differential input and at an                                                                                                                                                      
              |       | input range of 2.00Vdpp                                                                                                                                                                                                                                                   
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_MEMDAT_P']='''

    0x0218:    DIG_MEMDAT_P - Address pointer for DIG_MEMDAT


        ------+-------+------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                        
        ------+-------+------------------------------------------------------------------------------------
        29:00 | ADR   | Address pointer associated with the 32-bit DDR4 hydrant register DIG_MEMDAT.       
              |       | The Value written for a read from MEMDAT must have the lower 4 bits equal to zero. 
        ------+-------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_MEM_CSR']='''

    0x0210:    DIG_MEM_CSR - Capture memory control and status


        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                       
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           10 | CPU_RW_Q_UNF     | CPU DDR4 read/write request queue underflow flag.                                                                                 
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           09 | CPU_RW_Q_OVF     | CPU DDR4 read/write request queue overflow flag.                                                                                  
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           08 | CPU_RW_Q_EMPTY   | CPU DDR4 read/write request queue empty flag.                                                                                     
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           07 | CPU_RDAT_Q_UNF   | CPU DDR4 read-return data queue underflow flag.                                                                                   
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           06 | CPU_RDAT_Q_OVF   | CPU DDR4 read-return data queue overflow flag.                                                                                    
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           05 | CPU_RDAT_Q_EMPTY | CPU DDR4 read-return data request queue empty flag.                                                                               
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           04 | CPU_COLLISION    | 0 -  No CPU DDR4 read or write request occurred while BIST was in-progress or while DIG write request was in progress.            
              |                  | 1  -  CPU read/write request did occur at the same time as a DIG write request occurred, or while BIST was in progress.           
              |                  | This is a sticky bit. Write with a logic 1 to clear.                                                                              
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           03 | BIST_COLLISION   | 0 -  No DDR4 BIST collision with CPU read/write request access or DIG write access has occurred.                                  
              |                  | 1  -  CPU read/write request access or DIG write request did occur while BIST was in progress.                                    
              |                  | This is a sticky bit. Write with a logic 1 to clear.                                                                              
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           02 | DDR4_RST_WE      |                                                                                                                                   
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           01 | DDR4_RST         | Reset for the DDR4 memory subsystem. This includes the DDR4 memory, memory controller, arbiter, and CPU read/write request logic. 
              |                  | 0  -  DDR4 memory subsystem reset deasserted.                                                                                     
              |                  | 1  -  DDR4 memory subsystem reset asserted.                                                                                       
              |                  | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                              
        ------+------------------+-----------------------------------------------------------------------------------------------------------------------------------
           00 | DDR4_INIT_DONE   | DDR4 memory controller initialization status.                                                                                     
              |                  | 0  -  Capture DDR4 controller not initialized.                                                                                    
              |                  | 1  -  Capture DDR4 controller initialized                                                                                         
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_NUM_AVG_ACT']='''

    0x0298:    DIG_NUM_AVG_ACT - Actual number of UTP captures since last ARM


        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
        31:00 | VAL   | Actual number of UTP captures since the last time the capture engine was armed.               
              |       | VAL is cleared to 0 when the SAIL_CONTROL register CAPTURE_ARM bit is written with a logic 1. 
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_NUM_AVG_REQ']='''

    0x0294:    DIG_NUM_AVG_REQ - Requested number of UTP cycles to capture


        ------+--------+-------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------------------
           16 | VAL_WE |                                                                                                             
        ------+--------+-------------------------------------------------------------------------------------------------------------
        15:00 | VAL    | Requested number of UTP cycles to capture when UTP averaging is enabled.                                    
              |        | If VAL is 0 and UTP averaging is enabled, any capture will complete with no sample data captured to memory. 
              |        | Note that each successive cycle is stored at the next module-16 address in capture memory.                  
        ------+--------+------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_NUM_LOOPS_ACT']='''

    0x02A0:    DIG_NUM_LOOPS_ACT - Actual number of Loops completed since last ARM


        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                 
        ------+-------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Actual number of capture loops (see register DIG_NUM_LOOPS_REQ) performed since the last time the capture engine was armed.                                                                                                 
              |       | VAL is cleared to 0 when the SAIL_CONTROL register CAPTURE_ARM bit transitions form a logic 0 to a logic 1, or when the backplane ARM trigger causes the capture engine to transition from the IDLE state to the ARM state. 
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_NUM_LOOPS_REQ']='''

    0x029C:    DIG_NUM_LOOPS_REQ - Requested number of capture loops


        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                           
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | VAL_WE |                                                                                                                                                                                       
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | VAL    | Requested number of UTP or non-UTP captures to perform. Each successive capture is stored at the next modulo-16 address in capture memory.  For example, if UTP averaging is enabled: 
              |        | Software performs ARM of capture engine                                                                                                                                               
              |        | for ii in 0 to DIG_NUM_LOOPS_REQ:                                                                                                                                                     
              |        | issue start trigger                                                                                                                                                                   
              |        | for jj in 0 to DIG_NUM_AVG_REQ:                                                                                                                                                       
              |        | Perform capture of DIG_CAPTURE_SZ samples                                                                                                                                             
              |        | endfor                                                                                                                                                                                
              |        | endfor                                                                                                                                                                                
              |        | Automatic DISARM capture engine                                                                                                                                                       
              |        | If VAL is 0, any capture will complete with no samples captured to memory.                                                                                                            
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PRBS23_CSR']='''

    0x0250:    DIG_PRBS23_CSR - JESD link PRBS test checker control and status

        JESD link 23-bit PRBS sequence checker control and status register.
        IMPORTANT NOTE: THE PRBS23 CHECKER WILL ONLY FUNCTION PROPERLY FOR FULL RATE ADC OPERATION, MEANING THAT THE CONVERTER RATE IS BETWEEN 1.9GSPS AND 2.5GSPS AND NO ADC DECIMATION OR DDCS ARE USED IN THE ADC.

        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                                                                                                                                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | MODE_WE |                                                                                                                                                                                                                                                                                                     
        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | MODE    | Sets the operating mode of the PRBS23 checker:                                                                                                                                                                                                                                                      
              |         | 0 ... One Shot mode. In this mode, writing a logic 1 to the START bit will cause the PRBS32 checker to run for the number of PRBS23 samples specified in the DIG_PRBS23_LEN register.                                                                                                               
              |         | 1 ... Continous mode. In this mode, writing a logic 1 to the start bit will cause the PRBS32 checker to run until the STOP bit is written with a logic 1.                                                                                                                                           
        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | ERR     | This bit is asserted high when an error occurs during a PRBS23 check operation. This bit is a sticky bit.  Write a logic 1 to this bit to clear it back to a logic 0.  A count of the number of PRBS23 errors since the last time this ERR bit was cleared is given in register DIG_PRBS23_ERR_CNT. 
              |         | Note that clearing the ERR bit also clears the contents of the DIG_PRBS23_ERR_CNT register.                                                                                                                                                                                                         
        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | BUSY    | PRBS23 sequence check operation is in-progress.  This bit is asserted high when a PRBS23 check sequence is initiated by writing a logic 1 to the START bit. It is deasserted low when the PRBS23 check operation is complete. This bit is mirrored in the SAIL_STATUS register as bit PRBS23_BUSY.  
        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | STOP    | A write of a logic 1 to this bit will stop the PRBS checked in both One Shot and Continuous modes.  The BUSY bit should be polled to determine when the STOP operation has taken effect.                                                                                                            
        ------+---------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | START   | Start PRBS sequence check.  A write of a logic 1 to this bit will initiate a PRBS sequence check.  The length of the PRBS23 check operation is specified in the DIG_PRBS23_LEN register.                                                                                                            
              |         | The polynomial used for the PRBS23 LFSR is:                                                                                                                                                                                                                                                         
              |         | x23+x18+1                                                                                                                                                                                                                                                                                           
        ------+---------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PRBS23_ERR_CNT']='''

    0x0258:    DIG_PRBS23_ERR_CNT - JESD link PRBS test error count

        PRBS23 checker error count register

        ------+-------+--------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                        
        ------+-------+--------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | The number of PRBS23 sequence errors detected since the last time the DIG_PRBS23_CSR register ERR bit was cleared. 
              |       | Note that clearing the DIG_PRBS23_CSR register ERR bit also clears the contents of this register to 0.             
              |       | The contents of this register will saturate when the number of errors reaches 0xffffffff.                          
        ------+-------+-------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PRBS23_LEN']='''

    0x0254:    DIG_PRBS23_LEN - JESD link PRBS test length

        Length of the next PRBS23 sequence check operation.

        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | The length of the PRBS23 sequence that will be checked the next time a PRBS23 sequence check operation is initiated using the DIG_PRBS23_CSR register START bit, when the DIG_PRBS23_CSR register MODE bit is set to One Shot. When the MODE bit is set to Continuous, the DIG_PRBS23_LEN register has no effect. 
              |       | Minimum required value is 16.                                                                                                                                                                                                                                                                                     
              |       | The value in this register can be changed while a PRBS23 sequence check operation is in-progress, however, the new value will have no effect until the current operation is complete and a new PRBS23 check operation is initiated.                                                                               
              |       | The time it takes for a PRBS23 sequence check operation to complete depends on the FPGA digitizer clock frequency, fdig:                                                                                                                                                                                          
              |       | Time to Complete = VAL/fdig                                                                                                                                                                                                                                                                                       
              |       | For example, at 200Mhz, and with VAL = 0xffffff:                                                                                                                                                                                                                                                                  
              |       | Time to Complete = 0xffffff/200MHz = 83msec                                                                                                                                                                                                                                                                       
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_DAT']='''

    0x02C4:    DIG_PWR_DAT - Power measure results hydrant

        Interface for access to power measurement results.

        ------+-------+----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                              
        ------+-------+----------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Power measurement result. This is a 96-bit word organized as three 32-bit words:                         
              |       | DIG_PWR_DAT_P.ADR = 0 ... Power measurement bits [31:0]                                                  
              |       | DIG_PWR_DAT_P.ADR = 1 ... Power measurement bits [63:32]                                                 
              |       | DIG_PWR_DAT_P.ADR = 2 ... Power measurement bits [95:64]                                                 
              |       | DIG_PWR_DAT_P.ADR = 3 ... Reserved                                                                       
              |       | VAL is the sum-of-squares of sample data over the measurement window defined in register DIG_PWR_WINDOW. 
              |       | VAL = 10(accumulated dBm/10)/4096                                                                        
              |       | Software uses VAL to calculate a dBm result that is reported to the used as:                             
              |       | dBm  = log10(4096 x VAL)/10                                                                              
        ------+-------+---------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_DAT_P']='''

    0x02C8:    DIG_PWR_DAT_P - Address pointer for DIG_PWR_DAT

        Address pointer for the DIG_PWR_DAT hydrant.

        ------+-------+--------------------------------------------------------------------------------
          Bit | Name  | Description                                                                    
        ------+-------+--------------------------------------------------------------------------------
        01:00 | ADR   | Address pointer for the DIG_PWR_DAT hydrant. Auto-incrementing. Wraps after 3. 
        ------+-------+-------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_HOLDOFF']='''

    0x02BC:    DIG_PWR_HOLDOFF - Hold-off after capture start for power measure


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | When a capture starts, this is the number of samples (post-decimation; VAL must be modulo-2 for real-only data and modulo-1 for complex data) that will be captured before a power measurement begins. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_TRG_CTL']='''

    0x02CC:    DIG_PWR_TRG_CTL - Power envelope trigger control

        Power envelope trigger control register.

        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                                          
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        29:28 | PWR_TRG_STATE   | Reports the state of the power start trigger state machine.                                                                                                                                                                          
              |                 | 0 ... IDLE                                                                                                                                                                                                                           
              |                 | 1 ... ARM                                                                                                                                                                                                                            
              |                 | 2 ... TRIGGER                                                                                                                                                                                                                        
              |                 | 3 ... Reserved                                                                                                                                                                                                                       
              |                 | IMPORTANT NOTE: THIS FIELD IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                                               
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           27 | RISE_OR_FALL_WE |                                                                                                                                                                                                                                      
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           26 | RISE_OR_FALL    | If RISE_OR_FALL is RISE then WINDOW1 will detect when the average power is below the value in register DIG_PWR_TRG_LVL1 and WINDOW2 will detect when the accumulated power (divided by 4096) is above the value in DIG_PWR_TRG_LVL2. 
              |                 | If RISE_OR_FALL is FALL, then WINDOW1 will detect when the average power is above the value in register DIG_PWR_TRG_LVL1 and WINDOW2 will detect when the accuulated power (divided by 4096) is below the value in DIG_PWR_TRG_LVL2. 
              |                 | RISE_OR_FALL = 0 corresponds to FALL                                                                                                                                                                                                 
              |                 | RISE_OR_FALL = 1 corresponds to RISE                                                                                                                                                                                                 
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           25 | WINDOW2_WE      |                                                                                                                                                                                                                                      
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        24:13 | WINDOW2         | This is the width of the second moving window to detect when the accumulated power (divided by 4096) is above or below (depending on bit RISE_OR_FALL) the value in register DIG_PWR_TRG_LVL2. WINDOW2 is in units of samples.       
              |                 | A value of 0 means 4096 samples.                                                                                                                                                                                                     
              |                 | WINDOW2 must be a modulo-8 value.                                                                                                                                                                                                    
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | WINDOW1_WE      |                                                                                                                                                                                                                                      
        ------+-----------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:00 | WINDOW1         | This is the width of the first moving window to detect when the accumulated power (divided by 4096) is above or below (depending on bit RISE_OR_FALL) the value in register DIG_PWR_TRG_LVL1. WINDOW1 is in units of samples.        
              |                 | A value of 0 means 4096 samples.                                                                                                                                                                                                     
              |                 | WINDOW1 must be a modulo-8 value.                                                                                                                                                                                                    
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_TRG_LVL1']='''

    0x02D0:    DIG_PWR_TRG_LVL1 - Power envelope threshold level 1


        ------+-------+------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                      
        ------+-------+------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Threshold value for the power envelope trigger first moving window (see register DIG_PWR_TRG_CTL field WINDOW1). 
              |       | The content of this register is derived from the dBm accumulated power specification provided by the user.       
              |       | VAL = 10(accumulated dBm/10)/4096                                                                                
              |       | VAL is the target accumulated power value for WINDOW1 divided by 4096.                                           
        ------+-------+------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_TRG_LVL2']='''

    0x02D4:    DIG_PWR_TRG_LVL2 - Power envelope threshold level 2


        ------+-------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                       
        ------+-------+-------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Threshold value for the power envelope trigger second moving window (see register DIG_PWR_TRG_CTL field WINDOW2). 
              |       | The content of this register is derived from the dBm accumulated power specification provided by the user.        
              |       | VAL = 10(accumulated dBm/10)/4096                                                                                 
              |       | VAL is the target accumulated power value for WINDOW2 divided by 4096.                                            
        ------+-------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_PWR_WINDOW']='''

    0x02C0:    DIG_PWR_WINDOW - Number of samples to accumulate in power measure


        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | This is the number of samples that are used in a power measurement while a capture is in progress.  When the capture starts, the number of samples specified in the DIG_PWR_HOLDOFF register must be captured before the power measurement begins. 
              |       | VAL must be a modulo-2 value for real-only data and modulo-1 for complex data.                                                                                                                                                                     
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_REORDER_DAT']='''

    0x0278:    DIG_REORDER_DAT - JESD core output sample reordering data table

        Interface for programming the crossbar switches, sample-store enable word, and time-multiplex enable bit used to re-organize JESD core sample ordering.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        31:00 | VAL   | Crossbar switch programming data 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_REORDER_DAT_P']='''

    0x027C:    DIG_REORDER_DAT_P - Pointer for the DIG_REORDER_DAT hydrant

        Address pointer for the DIG_REORDER_DAT hydrant.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        01:00 | ADR   | Crossbar switch programming address. 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_SPI_CSR']='''

    0x0234:    DIG_SPI_CSR - Dual-ADC device SPI control and status

        Configure SPI operation, selecting bit speed and port for the SPI interface to the DIG dual-ADC device.
        Changes to registers DIG_SPI_CSR or DIG_SPI_WR while a SPI operation is in progress will produce undefined results.
        The SAIL_STATUS register DIG_SPI_BUSY bit should be polled to determine when a SPI operation is complete.

        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                       
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           31 | BUSY       | Controller is busy or the DIG_SPI_WR FIFO is not empty.                                                                                           
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
        26:24 | SM         | Current state of SPI State Machine                                                                                                                
              |            | 000: Idle state                                                                                                                                   
              |            | Non-Zero: Not Idle State                                                                                                                          
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
        23:22 | RD_PTR     | Current state of SPI read pointer                                                                                                                 
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           17 | RD_ERR     | A SPI RD register write occurred while the SM was busy. Write a one to clear                                                                      
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           16 | WR_ERR     | A CSR write occurred while the SM was busy. Write a one to clear                                                                                  
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           15 | SFL_WE     | WE [14]                                                                                                                                           
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           14 | SFL        | Serial flash load select. Used on CPIs only, unused here                                                                                          
              |            | NOT FOR SOFTWARE USE                                                                                                                              
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           11 | MODE_WE    | WE [10:9]                                                                                                                                         
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
        10:09 | MODE       | CPOL, CPHA                                                                                                                                        
              |            | 00 = Mode 0                                                                                                                                       
              |            | 01 = Mode 1 (Same as Mode 3 with inverted clock)                                                                                                  
              |            | 10 = Mode 2 (Same as Mode 0 with inverted clock)                                                                                                  
              |            | 11 = Mode 3                                                                                                                                       
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           08 | GLBL_WE    | WE [7]                                                                                                                                            
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           07 | GLBL_OE    | Global tri-state of SPI bus (weak pull-up)                                                                                                        
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           06 | PORT_WE    |                                                                                                                                                   
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
        05:04 | PORT       | Select SPI port for operation.                                                                                                                    
              |            | 0 = No port selected                                                                                                                              
              |            | 1 = Dual ADC Device SPI Port                                                                                                                      
              |            | 2, 3 = Reserved.                                                                                                                                  
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           03 | HALF_SPEED | Cuts the speed specified in the SPEED field in half.  The SPEED_WE bit is the write enable for the HALF_SPEED bit in addition to the SPEED field. 
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
           02 | SPEED_WE   | WE [3,1:0]                                                                                                                                        
        ------+------------+---------------------------------------------------------------------------------------------------------------------------------------------------
        01:00 | SPEED      | 0 = 3.1250 MHz operation (module clock speed / 32)                                                                                                
              |            | 1 = 6.2500 MHz operation (module clock speed / 16)                                                                                                
              |            | 2 = 12.5000 MHz operation (module clock speed / 8)                                                                                                
              |            | 3 = 25.0000 MHz operation (module clock speed / 4)                                                                                                
        ------+------------+--------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_SPI_RD']='''

    0x023C:    DIG_SPI_RD - Dual-ADC device SPI read

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.

        ------+-------+------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                      
        ------+-------+------------------------------------------------------------------------------------------------------------------
        31:00 | DAT   | Data shifted in from SPI_WR command.  Data shifts in the LSB of the current byte pointed to by the read pointer. 
        ------+-------+------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_SPI_RD_DMA']='''

    0x0240:    DIG_SPI_RD_DMA - Dual-ADC device SPI read DMA

        Read operation is flow-controlled, performing a 32 bit shift operation on the selected SPI device.  X's are shifted out while the readbits are collected for return.

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        31:00 | DAT   | 32-bit read-back data. 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_SPI_WR']='''

    0x0238:    DIG_SPI_WR - Dual-ADC device SPI write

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
registry['help']['reg']['DIG_STATUS']='''

    0x0200:    DIG_STATUS - Status on DIG operations


        ------+-----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                                                                                                                                                                                                                                                                          
        ------+-----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:06 | MEMORY_STATE    | Current state of the mem_state state machine in capture control block. These bits are for debug only.                                                                                                                                                                                                                                                                
              |                 | 0 ... Idle                                                                                                                                                                                                                                                                                                                                                           
              |                 | 1 ... Empty                                                                                                                                                                                                                                                                                                                                                          
              |                 | 2 ... Run                                                                                                                                                                                                                                                                                                                                                            
              |                 | 3 ... Read block                                                                                                                                                                                                                                                                                                                                                     
              |                 | 4 ... Last block                                                                                                                                                                                                                                                                                                                                                     
              |                 | 5 ... Finish                                                                                                                                                                                                                                                                                                                                                         
              |                 | 6  -  7 ... Reserved for future use.                                                                                                                                                                                                                                                                                                                                 
        ------+-----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | DFA_CLK_PRESENT | Asserted high when the Data Fast Access port module is generating a clock. Deasserted low when no clock is being generated by the Data Fast Access port module.                                                                                                                                                                                                      
              |                 | DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                                                                                                                                                  
        ------+-----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:02 | CAPTURE_STATE   | Current state of the capture engine.                                                                                                                                                                                                                                                                                                                                 
              |                 | 0 ... Idle.                                                                                                                                                                                                                                                                                                                                                          
              |                 | 1 ... Armed, awaiting start trigger.                                                                                                                                                                                                                                                                                                                                 
              |                 | 2 ... Capture in progress (start trigger received while armed).                                                                                                                                                                                                                                                                                                      
              |                 | 3 ... Flushing data FIFOs to capture memory on capture complete.                                                                                                                                                                                                                                                                                                     
              |                 | 4  -  7 ... Reserved for future use.                                                                                                                                                                                                                                                                                                                                 
        ------+-----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | ADC_OVERRANGE   | Asserted high when the overrange pin from the ADC (FD_A for channel 1 and FD_B for channel 2) is asserted high during a digitizer capture operation.                                                                                                                                                                                                                 
              |                 | Once asserted, this bit will remain asserted until the ADC_OVERRANGE_CLR bit in the DIG_CONTROL register is written with a logic 1.                                                                                                                                                                                                                                  
              |                 | Note that before this bit will work software should perform the following ADC SPI register writes:                                                                                                                                                                                                                                                                   
              |                 | Address 0x40=0x0 to set pin GPIO_A0 to FD_AandGPIO_B0 to FD_B                                                                                                                                                                                                                                                                                                        
              |                 | Address 0x247=0xFE                                                                                                                                                                                                                                                                                                                                                   
              |                 | Address 0x248=0x1F                                                                                                                                                                                                                                                                                                                                                   
              |                 | Address 0x249=0xFE                                                                                                                                                                                                                                                                                                                                                   
              |                 | Address 0x24A=0x1F                                                                                                                                                                                                                                                                                                                                                   
              |                 | Address 0x24B=0x30                                                                                                                                                                                                                                                                                                                                                   
              |                 | Address 0x24C=0x0                                                                                                                                                                                                                                                                                                                                                    
              |                 | Note that registers 0x247,0x248,0x249,0x24B, and 0x24C are local registers and should be programmed to the same values for ADC A and ADC B.                                                                                                                                                                                                                          
              |                 | The overrange detect function relates to the ADC input voltage, pre-DSP in the ADC device.                                                                                                                                                                                                                                                                           
        ------+-----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CAPTURE_BUSY    | Asserted high when a digitizer capture is initiated by the DIG_CONTROL register CAPTURE_ARM bit transitioning from a logic 0 to a logic 1. Deasserted low when the data capture is complete, the Power Meter capture is complete, and all capture data has been flushed to capture memory. This bit is mirrored in the SAIL_STATUS register as bit DIG_CAPTURE_BUSY. 
        ------+-----------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_SYNC_BUS']='''

    0x0280:    DIG_SYNC_BUS - X-Series and Diamondx trigger event control


        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                                       
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
           05 | STOP_ENABLE_WE  |                                                                                                                   
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
           04 | STOP_ENABLE     | Enable sync bus (X-Series) or segbus (Diamondx) STOP events to propagate to the digitizer capture trigger logic.  
              |                 | 0 ... Disable sync bus/segbus stop events.                                                                        
              |                 | 1 ... Enable sync bus/segbus stop events.                                                                         
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
           03 | START_ENABLE_WE |                                                                                                                   
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
           02 | START_ENABLE    | Enable sync bus (X-Series) or segbus (Diamondx) START events to propagate to the digitizer capture trigger logic. 
              |                 | 0 ... Disable sync bus/segbus start events.                                                                       
              |                 | 1 ... Enable sync bus/segbus start events.                                                                        
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
           01 | ARM_ENABLE_WE   |                                                                                                                   
        ------+-----------------+-------------------------------------------------------------------------------------------------------------------
           00 | ARM_ENABLE      | Enable sync bus (X-Series) or segbus (Diamondx) ARM events to propagate to the digitizer capture trigger logic.   
              |                 | 0 ... Disable sync bus arm events.                                                                                
              |                 | 1 ... Enable sync bus arm events.                                                                                 
        ------+-----------------+------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TEST_AUX']='''

    0x0300:    DIG_TEST_AUX - Miscellaneous test control


        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        17:14 | UTP_FIRST_SAMP2     | UTP-sync start trigger first sample index for the second start trigger after a cross-segment UTP sync operation.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:10 | UTP_FIRST_SAMP1     | UTP-sync start trigger first sample index for the first start trigger after a cross-segment UTP sync operation.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | BLOCK2_BYPASS_WE    |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | BLOCK2_BYPASS       | When this bit is a logic 1, the block 2 decimation FIR filter chain is bypassed when the DIG_DSP register FPGA_DECIM field is non-zero. This allows data from the Sample Reorder block to feed directly into the Capture Engine when the Block 2 Decimation chain is configured to process Sample Reorder block data.                                                                                                                                                                                                                                                                                                                     
              |                     | Note that this bit does not affect data input to the Power Calculation block which will come from the appropriate tap in the Block 2 FIR filter chain based on the DIG_DSP register FPGA_DECIM field.                                                                                                                                                                                                                                                                                                                                                                                                                                     
              |                     | FIRMWARE DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | TEST_DDS_MODE_WE    |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | TEST_DDS_MODE       | Controls whether the test DDS generator (see register DIG_TEST_DDS_CTL) generates one sample every clock cycle or one sample every other clock cycle.  This supports both FPGA sample data formats for ADC decimations of 16. For converter rates at or below 2.5GSPS and ADC decimation of 16, the sample data format in the FPGA is 1 sample every other JESD clock cycle. Above 2.5GSPS and ADC decimation of 16, the format is one sample every JESD clock cycle.                                                                                                                                                                     
              |                     | 0 ... 1 sample every JESD clock cycle.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    
              |                     | 1 ... 1 sample every other JESD clock cycle.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | PWR_MEASURE_TEST_WE |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | PWR_MEASURE_TEST    | This bit is included to support test of the power measure and power envelope trigger engines.  For it to have an effect, the Pattern Generator must be enabled using the DIG_CONTROL register PATGEN_EN bit.  PWR_MEASURE_TEST affects two things.                                                                                                                                                                                                                                                                                                                                                                                        
              |                     | The first thing it affects is the data input to the power measure and power envelope trigger modules.  When PWR_MEASURE_TEST is a logic 1, the sample data used for the Power Measurement and Power Envelope Trigger engines comes directly from the Pattern Generator module (assuming PATGEN_EN is a logic 1), bypassing all datapath logic in between.  This provides a means of testing the power features with data formatted to emulate the output of Block 2 and dedicated power decimation FIR filters without actually driving sample data through those filters.                                                                
              |                     | The second thing it affects is the behavior of the "sample valid" output from the PATGEN module.  When PWR_MEASURE_TEST is a logic 1, The "sample valid" output from the PATGEN module is asserted every time the Pattern Generator memory address is incremented. For example, if the Pattern Generator rate is set to 512, then "sample valid" will increment for one JESD clock cycle every 512 JESD clocks, synchronous with the pattern memory address increment event.  This provides a means for the Pattern Generator to emulate the data format at the output of each of the Block 2 and dedicated power decimation FIR filters. 
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | PATGEN_RATE_EXT_WE  |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        02:00 | PATGEN_RATE_EXT     | This field augments the Pattern Generator rate control field, PATGEN_RATE, in register DIG_CONTROL. It provides additional rate control for increments of the Pattern Generator memory lookup address in units of JESD clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                      
              |                     | 0 ... use the DIG_CONTROL register PATGEN_RATE setting.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |                     | 1 ... Address Generator increments by 1 every 2 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                     | 2 ... Address Generator increments by 1 every 4 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                     | 3 ... Address Generator increments by 1 every 8 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
              |                     | 4 ... Address Generator increments by 1 every 16 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
              |                     | 5 ... Address Generator increments by 1 every 256 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
              |                     | 6 ... Address Generator increments by 1 every 512 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
              |                     | 7 ... Address Generator increments by 1 every 1024 clock cycles.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TEST_DDS_CTL']='''

    0x02FC:    DIG_TEST_DDS_CTL - Test DDS Sine Wave generator control


        ------+--------------+------------------------------------------------------------------------
          Bit | Name         | Description                                                            
        ------+--------------+------------------------------------------------------------------------
           30 | PHASE_INC_WE |                                                                        
        ------+--------------+------------------------------------------------------------------------
        29:00 | PHASE_INC    | The phase increment value for the Test DDS Sine Wave Generator.        
              |              | Note that output frequency is given as Fs = (PHASE_INC/(2^30)) x Fjesd 
        ------+--------------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_TEST_RAMP_GEN']='''

    0x02B8:    DIG_TEST_RAMP_GEN - Test ramp sample data generator


        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                                                                            
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SAMPLES_PER_CLK_WE |                                                                                                                                                                        
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:05 | SAMPLES_PER_CLK    | Number of successive ramp samples each period of the datapath clock.  When using the ramp generator a value of 0 and values greater than 8 are illegal for this field. 
              |                    | IMPORTANT NOTE: THIS FIELD IS NOT USED. THE RAMP GENERATOR OUTPUT IS FIXED AT 8 SAMPLES PER CLOCK PER CHANNEL.                                                         
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | INCREMENT_WE       |                                                                                                                                                                        
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        03:00 | INCREMENT          | Increment value for successive samples of the test ramp.                                                                                                               
              |                    | This is an unsigned, positive value in the range 0 (flatline) to 15 (fastest ramp).                                                                                    
        ------+--------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_CPU_CNT']='''

    0x02A8:    DIG_TRG_CPU_CNT - Number of CPU start triggers since last ARM


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                          
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Number of CPU start trigger events performed since the last time the capture engine was armed.                                                                                       
              |       | VAL is cleared to 0 when the SAIL_CONTROL register CAPTURE_ARM bit transitions from a logic 0 to a logic 1, or when the associated capture engine is armed by a backplane ARM event. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_LOG_CNT']='''

    0x02AC:    DIG_TRG_LOG_CNT - Number of trigger log entries


        ------+-------+--------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                  
        ------+-------+--------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Number of trigger events recorded to the Trigger Event Log since the last time the capture engine was armed. 
              |       | VAL is cleared to 0 when the SAIL_CONTROL register TRG_LOG_RST bit is written with a logic 1.                
        ------+-------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_LOG_DAT']='''

    0x02B0:    DIG_TRG_LOG_DAT - Trigger Event Log data hydrant

        Interface for access Trigger Event Log data.

        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                                
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Trigger Event Log data.                                                                                                                                                                                                                                                                                                    
              |       | Even addresses ... 32-bit timestamp from free-running counter in the DSP clock domain.                                                                                                                                                                                                                                     
              |       | Odd address ... 22-bit trigger event flag field.                                                                                                                                                                                                                                                                           
              |       | IMPORTANT NOTE: THE TRIGGER DATA LOG DOES NOT RECORD INFORMATION SPECIFYING WHAT THE ADC CONVERT CLOCK AND FPGA JESD CLOCK DIVIDE RATION IS.  THEREFORE, TRANSLATION OF THE TIMESTAMP TO A REAL TIME VALUE CAN ONLY BE RELIABLY DONE IF THE LOG IS USED WITH A SINGLE CONVERTER SETTING AND SINGLE ADC DECIMATION SETTING. 
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_LOG_DAT_P']='''

    0x02B4:    DIG_TRG_LOG_DAT_P - Address pointer for DIG_TRG_LOG_DAT

        Address pointer for the DIG_TRG_LOG_DAT hydrant.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        10:00 | ADR   | Address pointer for the DIG_TRG_LOG_DAT_P. 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_NEG_DEL']='''

    0x0288:    DIG_TRG_NEG_DEL - User-specified negative trigger delay


        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                        
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | VAL_WE |                                                                                                                                                                                    
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:00 | VAL    | Negative delay applied to the start trigger and, if enabled, the arm trigger (0 to 4095). This allows a capture to include up to 10usec of sample data prior to the start trigger. 
              |        | VAL is specified in terms of Sailboat JESD clock cycles (a JESD clock period is DIV/Fadc where Fadc is the converter clock and DIV is given in Table 4).                           
        ------+--------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_POS_DEL']='''

    0x0284:    DIG_TRG_POS_DEL - User-specified capture start trigger positive delay


        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                                                                                            
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           22 | VAL_WE |                                                                                                                                                                                                                                                                                                        
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        21:00 | VAL    | Delay the start trigger and, if enabled, the arm trigger for the capture engine by this number of FPGA JESD clock cycles (a JESD clock period is DIV/Fadc where Fadc is the converter clock and DIV is given in Table 4) (between 0 and 4,194,303). This allows a positive trigger delay up to 10msec. 
        ------+--------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_PWR_CNT']='''

    0x02D8:    DIG_TRG_PWR_CNT - Number of power envelope triggers since last ARM


        ------+-------+-----------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                               
        ------+-------+-----------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Number of power envelope start trigger events performed since the last time the capture engine was armed. 
        ------+-------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TRG_SYNC_CNT']='''

    0x02A4:    DIG_TRG_SYNC_CNT - Number of backplane start triggers since last ARM


        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                          
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Number of backplane start trigger events performed since the last time the capture engine was armed.                                                                                 
              |       | VAL is cleared to 0 when the SAIL_CONTROL register CAPTURE_ARM bit transitions from a logic 0 to a logic 1, or when the associated capture engine is armed by a backplane ARM event. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TUNE_H']='''

    0x030C:    DIG_TUNE_H - Most significant 16-bits of DDC phase increment

        See description for register DIG_TUNE_L.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        15:00 | DATH  | Upper 16-bits of 48-bit definition in DIG_TUNE_L 
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_TUNE_L']='''

    0x0308:    DIG_TUNE_L - Least significant 32-bits of DDC phase increment

        This is the tuning word for the FPGA-based DDC's DDS. Calculation of the tuning word for DIG_TUNE_L and DIG_TUNE_H registers is different depending on whether the DDC is to be used as part of a Swept-S process or not, as described in Section 4.12.6  -  DDC Tuning Word Calculation.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | DATL  | Lower 32-bits of the 48-bit DDC Tuning word to be used on the Sine/Cosine Generator.  A write to this register will pulse a reset to this CH DDC. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_CSR']='''

    0x02DC:    DIG_UTP_CSR - UTP average read-back control register


        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                                                                                                                                                                                                                                                                                                                                              
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | UTP_READ_WHILE_IDLE | Asserted high if a register read operation is performed using the DIG_UTP_DATA hydrant while the UTP read-back averaging engine is idle; i.e., while the UTP_READ_BUSY bit is a logic 0. Deasserted low otherwise.                                                                                                                                                                                                                       
              |                     | If the DIG_UTP_DATA hydrant is read while the UTP read-back engine is IDLE, this bit is set and the read operation returns a value of 0.                                                                                                                                                                                                                                                                                                 
              |                     | This is a sticky bit. Write this bit with a logic 1 to clear it to 0.                                                                                                                                                                                                                                                                                                                                                                    
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | UTP_READ_RDY        | Asserted high when a UTP read-back operation has been started by writing a logic 1 to the UTP_READ_START bit and the read-back pipeline is initialized with UTP-averaged data. Deasserted low when there is no UTP-averaged data available for read-back. Note that during a UTP read-back operation this bit will periodically deassert if the CPU read-back rate is greater than the rate at which UTP-averaged data can be generated. 
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | UTP_READ_BUSY       | Asserted high when a UTP-averging read-back operation is initiated by writing the DIG_UTP_CSR register UTP_READ_START bit with a logic 1. Deasserted low when the UTP-averaging process is complete and the UTP-averaging engine has returned to the IDLE state.                                                                                                                                                                         
              |                     | This bit is mirrored in the SAIL_STATUS register as the UTP_READ_BUSY bit.                                                                                                                                                                                                                                                                                                                                                               
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | UTP_READ_STOP       | A write of a logic 1 to this bit while a UTP-averaging read-back operation is in progress (i.e., while the DIG_UTP_CSR register UTP_READ_BUSY bit is a logic 1) will stop the read-back operation as soon as possible. When this is done, the DIG_UTP_CSR register UTP_READ_BUSY bit should be polled to determine when the UTP-averaging engine has stopped and returned to the IDLE state.                                             
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | UTP_READ_START      | A write of a logic 1 to this bit while the DIG_STATUS register UTP_READ_BUSY bit is a logic 0 will initiate a UTP-averaging read-back operation. When this happens, the DIG_UTP_CSR register UTP_READ_BUSY bit will be assereted high.                                                                                                                                                                                                   
              |                     | Any write to the UTP_READ_START operation while a UTP-averaging read-back operation is in progress (i.e., while the DIG_UTP_CSR register UTP_READ_BUSY bit is a logic 1) will be ignored.                                                                                                                                                                                                                                                
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | UTP_READ_PORT_WE    |                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | UTP_READ_PORT       | Specifies whether to use the Data Fast Access port (PCIe gen 3 link) or Segbus port (register DIG_UTP_DATA) for UTP average data read-back by the CPU.                                                                                                                                                                                                                                                                                   
              |                     | 0 ... Data Fast Access port.                                                                                                                                                                                                                                                                                                                                                                                                             
              |                     | 1 ... Segbus port.                                                                                                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | UTP_READ_CH_WE      |                                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | UTP_READ_CH         | Specifies the Channel to use in the next UTP-average read-back operation.                                                                                                                                                                                                                                                                                                                                                                
              |                     | 0 ... Channel 1                                                                                                                                                                                                                                                                                                                                                                                                                          
              |                     | 1 ... Channel 2                                                                                                                                                                                                                                                                                                                                                                                                                          
        ------+---------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_DATA']='''

    0x02E4:    DIG_UTP_DATA - UTP average data hydrant

        This is the hydrant for access to the Segbus port on the UTP-averaging read-back engine. There is no address pointer associated with this hydrant. When a UTP-averaging operation is initiated, each read of this hydrant will return a consecutive 32-bit real-only sample or complex sample real or imaginary component.

        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        31:00 | VAL   | 32-bit real-only sample or complex sample real or imaginary component. 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_DBG']='''

    0x02E8:    DIG_UTP_DBG - UTP average read-back debug register

        First debug register for the UTP average read-back engine. Additional debug status is provided in register DIG_UTP_DBG2.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE

        ------+------------------+----------------------------------------------------------
          Bit | Name             | Description                                              
        ------+------------------+----------------------------------------------------------
        30:28 | RDREQ_STATE      | 0  -  IDLE                                               
              |                  | 1  -  STRT                                               
              |                  | 2  -  UTP                                                
              |                  | 3  -  WTPP                                               
              |                  | 4  -  NXTUTP                                             
              |                  | 5  -  STOP                                               
              |                  | 6 - NXTLOOP                                              
        ------+------------------+----------------------------------------------------------
        26:24 | PPWR_STATE       | 0  -  IDLE                                               
              |                  | 1  -  WT_RDRET                                           
              |                  | 2  -  ACCUM                                              
              |                  | 3  -  WTBUF                                              
              |                  | 4  -  NEXTLOOP                                           
              |                  | 5  -  CLEANUP                                            
              |                  | 6  -  WT_ACC                                             
        ------+------------------+----------------------------------------------------------
        22:20 | PPRD_STATE       | 0  -  IDLE                                               
              |                  | 1  -  BUF_WT                                             
              |                  | 2  -  READ                                               
              |                  | 3  -  FPMULT                                             
              |                  | 4  -  SWEEP                                              
              |                  | 5  -  STOP                                               
        ------+------------------+----------------------------------------------------------
           19 | SEGWR_FIFO_OVF   | Segment bus FIFO overflow flag.  This is a sticky bit.   
        ------+------------------+----------------------------------------------------------
           18 | SEGWR_FIFO_UNF   | Segment bus FIFO underflow flag.  This is a sticky bit.  
        ------+------------------+----------------------------------------------------------
           17 | SEGWR_FIFO_FULL  | Segment bus FIFO full flag.                              
        ------+------------------+----------------------------------------------------------
           16 | SEGWR_FIFO_EMP   | Segment bus FIFO empty flag.                             
        ------+------------------+----------------------------------------------------------
           15 | PPWR_FIFO_1_OVF  | Ping-pong FIFO 1 overflow flag.  This is a sticky bit.   
        ------+------------------+----------------------------------------------------------
           14 | PPWR_FIFO_1_UNF  | Ping-pong FIFO 1 underflow flag.  This is a sticky bit.  
        ------+------------------+----------------------------------------------------------
           13 | PPWR_FIFO_1_FULL | Ping-pong FIFO 1 full flag.                              
        ------+------------------+----------------------------------------------------------
           12 | PPWR_FIFO_1_EMP  | Ping-pong FIFO 1 empty flag.                             
        ------+------------------+----------------------------------------------------------
           11 | PPWR_FIFO_2_OVF  | Ping-pong FIFO 2 overflow flag.  This is a sticky bit.   
        ------+------------------+----------------------------------------------------------
           10 | PPWR_FIFO_2_UNF  | Ping-pong FIFO 2 underflow flag.  This is a sticky bit.  
        ------+------------------+----------------------------------------------------------
           09 | PPWR_FIFO_2_FULL | Ping-pong FIFO 2 full flag.                              
        ------+------------------+----------------------------------------------------------
           08 | PPWR_FIFO_2_EMP  | Ping-pong FIFO 2 empty flag.                             
        ------+------------------+----------------------------------------------------------
           07 | RDRET_FIFO_OVF   | Read-return FIFO overflow flag.  This is a sticky bit.   
        ------+------------------+----------------------------------------------------------
           06 | RDRET_FIFO_UNF   | Read-return FIFO underflow flag.  This is a sticky bit.  
        ------+------------------+----------------------------------------------------------
           05 | RDRET_FIFO_FULL  | Read-return FIFO full flag.                              
        ------+------------------+----------------------------------------------------------
           04 | RDRET_FIFO_EMP   | Read-return FIFO empty flag.                             
        ------+------------------+----------------------------------------------------------
           03 | RDREQ_FIFO_OVF   | Read-request FIFO overflow flag.  This is a sticky bit.  
        ------+------------------+----------------------------------------------------------
           02 | RDREQ_FIFO_UNF   | Read-request FIFO underflow flag.  This is a sticky bit. 
        ------+------------------+----------------------------------------------------------
           01 | RDREQ_FIFO_FULL  | Read-request FIFO full flag.                             
        ------+------------------+----------------------------------------------------------
           00 | RDREQ_FIFO_EMP   | Read-request FIFO empty flag.                            
        ------+------------------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_DBG2']='''

    0x02F8:    DIG_UTP_DBG2 - Second UTP average read-back debug register

        Second Debug register for the UTP average read-back engine.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE

        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                 | Description                                                                                                                                                                                                                                         
        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:07 | CAP_START_SAMP_CH3_4 | Sample index for the start-of-capture sample in a multi-UTP capture.  This is the index of the first sample in the first clock cycle of the capture that corresponds to the first sample stored in capture memory for the first captured UTP cycle. 
        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        06:04 | CAP_START_SAMP_CH1_2 | Sample index for the start-of-capture sample in a multi-UTP capture.  This is the index of the first sample in the first clock cycle of the capture that corresponds to the first sample stored in capture memory for the first captured UTP cycle. 
        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DFA_FIFO_OVF         | Data Fast Access port FIFO overflow flag.  This is a sticky bit.                                                                                                                                                                                    
        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DFA_FIFO_UNF         | Data Fast Access port FIFO underflow flag.  This is a sticky bit.                                                                                                                                                                                   
        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | DFA_FIFO_FULL        | Data Fast Access port FIFO full flag.                                                                                                                                                                                                               
        ------+----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DFA_FIFO_EMP         | Data Fast Access port FIFO empty flag.                                                                                                                                                                                                              
        ------+----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_MULT_FAC0']='''

    0x02EC:    DIG_UTP_MULT_FAC0 - Bits 31:0 of UTP-averaged sample multiply factor


        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Bits 31:0 of the UTP-averaged sample multiplication factor. The multiplication factor is the ADC sample voltage LSB divided by the number of UTPs specified in the DIG_NUM_AVG_REQ register. 
              |       | This factor is applied to each UTP-averaged sample as it is read back from the UTP Averaging Engine using the DIG_UTP_DATA hydrant or data fast access interface.                            
              |       | IMPORTANT NOTE: The factor must be a positive value less than 1. Firmware does not check that these constraints are applied to the value written to the register.                            
              |       | This register contains bits 31:0 of the 53-bit floating point significand.                                                                                                                   
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_MULT_FAC1']='''

    0x02F0:    DIG_UTP_MULT_FAC1 - Bits 63:32 of UTP-averaged sample multiply factor


        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | Bits 63:0 of the UTP-averaged sample multiplication factor. The multiplication factor is the ADC sample voltage LSB divided by the number of UTPs specified in the DIG_NUM_AVG_REQ register. 
              |       | This factor is applied to each UTP-averaged sample as it is read back from the UTP Averaging Engine using the DIG_UTP_DATA hydrant or data fast access interface.                            
              |       | IMPORTANT NOTE: The factor must be a positive value less than 1. Firmware does not check that these constraints are applied to the value written to the register                             
              |       | This registers bits map to the floating point value as follows:                                                                                                                              
              |       | Bit 31 ... sign bit (must be 0)                                                                                                                                                              
              |       | Bit 30:20 ... 11-bit exponent                                                                                                                                                                
              |       | Bits 19:0 ... bits 51:32 of the 53-bit significand (bit 52, the 53rd bit, is hidden and assumed to be a 1)                                                                                   
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_PERIOD']='''

    0x0290:    DIG_UTP_PERIOD - UTP cycle period


        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                                                             
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | UTP cycle period in terms of the number of Sailboat JESD clock cycles. If UTP averging is enabled, valid values for VAL are between 1 and 2G  -  1).                                                                                                                                                                                                    
              |       | This register, although still present, has no effect from FS v0.107 forward as a result of introducing support for modulo-2 (real-only) and modulo-1 (complex) samples sizes in capture, UTP averaging, and power measure operations. From FS v0.107 forward, the UTP period is specified in terms of the number of samples in register DIG_CAPTURE_SZ. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_RDREQ_CNT']='''

    0x02F4:    DIG_UTP_RDREQ_CNT - Count of the number of DDR read requests issued


        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                      
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        31:00 | VAL   | A count of the number of DDR SODIMM read requests made by the UTP readback averaging engine since the last time the UTP readback averaging engine was started using the DIG_UTP_CSR register UTP_READ_START bit. 
              |       | Note that each DDR read request reads 512 bits of data (32 real-only sample or 16 complex samples) from the DDR memory.                                                                                          
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_SAMPLES']='''

    0x0310:    DIG_UTP_SAMPLES - Number of UTP-averaged samples to read back

        This register is used to specify the number of samples to read back during a UTP averaging read back operation. The number of samples does not need to correspond to the size of the captured UTPs as specified in register DIG_CAPTURE_SZ and may span multiple capture loops.

        ------+-------+-------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                           
        ------+-------+-------------------------------------------------------------------------------------------------------
        31:00 | VAL   | The number of samples to read back. VAL must be a mod-2 for real-only data or mod-1 for complex data. 
        ------+-------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_UTP_START_ADR']='''

    0x02E0:    DIG_UTP_START_ADR - Start address for a UTP-average read-back operation


        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                                                     
        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           30 | VAL_WE |                                                                                                                                                                                                                                                                 
        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        29:00 | VAL    | Start address in DIG capture memory for the next UTP-average read-back operation. This is the start address of the first UTP.                                                                                                                                   
              |        | Note that VAL is the same format as the address specified for data capture in register DIG_CAPTURE_ADR and points to a 32-bit compressed data value (a pair of consecutive real-only samples, or the real and imaginary components of a single complex sample). 
              |        | VAL must be a mod-32 value.                                                                                                                                                                                                                                     
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIG_XSEG_CTL']='''

    0x0304:    DIG_XSEG_CTL - Cross segment synchronization control


        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                                                                                                                                                                                                                                                                                               
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           18 | DDC_EN_WE           |                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           17 | DDC_EN              | Enables cross-segment reset for the per-Channel DDCs at the input to the Block 2 decimation FIR filter chain. When this bit is set to a logic 1 a cross-segment UTP synchronization event as a result of writing this register's UTP_SYNC bit will also reset and synchronize the DDCs across Channels and across segments.                                               
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | SYSREF_RST_EN_WE    |                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | SYSREF_RST_EN       | When set to a logic 1, enables reset of the event log timestamp counter and the test ramp generator counter on the rising edge of the SYSREF input to the Sailboat FPGA.                                                                                                                                                                                                  
              |                     | DEBUG ONLY  -  NOT FOR SOFTWARE USE                                                                                                                                                                                                                                                                                                                                       
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | SL2SL_1_VAL         | Reports the logic level on the l18_sl2sl_trgin pin.                                                                                                                                                                                                                                                                                                                       
              |                     | Control bits - 1                                                                                                                                                                                                                                                                                                                                                          
              |                     | IMPORTANT NOTE: THIS BIT IS FOR DCV AND DEBUG USE ONLY.                                                                                                                                                                                                                                                                                                                   
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | SL2SL_0_VAL         | Reports the logic level on the l18_sl2sl_trgin pin.                                                                                                                                                                                                                                                                                                                       
              |                     | Control bits - 0                                                                                                                                                                                                                                                                                                                                                          
              |                     | IMPORTANT NOTE: THIS BIT IS FOR DCV AND DEBUG USE ONLY.                                                                                                                                                                                                                                                                                                                   
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | SL2SL_1_DRV_WE      |                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        11:10 | SL2SL_1_DRV         | Selects between UTP sync drive or force 0 or force 1 drive for the l18_sl2sl_trgout pin.                                                                                                                                                                                                                                                                                  
              |                     | Control bits - 1                                                                                                                                                                                                                                                                                                                                                          
              |                     | 0 ... Normal operation; l18_sl2sl_trgout[1] is driven by the UTP counter synchronization engine.                                                                                                                                                                                                                                                                          
              |                     | 1 ... Fixed logic 0 drive.                                                                                                                                                                                                                                                                                                                                                
              |                     | 2 ... Fixed logic 1 drive.                                                                                                                                                                                                                                                                                                                                                
              |                     | 3 ... reserved.                                                                                                                                                                                                                                                                                                                                                           
              |                     | IMPORTANT NOTE: THIS FIELD IS FOR DCV AND DEBUG USE ONLY.                                                                                                                                                                                                                                                                                                                 
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SL2SL_0_DRV_WE      |                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        08:07 | SL2SL_0_DRV         | Selects between cross-segment start trigger drive or force 0 or force 1 drive for the l18_sl2sl_trgout pin.                                                                                                                                                                                                                                                               
              |                     | Control bits - 0                                                                                                                                                                                                                                                                                                                                                          
              |                     | 0 ... Normal operation; l18_sl2sl_trgout[0] is driven by the cross-segment start trigger engine.                                                                                                                                                                                                                                                                          
              |                     | 1 ... Fixed logic 0 drive.                                                                                                                                                                                                                                                                                                                                                
              |                     | 2 ... Fixed logic 1 drive.                                                                                                                                                                                                                                                                                                                                                
              |                     | 3 ... reserved.                                                                                                                                                                                                                                                                                                                                                           
              |                     | IMPORTANT NOTE: THIS FIELD IS FOR DCV AND DEBUG USE ONLY.                                                                                                                                                                                                                                                                                                                 
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | UTP_SYNC            | A write of a logic 1 to this bit synchronizes the UTP counters and DDC DDS' across all four Channels in the instrument. Using the sync pulse generator in each Sailboat, UTP counters are reset within the duration of one JESD/DSP clock cycle across all four Channels and DDC DDS' are reset within the duration of one JESD/DSP clock cycle across all four Channels. 
              |                     | Note that the UTP counter and DDC DDS reset process may take up to 32 JESD/DSP clock cycles (270nsec) to complete. A UTP capture cannot be performed until the reset process is complete.                                                                                                                                                                                 
              |                     | In addition to synchronizing the UTP counters, this bit will also synchronously reset the Pattern Generator and Test DDS blocks.                                                                                                                                                                                                                                          
              |                     | When this bit is written with a logic 1 the SAIL_STATUS register XSEG_UTP_SYNC_BUSY bit is asserted high. When the XSEG_UTP_SYNC_BUSY bit returns low the cross-segment UTP align process is complete.                                                                                                                                                                    
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | START_MASTER_SRC_WE |                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        04:02 | START_MASTER_SRC    | If the START_MASTER bit is set to a logic 1 then this field selects the source used to generate the cross-segment start trigger synchronization signal. The source is one of the backplane, CPU, or power-envelope trigger inputs to the trigger module.                                                                                                                  
              |                     | 0 ... Channel 1 backplane start trigger                                                                                                                                                                                                                                                                                                                                   
              |                     | 1 ... Channel 1 CPU start trigger                                                                                                                                                                                                                                                                                                                                         
              |                     | 2 ... Channel 1 power envelope start trigger                                                                                                                                                                                                                                                                                                                              
              |                     | 3 ... Channel 2 backplane start trigger                                                                                                                                                                                                                                                                                                                                   
              |                     | 4 ... Channel 2 CPU start trigger                                                                                                                                                                                                                                                                                                                                         
              |                     | 5 ... Channel 2 power envelope start trigger                                                                                                                                                                                                                                                                                                                              
              |                     | 6 ... reserved                                                                                                                                                                                                                                                                                                                                                            
              |                     | 7 ... reserved                                                                                                                                                                                                                                                                                                                                                            
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | START_MASTER_WE     |                                                                                                                                                                                                                                                                                                                                                                           
        ------+---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | START_MASTER        | Designates this Sailboat FPGA as the Master for cross-segment start trigger synchronization. The Master can select the backplane, CPU, or power envelope start trigger input to the trigger control module to use as the source for cross-segment start trigger synchronization and generate the cross-segment start trigger synchronization signal.                      
              |                     | Note that only one Sailboat FPGA should be designated as the Master.                                                                                                                                                                                                                                                                                                      
              |                     | 0 ... This Sailboat FPGA is not the Master and cannot generate the cross-segment start trigger synchronization signal.                                                                                                                                                                                                                                                    
              |                     | 1 ... This Sailboat FPGA is the Master and will generate a cross-segment start trigger synchronization signal based on the trigger module input specified in the START_MASTER_SRC field.                                                                                                                                                                                  
        ------+---------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['FLASH_SPI_CSR']='''

    0x0108:    FLASH_SPI_CSR - Configuration flash SPI programming control/status

        Configuration flash memory SPI interface port.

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
        05:04 | PORT    | Select SPI port for operation.                                               
              |         | 0 = No Device selected (Puts device in Loopback mode)                        
              |         | 1 = Reserved                                                                 
              |         | 2 = Configuration Flash SPI (cs1) selected.                                  
              |         | 3 = Reserved                                                                 
        ------+---------+------------------------------------------------------------------------------
        01:00 | SPEED   | Strapped for ADCLS                                                           
              |         | 0 = 10 MHz operation. (10.42 MHz)                                            
              |         | 1 = 20 MHz operation  (20.83 MHz)                                            
              |         | 2 = 30 MHz operation (31.25MHz)                                              
              |         | 3 = 8   MHz operation (7.8 MHz)                                              
        ------+---------+------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['FLASH_SPI_RD']='''

    0x010C:    FLASH_SPI_RD - Configuration flash SPI read

        Write operations are flow controlled. Read, reads shifted in bit from prior write operation.

        ------+-------+------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                      
        ------+-------+------------------------------------------------------------------------------------------------------------------
        31:00 | DAT   | Data shifted in from SPI_WR command.  Data shifts in the LSB of the current byte pointed to by the read pointer. 
        ------+-------+------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['FLASH_SPI_RD_DMA']='''

    0x0114:    FLASH_SPI_RD_DMA - Configuration flash SPI DMA read

        Read operation is flow-controlled, performing a 32 bit shift operation on the selected SPI device.  X's are shifted out while the readbits are collected for return.

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        31:00 | DAT   | 32-bit read-back data. 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['FLASH_SPI_WR']='''

    0x0110:    FLASH_SPI_WR - Configuration flash SPI write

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
registry['help']['reg']['FPGA_DIAG']='''

    0x00F8:    FPGA_DIAG - For DCV use in databus testing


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
registry['help']['reg']['FPGA_DIAG_Kayak']='''

    0x000C:    FPGA_DIAG_Kayak - For DCV use to check data bus integrity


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
registry['help']['reg']['FPGA_REV_Kayak']='''

    0x0004:    FPGA_REV_Kayak - FPGA Revision


        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:12 | MAJOR | Major version number 
        ------+-------+----------------------
        11:08 | MINOR | Minor version number 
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
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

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

        Pointer for the Capture Ram. The depth of the memory is determined by rtl parameters CAPWIDTH and CAPDEPTH which are read back as MXB and MXP in the ILA_DAT register.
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

        Trigger Hold Off value, DAT, is the number of cycles matching required to generate the trigger to stop capture.  This register also records the number of trigger matches, MATCHNUM, detected since the module was ARM'd.  MATCHNUM is cleared when the module is ARM'd.
        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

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

        IMPORTANT NOTE: THIS REGISTER IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.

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

        IMPORTANT NOTE: THIS REGISTER IS FOR USE WITH THE DIAMONDX INSTRUMENT ONLY. NOT FOR USE WITH THE X-SERIES INSTRUMENT.
        This sets the delay for the input Trigger. There are up to 8 triggers available, the number is specific to the instrument is indicated in ITRG_CSR_P_MAX field.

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

        IMPORTANT NOTE: THIS REGISTER IS FOR USE WITH THE DIAMONDX INSTRUMENT ONLY. NOT FOR USE WITH THE X-SERIES INSTRUMENT.
        The NUM field in this register is the pointer associated with the ITRG_CSR hydrant.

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
registry['help']['reg']['KAYAK_CONTROL_Kayak']='''

    0x011C:    KAYAK_CONTROL_Kayak - Global control


        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                  | Description                                                                                                                                                                                                                                                     
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | TRG_SYNC_NEW_EN_WE    |                                                                                                                                                                                                                                                                 
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | TRG_SYNC_NEW_EN       | Write to a 1 to enable the new sync bus trigger scheme where the kayak FPGA simply forwards the sync bus triggers to the sailboat FPGA.                                                                                                                         
              |                       | Clear to a 0 to use the old scheme where sync bus triggers are forwarded to the sailboat FPGAs as source synchronous triggers.                                                                                                                                  
              |                       | TRG_SYNC_NEW_EN is only available in sailboat FPGA v3.42.7 and later.                                                                                                                                                                                           
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | SQR_SIN_CTL_WE        |                                                                                                                                                                                                                                                                 
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        10:09 | SQR_SIN_CTL           | Enables or disables the instrument 100MHz square and sine wave generators.                                                                                                                                                                                      
              |                       | For -001 versions of the WDSP this field supports the following.                                                                                                                                                                                                
              |                       | 2'b00 :  Square/sin wave on/off control uses bit TEST_CLK100_EN                                                                                                                                                                                                 
              |                       | 2'b01 :  Not supported                                                                                                                                                                                                                                          
              |                       | 2'b10 :  Not supported                                                                                                                                                                                                                                          
              |                       | 2'b11 :  Both square and sine wave generators are enabled                                                                                                                                                                                                       
              |                       | For -002 versions of the WDSP this field supports the following:                                                                                                                                                                                                
              |                       | 2'b00 :  Square/sin wave on/off control uses bit TEST_CLK100_EN                                                                                                                                                                                                 
              |                       | 2'b01 :  Sine wave generator on; square wave generator off                                                                                                                                                                                                      
              |                       | 2'b10 :  Square wave generator on; sine wave generator off                                                                                                                                                                                                      
              |                       | 2'b11 :  Both square and sine wave generators are enabled                                                                                                                                                                                                       
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | PWR_ADC_SDA_MON       | Value on the input (to the Kayak FPGA) side of the bidirectional I/O connected to the power monitor ADC I2C bus SDA connection.                                                                                                                                 
              |                       | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                                                                            
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | PWR_ADC_SDA_FRC_EN_WE |                                                                                                                                                                                                                                                                 
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | PWR_ADC_SDA_FRC_EN    | Configures the bidirectional I/O connection to the power monitor ADC I2C bus SDA line as an output from the Kayak. When this bit is set to a logic 1, the value in bit PWR_ADC_SDA_FRC is driven from the Kayak FPGA to the SDA input on the power monitor ADC. 
              |                       | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                                                                            
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | PWR_ADC_SDA_FRC_WE    |                                                                                                                                                                                                                                                                 
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | PWR_ADC_SDA_FRC       | Force logic value when driving the power monitor ADC I2C bus SDA connection from the Kayak FPGA.                                                                                                                                                                
              |                       | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                                                                            
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | PWR_ADC_SCL_WE        |                                                                                                                                                                                                                                                                 
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | PWR_ADC_SCL           | Direct digital control of the I2C bus SCL line from the Kayak FPGA to the power monitor ADC.                                                                                                                                                                    
              |                       | IMPORTANT NOTE: THIS BIT IS FOR DEBUG ONLY  -  NOT FOR SOFTWARE USE.                                                                                                                                                                                            
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | TEST_CLK100_EN_WE     |                                                                                                                                                                                                                                                                 
        ------+-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | TEST_CLK100_EN        | Common enable for both the board-level 100MHz square and sine wave generators that connect to the Sailboat inputs on Slice 1 and Slice 2. Note that this bit only has an effect if the SQR_SIN_CTL field is set to 2'b00.                                       
              |                       | 0 ... 100MHz generators disabled.                                                                                                                                                                                                                               
              |                       | 1 ... 100MHz generators enabled.                                                                                                                                                                                                                                
        ------+-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['KAYAK_STATUS_Kayak']='''

    0x0100:    KAYAK_STATUS_Kayak - Global status

        This register provides global indicators of status.

        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | TRG_SYNC_NEW  | Asserted high when this version of the kayak FPGA passes sync bus start triggers directly to the two sailboat FPGAs rather than older versions of kayak which forward a source-synchronous version of sync bus triggers to the sailboat FPGAs.                                                                                                                                                                                                                             
              |               | Deasserted low when this version of the kayak FPGA forwards a source synchronous version of the sync bus trigger to the two sailboat FPGAs. Only sailboat versions 3.42.6 and earlier support source-synchronous triggers. Only kayak versions 2.1.12 and earlier generate source-synchronous triggers.                                                                                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DIG_CLK_BUSY  | Asserted high when the DIG loop gain changes from a zero value to a non-zero value. Deasserted low after an interval specified in the CLK_DDS_SETTLE register.  This models the settling delay required when the DIG DDS frequency is changed.                                                                                                                                                                                                                             
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CLK_DDS_BUSY  | A SPI transaction with one of the three Clock Module DDS' is in progress (see registers CLK_DDS_CSR, CLK_DDS_INS, and CLK_DDS_DATA0/1/2/3). This bit should be polled to determine when a SPI transaction is complete before initiating another transaction. This is a mirror of the BUSY bit in the CLK_DDS_CSR register. Note that any attempt to initiate a DDS transaction while the CLK_DDS_BUSY bit is asserted high will have no effect (the attempt will be lost). 
              |               | 0  -  No SPI transaction is in progress.                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |               | 1  -  A SPI transaction is in progress.                                                                                                                                                                                                                                                                                                                                                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CLK_JESD_BUSY | A SPI transaction with one of the two JESD clock buffers/dividers is in progress (see registers CLK_JESD_CSR, CLK_JESD_ADR, CLK_JESD_WDATA and CLK_JESD_RDATA). This bit should be polled to determine when a SPI transaction is complete before initiating another transaction.  Note that any attempt to initiate a DDS transaction while the CLK_DDS_BUSY bit is asserted high will have no effect (the attempt will be lost).                                          
              |               | 0  -  No SPI transaction is in progress.                                                                                                                                                                                                                                                                                                                                                                                                                                   
              |               | 1  -  A SPI transaction is in progress.                                                                                                                                                                                                                                                                                                                                                                                                                                    
        ------+---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['KAYAK_TEST_TEMP_Kayak']='''

    0x0104:    KAYAK_TEST_TEMP_Kayak - Bus access test register

        This register will be removed after sprint 1.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        15:00 | DATA  | Test data field.  This register is intended only for initial test of the CPI SPI interface. 
        ------+-------+--------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['RSRC_MSK_Kayak']='''

    0x0010:    RSRC_MSK_Kayak - Resource Mask hydrant


        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | DATA  | ResourceMask value, hydrant interface.  Each adjacent write then accesses the next 16 bit value. One bit enables one resource when this access mode is selected. This register has N locations depending on the number of total resources (MAXR) specified. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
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
        05:00 | ADR              | Pointer to next 32bit section to access from RSRC_MSK register.  Auto-incs on each access to RSRC_MSK                                         
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSRC_MSK_P_Kayak']='''

    0x0014:    RSRC_MSK_P_Kayak - Resource Mask Hydrant pointer


        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                                                 
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
        15:13 | MAXR         | Max Resource Number set by module strapping (design hardwire).                                                                              
              |              | 0= no resources, 1=16, 2=32, 3=64, ... 7= 1024                                                                                              
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
        12:10 | UNUSED       | None                                                                                                                                        
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
           09 | SPI_LFSR_ERR | This error is asserted when the value being written to SPI_LFSR does not match the LFSR value produced using the current value of SPI_LFSR. 
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
           08 | CLR          | Resets the RSRC_MSK to 0 in all bits                                                                                                        
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
           07 | ADR_WE       |                                                                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------------------------------------------------------
        06:00 | ADR          | Pointer to next 16bit section to access with the RSRC_MSK  register.  Auto-incs on each access to RSRC_MSK                                  
        ------+--------------+--------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_CONTROL']='''

    0x0118:    SAIL_CONTROL - Global control register


        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                                                                                                                                                                                                                                                                                         
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | TRG_SYNC_NEW_EN_WE |                                                                                                                                                                                                                                                                                                                                                                     
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | TRG_SYNC_NEW_EN    | Set to a 1 to enable the newer sync bus trigger forwarding scheme supported in kayak FPGAs v2.1.13 and later, and sailboat FPGAs v3.42.7 and later.                                                                                                                                                                                                                 
              |                    | Clear to a 0 to enable the older source synchronous start trigger scheme supported in kayak FPGAs v2.1.12 and earlier, and sailboat FPGAs v3.42.6 and earlier.                                                                                                                                                                                                      
              |                    | By default, the sailboat FPGAs support the older source synchronous trigger scheme.                                                                                                                                                                                                                                                                                 
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | CH1_START_TRG_WE   |                                                                                                                                                                                                                                                                                                                                                                     
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | CH1_START_TRG      | Selects whether Channel 1 data capture or power measurement is initiated using the Channel 1 start trigger or Channel 2 start trigger.                                                                                                                                                                                                                              
              |                    | 0 ... CH1 start trigger is used to initiate a data capture or power measurement on Channel 1                                                                                                                                                                                                                                                                        
              |                    | 1 ... CH2 start trigger is used to initiate a data capture or power measurement on Channel 1                                                                                                                                                                                                                                                                        
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | TRG_LOG_RST        | Write a logic one to this bit to reset the trigger log. What actually gets reset is the DIG_TRG_LOG_CNT register and the internal trigger log pointer.                                                                                                                                                                                                              
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | TRG_LOG_NO_WRAP_WE |                                                                                                                                                                                                                                                                                                                                                                     
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | TRG_LOG_NO_WRAP    | By default, when this bit is a logic 0, the trigger log will wrap around when more than 1024 trigger events have been logged.  When TRIG_LOG_NO_WRAP is set to a logic 1, the trigger log will not wrap.  Instead, it will stop loggin trigger events when the internal address pointer reaches its maximum value of 2046, i.e., when 1024 events have been logged. 
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | TRG_LOG_EN_WE      |                                                                                                                                                                                                                                                                                                                                                                     
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | TRG_LOG_EN         | Enable trigger event logging.                                                                                                                                                                                                                                                                                                                                       
              |                    | 0 ... Trigger event logging disabled.                                                                                                                                                                                                                                                                                                                               
              |                    | 1 ... Trigger event logging enabled.                                                                                                                                                                                                                                                                                                                                
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CH2_START_TRG_WE   |                                                                                                                                                                                                                                                                                                                                                                     
        ------+--------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CH2_START_TRG      | Allows channel 2 start trigger to be the channel 1 start trigger.                                                                                                                                                                                                                                                                                                   
              |                    | 0 ... CH2 start trigger is not the same as the CH1 start trigger (CH1andCH2 have independent triggers).                                                                                                                                                                                                                                                             
              |                    | 1 ... CH2 start trigger is the same as the CH1 start trigger (CH1 start trigger is used for both channels).                                                                                                                                                                                                                                                         
        ------+--------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_DCV_CTL']='''

    0x0124:    SAIL_DCV_CTL - DCV ADC switch override and cross-segment test


        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                                                                                                
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | TEST_MODE_WE     |                                                                                                                                                                            
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | TEST_MODE        | When the DCV_ADC_INPUT bit is a logic 1, the TEST_MODE bit selects between the 100MHz square and sine wave inputs.                                                         
              |                  | 0 ... 100MHz square wave input selected.                                                                                                                                   
              |                  | 1 ... 100MHz sine wave input selected.                                                                                                                                     
              |                  | IMPORTANT NOTE: THIS BIT IS VALID ONLY FOR RESOURCES 2and3. IT HAS NOT EFFECT FOR RESOURCES 0and1 WHERE THE DCV_ADC_INPUT BIT ALWAYS SELECTS THE 100MHZ SQUARE WAVE INPUT. 
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | DCV_ADC_INPUT_WE |                                                                                                                                                                            
        ------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DCV_ADC_INPUT    | Override to connect the ADC input to the DCV Test Input.                                                                                                                   
              |                  | 0 ... ADC input is connected to the channel input signal select switch (see Figure 61).                                                                                    
              |                  | 1 ... ADC input is connected to the DCV Test Input.                                                                                                                        
              |                  | It is the responsibility of DCV to ensure this bit is left in a logic 0 state for mission-mode software operation.                                                         
        ------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_PATGEN']='''

    0x012C:    SAIL_PATGEN - Pattern Generator memory hydrant

        Hydrant register for access to Pattern Generator Pattern Memory.

        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
        15:00 | VAL   | 16-bit signed real-only sample or complex sample real or imaginery component. 
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_PATGEN_P']='''

    0x0130:    SAIL_PATGEN_P - Address pointer for SAIL_PATGEN

        Address pointer for the SAIL_PATGEN hydrant. This address register auto-increments when the SAIL_PATGEN register is written or read.

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        12:00 | ADR   | Pattern Memory address 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['SAIL_PATGEN_SZ']='''

    0x0134:    SAIL_PATGEN_SZ - Pattern size in Pattern Generator Pattern Memory


        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                                                                                                     
        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | VAL_WE |                                                                                                                                                                                                                                                                                                                 
        ------+--------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | VAL    | Size of the pattern in Pattern Memory (see hydrant SAIL_PATGEN). VAL is in units of "Sample Groups", where a Sample Group may be a  group of up to 8 consecutive real-only samples or up to 4 consecutive complex samples. Sample Groups are aligned on modulo-8 address boundaries in the SAIL_PATGEN hydrant. 
              |        | A value of 0 for VAL means 1024.                                                                                                                                                                                                                                                                                
        ------+--------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_STATUS']='''

    0x0100:    SAIL_STATUS - Global status register


        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name                 | Description                                                                                                                                                                                                                                                                                                                                                                                                                              
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | TRG_SYNC_NEW         | Set to a logic 1 when this version of the sailboat FPGA supports sync bus triggers forwarded directly by the kayak FPGA rather than older versions of the sailboat FPGA which require source synchronous triggers from the kayak FPGA.                                                                                                                                                                                                   
              |                      | Cleared to a logic 0 when this version of the sailboat FPGA supports only source synchronous triggers from the kayak FPGA.                                                                                                                                                                                                                                                                                                               
              |                      | Source synchronous triggers are supported only in kayak v2.1.12 and earlier, and sailboat v3.42.6 and earlier.                                                                                                                                                                                                                                                                                                                           
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | MOD2_CAPTURE_EN      | Reports a logic 1 if the sample capture, power measurement, and UTP averaging engines support modulo-2 samples sizes for real-only samples and modulo-1 sample sizes for complex data.                                                                                                                                                                                                                                                   
              |                      | Reports a logic 0 if  capture, power measurement, and UTP averaging engine operations are restricted to modulo-16 sample sizes for complex data and modulo-32 for real-only data.                                                                                                                                                                                                                                                        
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | XSEG_UTP_SYNC_BUSY   | Asserted high when the DIG_XSEG_CTL register UTP_SYNC bit is written with a logic 1 and deasserted low when the cross-segment UTP align process is complete.                                                                                                                                                                                                                                                                             
              |                      | Note that the duration for which XSEG_UTP_SYNC_BUSY bit is asserted high depends on the Block 2 decimation (DIG DSP register FPGA_DSP_DECIM) setting and the ADC converter rate:                                                                                                                                                                                                                                                         
              |                      | 0 stages ... 275nsec                                                                                                                                                                                                                                                                                                                                                                                                                     
              |                      | 1 stages ... 0.65usec  -  0.35usec                                                                                                                                                                                                                                                                                                                                                                                                       
              |                      | 2 stages ... 1.30usec  -  0.69usec                                                                                                                                                                                                                                                                                                                                                                                                       
              |                      | 3 stages ... 2.69usec  -  1.38usec                                                                                                                                                                                                                                                                                                                                                                                                       
              |                      | 4 stages ... 5.38usec  -  2.75usec                                                                                                                                                                                                                                                                                                                                                                                                       
              |                      | 5 stages ... 8.75sec  -  5.5usec                                                                                                                                                                                                                                                                                                                                                                                                         
              |                      | 6 stages ... 17.5usec  -  11usec                                                                                                                                                                                                                                                                                                                                                                                                         
              |                      | 7 stages ... 35usec  -  22usec                                                                                                                                                                                                                                                                                                                                                                                                           
              |                      | 8 stages ... 70usec  -  44usec                                                                                                                                                                                                                                                                                                                                                                                                           
              |                      | 9 stages ... 140usec  -  88usec                                                                                                                                                                                                                                                                                                                                                                                                          
              |                      | IMPORTANT NOTE: XSEG_UTP_SYNC_BUSY should be polled only on the same segment that issued the cross-segment alignment command. Although the XSEG_UTP_SYNC_BUSY bit on the other segment will also be asserted there will be a delay of up to 270nsec from when the cross-segment align command is issued on one segment and the XSEG_UTP_SYNC_BUSY bit asserts on the other segment.                                                      
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           13 | OVERRANGE_DETECTED   | This bit is set to a logic 1 if the DIG_DSP register's GAIN_2X_OVF_UNF bit or ADC_MAX_CODE_DETECTED bit is asserted high for any resource, or if the DIG_CONTROL register ADC_OVERRANGE bit is set to a logic 1.                                                                                                                                                                                                                         
              |                      | Note that GAIN_2X_OVF_UNF and ADC_MAX_CODE_DETECTED are sticky bits and are cleared by writing the corresponding bit with a logic 1. The ADC_OVERRANGE bit is cleared by writing a logic one to the DIG_CONTROL register CLR_OVERRANGE bit.                                                                                                                                                                                              
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           12 | UTP_READ_RDY         | Asserted high when a UTP read-back operation has been started by writing a logic 1 to the UTP_READ_START bit and the read-back pipeline is initialized with UTP-averaged data. Deasserted low when there is no UTP-averaged data available for read-back. Note that during a UTP read-back operation this bit will periodically deassert if the CPU read-back rate is greater than the rate at which UTP-averaged data can be generated. 
              |                      | This is a mirror of the DIG_UTP_CSR register UTP_READ_RDY bit.                                                                                                                                                                                                                                                                                                                                                                           
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | UTP_READ_BUSY        | Asserted high when a UTP-averging read-back operation is initiated by writing the DIG_UTP_CSR register UTP_READ_START bit with a logic 1. Deasserted low when the UTP-averaging process is complete and the UTP-averaging engine has returned to the IDLE state.                                                                                                                                                                         
              |                      | This bit is a mirror of the DIG_UTP_CSR register UTP_READ_BUSY bit.                                                                                                                                                                                                                                                                                                                                                                      
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | DFA_DMA_BUSY         | Asserted high when DFA DMA is in progress. Deasserted low when DFA DMA is complete.                                                                                                                                                                                                                                                                                                                                                      
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           09 | SWITCH_BUSY          | Asserted high when either of the two ADC input switches changes state either due to the SAIL_SWITCH_CTL register CONNECT bit changing state or the SAIL_DCV_CTL register DCV_ADC_INPUT bit changing state.                                                                                                                                                                                                                               
              |                      | This bit is the logical OR of the SAIL_SWITCH_CTL register BUSY bits for both resources.                                                                                                                                                                                                                                                                                                                                                 
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           08 | DIG_CAPTURE_CH2_BUSY | Asserted high when a digitizer capture is initiated for Channel 2 by the associated DIG_CONTROL register CAPTURE_ARM bit transitioning from a logic 0 to a logic 1. Deasserted low when the data capture is complete, the Power Meter capture is complete, and all capture data has been flushed to capture memory.                                                                                                                      
              |                      | This bit is a mirror of the DIG_STATUS register CAPTURE_BUSY bit for Channel 2.                                                                                                                                                                                                                                                                                                                                                          
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           07 | DIG_CAPTURE_CH1_BUSY | Asserted high when a digitizer capture is initiated for Channel 1 by the associated DIG_CONTROL register CAPTURE_ARM bit transitioning from a logic 0 to a logic 1. Deasserted low when the data capture is complete, the Power Meter capture is complete, and all capture data has been flushed to capture memory.                                                                                                                      
              |                      | This bit is a mirror of the DIG_STATUS register CAPTURE_BUSY bit for Channel 1.                                                                                                                                                                                                                                                                                                                                                          
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | DIG_JESD_RST_BUSY    | Asserted high when the DIG_JESD_CSR register JESD_RST bit is written with a logic 1. Deasserted low when the reset process is complete.                                                                                                                                                                                                                                                                                                  
              |                      | This bit is a mirror of the DIG_JESD_CSR register JESD_RST_BUSY bit.                                                                                                                                                                                                                                                                                                                                                                     
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | DIG_SPI_BUSY         | Asserted high when a DIG SPI operation is in progress or the DIG_SPI_WR FIFO is not empty. Deasserted low when no DIG SPI operation is in progress and the DIG_SPI_WR FIFO is empty. This is a mirror of the DIG_SPI_CSR register BUSY bit.                                                                                                                                                                                              
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | DIG_PRBS23_BUSY      | Asserted high when a PRBS23 sequence check operation is initiated. Deasserted low when the operation is complete. Note that this bit is the aggregate of the DIG_PRBS23_CSR register BUSY bits. When the BUSY bit for either of the resource-based DIG_PRBS23_CSR registers is asserted, the DIG_PRBS23_BUSY bit is asserted.                                                                                                            
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | DIG_CAPTURE_BUSY     | Asserted high when a digitizer capture is initiated for either Channel 1 or Channel 2. Deasserted low when the capture is complete for both channels. This bit is the logical OR of the DIG_STATUS register CAPTURE_BUSY bits.                                                                                                                                                                                                           
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | DIG_DDR_INIT_DONE    | DIG DDR4 memory initialization status. This is a mirror of the DDR4_INIT_DONE bit in the DIG_MEM_CSR register.                                                                                                                                                                                                                                                                                                                           
              |                      | 0  -  Capture DDR4 controller not initialized                                                                                                                                                                                                                                                                                                                                                                                            
              |                      | 1  -  Capture DDR4 controller initialized                                                                                                                                                                                                                                                                                                                                                                                                
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | DIG_DDR_BIST_BUSY    | Asserted high when the DIG_DDR_BIST_CSR register START bit is written with a logic 1. Deasserted low when the BIST operation is complete.                                                                                                                                                                                                                                                                                                
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | DIG_CLK_FREQ_BUSY    | This is a mirror of the DIG_JESD_CLK_FREQ register BUSY bit.                                                                                                                                                                                                                                                                                                                                                                             
        ------+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SAIL_SWITCH_CTL']='''

    0x0120:    SAIL_SWITCH_CTL - ADC input switch control register


        ------+------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                                                                                                                                                                                                                                                                                                
        ------+------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | ERROR      | Asserted high for both resources for the corresponding channel when the CONNECT bits for the two resources on the same channel are written with a logic 1 in the same register write operation.                                                                                                                                                                                            
              |            | If the CONNECT bit for resources 0 and 1 are written with a logic 1 in the same register write operation, then the Error bit in both resource SAIL_SWITCH_CTL registers will be asserted high. In addition, the CONNECT operation will fail leaving the channel 1 Signal Input switch in the NC position, and the CONNECT bits for resources 0 and 1 will read back a logic 0.             
              |            | Similarly, if the CONNECT bit for resources 2 and 3 are written with a logic 1 in the same register write operation, then the Error bit for both resource SAIL_SWITCH_CTL registers will be asserted high. In addition, the CONNECT operation will fail leaving the channel 1 Signal Input switch in the NC position, and the CONNECT bits for resources 0 and 1 will read back a logic 0. 
              |            | This is a sticky bit and, when asserted high, must be written with a logic 1 to clear it back to 0.                                                                                                                                                                                                                                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CONNECT_WE |                                                                                                                                                                                                                                                                                                                                                                                            
        ------+------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CONNECT    | Connects the ADC input to the signal input for the associated resource (resources 1A and 1B for channel 1 and resources 2A and 2B for channel 2).                                                                                                                                                                                                                                          
              |            | 0 ... ADC input not connected.                                                                                                                                                                                                                                                                                                                                                             
              |            | 1 ... ADC input connected.                                                                                                                                                                                                                                                                                                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_SWITCH_DEL']='''

    0x0128:    SAIL_SWITCH_DEL - ADC input switch delay


        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                                                                                                                                           
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           11 | BUSY   | Asserted high for the duration specified in the VAL field when the switch associated with the given resource changes state either by writing the SAIL_SWITCH_CTL register CONNECT bit or the SAIL_DCV_CTL register DCV_ADC_INPUT bit. 
              |        | The logical OR of the BUSY bits for both resources is mirrored in the SAIL_STATUS register as the SWITCH_BUSY bit.                                                                                                                    
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           10 | VAL_WE |                                                                                                                                                                                                                                       
        ------+--------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        09:00 | VAL    | ADC input switch settling time in units of 1 microsecond.                                                                                                                                                                             
        ------+--------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_TEST_TEMP']='''

    0x0104:    SAIL_TEST_TEMP - Test register

        This register is included in order to verify basic local bus write/read operation using the segbus connection from the CPIn device as part of the first Agile sprint.

        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                                       
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------
           31 | DIG_TEST_SRC_A | Control of the same named switch on the board. The settling time for this switch is 40usec.                                       
              |                | 0 ... 100MHz selected as output of test mux for ADC A                                                                             
              |                | 1 ... AWG loopback selected as output of test mux for ADC A                                                                       
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------
           30 | DIG_TEST_SRC_B | Control of the same named switch on the board. The settling time for this switch is 40usec.                                       
              |                | 0 ... 100MHz selected as output of test mux for ADC B                                                                             
              |                | 1 ... AWG loopback selected as output of test mux for ADC B                                                                       
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------
           29 | DIG_IN_SRC_A   | Control of the same named switch on the board. The settling time for this switch is 40usec.                                       
              |                | 0 ... SMA connecter signal connected to ADC A input                                                                               
              |                | 1 ... ADC A Test mux output connected to ADC A input                                                                              
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------
           28 | DIG_IN_SRC_B   | Control of the same named switch on the board. The settling time for this switch is 40usec.                                       
              |                | 0 ... SMA connecter signal connected to ADC B input                                                                               
              |                | 1 ... ADC B Test mux output connected to ADC B input                                                                              
        ------+----------------+-----------------------------------------------------------------------------------------------------------------------------------
        27:00 | TEST_DATA      | This register is included only to verify full 32-bit read and write access to the FPGA local bus using the CPIn segbus interface. 
        ------+----------------+----------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SAIL_TRG_TEST']='''

    0x011C:    SAIL_TRG_TEST - Trigger I/O test register

        DEPRICATED IN DIAMONDX. THIS REGISTER IS FOR USE ONLY WITH THE X-SERIES INSTRUMENT AND IS NOT USED IN THE DIAMONDX INSTRUMENT.

        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name              | Description                                                                                                                                                                                            
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           16 | TRG_BUS_FRC_EN_WE |                                                                                                                                                                                                        
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           15 | TRG_BUS_FRC_EN    | When this bit is a logic 1, the value in the TRG_BUS_FRC field is driven onto the trigger bus from the Sailboat FPGA.                                                                                  
              |                   | 0 ... Trigger pins are inputs only to the Sailboat FPGA.                                                                                                                                               
              |                   | 1 ... Trigger pins are outputs from the Sailboat FPGA.                                                                                                                                                 
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           14 | TRG_BUS_FRC_WE    |                                                                                                                                                                                                        
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        13:07 | TRG_BUS_FRC       | Drives the trigger bus connections to the Kayak FPGA when the TRG_BUS_FRC_EN bit is set to a logic 1. If TRG_BUS_FRC_EN is a logic 0 then the trigger bus pins operate as inputs to the Sailboat FPGA. 
              |                   | Bit                                                                                                                                                                                                    
              |                   | 13 ... KYK_CLK33                                                                                                                                                                                       
              |                   | 12 ... CH2_STOP                                                                                                                                                                                        
              |                   | 11 ... CH1_STOP                                                                                                                                                                                        
              |                   | 10 ... CH2_ARM                                                                                                                                                                                         
              |                   | 9   ... CH1_ARM                                                                                                                                                                                        
              |                   | 8   ... CH2_START                                                                                                                                                                                      
              |                   | 7   ... CH1_START                                                                                                                                                                                      
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           06 | KYK_CLK33_MON     | Reports the current logic level on the trigger clk33 pin.                                                                                                                                              
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           05 | CH2_STOP_MON      | Reports the current logic level on the channel 2 stop trigger pin.                                                                                                                                     
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           04 | CH1_STOP_MON      | Reports the current logic level on the channel 1 stop trigger pin.                                                                                                                                     
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           03 | CH2_ARM_MON       | Reports the current logic level on the channel 2 arm trigger pin.                                                                                                                                      
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           02 | CH1_ARM_MON       | Reports the current logic level on the channel 1 arm trigger pin.                                                                                                                                      
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           01 | CH2_START_MON     | Reports the current logic level on the channel 2 start trigger pin.                                                                                                                                    
        ------+-------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
           00 | CH1_START_MON     | Reports the current logic level on the channel 1 start trigger pin.                                                                                                                                    
        ------+-------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SBSLV_REV']='''

    0x1FFC:    SBSLV_REV - Seg Bus Slave Revision number

        IMPORTANT NOTE: THIS REGISTER IS FOR USE WITH THE DIAMONDX INSTRUMENT ONLY. NOT FOR USE WITH THE X-SERIES INSTRUMENT.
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
registry['help']['reg']['SPI_LFSR_Kayak']='''

    0x0008:    SPI_LFSR_Kayak - Spi LFSR test register

        This register is intended for SpiBus data robustness testing with the BusSmash mechanism.

        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                                                                                                              
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        15:00 | SEED  | Current value for the 32-bit LFSR represented by the polynomial 2**(16) + 2**(15) + 2**(13) + 2**(4) + 1. Bit 0 is the LSB. :Reading this register causes it to advance to the next number in the sequence. Writing to this register updates the SEED and generates an error if the write value does not equal the next value in the sequence. See RSRC_MSK_P for the latched error bit. 
        ------+-------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ 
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
registry['help']['reg']['STATUS_Kayak']='''

    0x0000:    STATUS_Kayak - Module status register

        Status returned for the Kayak FPGA will be the SlotID and CageID of the X-Series Backplane.
        DEPRICATED IN DMDx
        IMPORTANT NOTE: IN THE DMDx PLATFORM THIS REGISTER WILL ALWAYS READ BACK 0.

        ------+--------+--------------
          Bit | Name   | Description  
        ------+--------+--------------
        06:05 | CAGEID | None         
        ------+--------+--------------
        04:00 | SLOTID | None         
        ------+--------+-------------- 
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
registry['help']['reg']['TRG_ARM_SEL_Kayak']='''

    0x030C:    TRG_ARM_SEL_Kayak - Arm Trigger Sync Bus Selection

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY WRITE TO THIS REGISTER WILL HAVE NO EFFECT.

        ------+--------+-----------------------------------------------
          Bit | Name   | Description                                   
        ------+--------+-----------------------------------------------
           15 | CH4_WE |                                               
        ------+--------+-----------------------------------------------
        14:12 | CH4    | Sync Bus event selection for CH4 arm trigger. 
        ------+--------+-----------------------------------------------
           11 | CH3_WE |                                               
        ------+--------+-----------------------------------------------
        10:08 | CH3    | Sync Bus event selection for CH3 arm trigger. 
        ------+--------+-----------------------------------------------
           07 | CH2_WE |                                               
        ------+--------+-----------------------------------------------
        06:04 | CH2    | Sync Bus event selection for CH2 arm trigger. 
        ------+--------+-----------------------------------------------
           03 | CH1_WE |                                               
        ------+--------+-----------------------------------------------
        02:00 | CH1    | Sync Bus event selection for CH1 arm trigger. 
        ------+--------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_EXT_RCV_Kayak']='''

    0x0304:    TRG_EXT_RCV_Kayak - Sync Bus External Receiver On

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY WRITE TO THIS REGISTER WILL HAVE NO EFFECT.

        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | SEL   | Enable backplane synchronization input transceiver.  Bits in the 8-bit SEL field correspond to bits in the Sync Bus Event transceiver. Bit 0 corresponds to the enable for Sync Bus input 0, bit 1 to Sync Bus input 1, and so on, up to Bit 7 corresponding to the enable for Sync Bus input 8. 
        ------+-------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_INT_RCV_Kayak']='''

    0x0300:    TRG_INT_RCV_Kayak - Sync Bus Internal Receiver On

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY WRITE TO THIS REGISTER WILL HAVE NO EFFECT.

        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                                                                                                                                                                               
        ------+-------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        07:00 | SEL   | Enable FPGA synchronization input.  Bits in the 8-bit SEL field correspond to bits in the Sync Bus Event input. Bit 0 corresponds to the enable for Sync Bus input 1, bit 1 to Sync Bus input 2, and so on, up to Bit 7 corresponding to the enable for Sync Bus input 8. 
        ------+-------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_START_SEL_Kayak']='''

    0x0308:    TRG_START_SEL_Kayak - Start Trigger Sync Bus Selection

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY WRITE TO THIS REGISTER WILL HAVE NO EFFECT.

        ------+--------+-------------------------------------------------
          Bit | Name   | Description                                     
        ------+--------+-------------------------------------------------
           15 | CH4_WE |                                                 
        ------+--------+-------------------------------------------------
        14:12 | CH4    | Sync Bus event selection for CH4 start trigger. 
        ------+--------+-------------------------------------------------
           11 | CH3_WE |                                                 
        ------+--------+-------------------------------------------------
        10:08 | CH3    | Sync Bus event selection for CH3 start trigger. 
        ------+--------+-------------------------------------------------
           07 | CH2_WE |                                                 
        ------+--------+-------------------------------------------------
        06:04 | CH2    | Sync Bus event selection for CH2 start trigger. 
        ------+--------+-------------------------------------------------
           03 | CH1_WE |                                                 
        ------+--------+-------------------------------------------------
        02:00 | CH1    | Sync Bus event selection for CH1 start trigger. 
        ------+--------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRG_STOP_SEL_Kayak']='''

    0x0310:    TRG_STOP_SEL_Kayak - Stop Trigger Sync Bus Selection

        DEPRICATED IN DMDx
        IMPORTANT NOTE: THIS REGISTER APPLIES ONLY TO THE X-SERIES PLATFORM. IN THE DMDx PLATFORM ANY WRITE TO THIS REGISTER WILL HAVE NO EFFECT.

        ------+--------+------------------------------------------------
          Bit | Name   | Description                                    
        ------+--------+------------------------------------------------
           15 | CH4_WE |                                                
        ------+--------+------------------------------------------------
        14:12 | CH4    | Sync Bus event selection for CH4 stop trigger. 
        ------+--------+------------------------------------------------
           11 | CH3_WE |                                                
        ------+--------+------------------------------------------------
        10:08 | CH3    | Sync Bus event selection for CH3 stop trigger. 
        ------+--------+------------------------------------------------
           07 | CH2_WE |                                                
        ------+--------+------------------------------------------------
        06:04 | CH2    | Sync Bus event selection for CH2 stop trigger. 
        ------+--------+------------------------------------------------
           03 | CH1_WE |                                                
        ------+--------+------------------------------------------------
        02:00 | CH1    | Sync Bus event selection for CH1 stop trigger. 
        ------+--------+------------------------------------------------ 
'''
#################################################################################
registry['help']['regs']='''
Name                       |  Address | Description                                                                      
---------------------------+ ---------+----------------------------------------------------------------------------------
CLK_CAL_MUX_Kayak          |  0x0240  | Calibration mux control                                                          
CLK_DDS_CSR_Kayak          |  0x0200  | CLK1074, DIG DDS control                                                         
CLK_DDS_DATA0_Kayak        |  0x0208  | DDS data bits 15-0                                                               
CLK_DDS_DATA1_Kayak        |  0x020c  | DDS data bits 31-16                                                              
CLK_DDS_DATA2_Kayak        |  0x0210  | DDS data bits 47-32                                                              
CLK_DDS_DATA3_Kayak        |  0x0214  | DDS data bits 63-48                                                              
CLK_DDS_INS_Kayak          |  0x0204  | DDS read/write control and instruction                                           
CLK_DDS_SETTLE_Kayak       |  0x0230  | Settle time for the DIG DDS                                                      
CLK_DIG_CTRL_Kayak         |  0x0228  | Clock Module DIG path direct digital control                                     
CLK_DIG_CTRL_RD_Kayak      |  0x022c  | Clock Module DIG path readback                                                   
CLK_DIG_FREQ_Kayak         |  0x0234  | DIG DDS frequency specification                                                  
CLK_DIG_GAIN_TABLE_Kayak   |  0x0238  | Frequency-gain lookup table for the DIG DDS                                      
CLK_DIG_GAIN_TABLE_P_Kayak |  0x023c  | Address pointer for CLK_DIG_GAIN_TABLE                                           
CLK_JESD_ADR_Kayak         |  0x021c  | JESD clock buff/div SPI address                                                  
CLK_JESD_CSR_Kayak         |  0x0218  | JESD clock buff/div SPI control                                                  
CLK_JESD_RDATA_Kayak       |  0x0224  | JESD clock buff/div SPI read data                                                
CLK_JESD_WDATA_Kayak       |  0x0220  | JESD clock buff/div SPI write data                                               
DBG_DIG_DCV                |  0x020c  | Resource-based register for DCV                                                  
DCV_SYNC_MON_Kayak         |  0x0108  | Sync Bus monitor                                                                 
DCV_TRIG_FRC_SEG1_Kayak    |  0x010c  | Segment 1 Trigger bus force levels control                                       
DCV_TRIG_FRC_SEG2_Kayak    |  0x0114  | Segment 2 Trigger bus force levels control                                       
DCV_TRIG_MON_SEG1_Kayak    |  0x0110  | Segment 1 Trigger bus monitor                                                    
DCV_TRIG_MON_SEG2_Kayak    |  0x0118  | Segment 2 Trigger bus monitor                                                    
DFA_CFG_MEM                |  0x1ed8  | DFA PCIe Link config memory read back                                            
DFA_CFG_MEM_P              |  0x1edc  | DFA PCIe Link config memory pointer                                              
DFA_CSR                    |  0x1e00  | DFA Control  and amp; Status                                                     
DFA_DBG_DCPL               |  0x1eb8  | DFA_DMA controller CPL data FIFO data, for debug read access                     
DFA_DBG_DCPL_P             |  0x1ebc  | DFA_DMA controller CPL data FIFO pointer, for debug read access                  
DFA_DBG_DMRX               |  0x1ec0  | DFA_DMA controller MRX data FIFO data, for debug read access                     
DFA_DBG_DMRX_P             |  0x1ec4  | DFA_DMA controller MRX data FIFO pointer, for debug read access                  
DFA_DBG_DTA                |  0x1eb0  | DFA_DMA controller descriptor table data, for debug read access                  
DFA_DBG_DTA_P              |  0x1eb4  | DFA_DMA controller descriptor table pointer, for debug read access               
DFA_DBG_ISDC               |  0x1ec8  | DFA_DMA controller SDC instruction FIFO data, for debug read access              
DFA_DBG_ISDC_P             |  0x1ecc  | DFA_DMA controller SDC instruction FIFO pointer, for debug read access           
DFA_DMA_CPU_L              |  0x1e08  | DFA DMA Descriptor table address (lsb)                                           
DFA_DMA_CPU_U              |  0x1e0c  | DFA DMA Descriptor table address (msb)                                           
DFA_DMA_CSR                |  0x1e04  | DFA DMA control  and amp; status                                                 
DFA_IPP_LOG_CMP0           |  0x1e48  | IPP TLP Log Trigger Compare DW0                                                  
DFA_IPP_LOG_CMP1           |  0x1e4c  | IPP TLP Log Trigger Compare DW1                                                  
DFA_IPP_LOG_CMP2           |  0x1e50  | IPP TLP Log Trigger Compare DW2                                                  
DFA_IPP_LOG_CSR            |  0x1e40  | IPP TLP Log Capture Setup                                                        
DFA_IPP_LOG_FILT           |  0x1e44  | IPP TLP Log Capture Filter                                                       
DFA_IPP_LOG_MSK0           |  0x1e58  | IPP TLP Log Trigger Mask DW0                                                     
DFA_IPP_LOG_MSK1           |  0x1e5c  | IPP TLP Log Trigger Mask DW1                                                     
DFA_IPP_LOG_MSK2           |  0x1e60  | IPP TLP Log Trigger Mask DW2                                                     
DFA_IPP_LOG_PTR            |  0x1e68  | IPP TLP Log Read  and amp; Write Addresses                                       
DFA_IPP_LOG_RDAT           |  0x1e70  | IPP TLP Log Read Data                                                            
DFA_IPP_PKT_ERR            |  0x1e74  | IPP Packet Error Status                                                          
DFA_LFSR                   |  0x1e10  | LFSR data checker for DMA commands                                               
DFA_LINK_STAT0             |  0x1ed0  | DFA PCIe Link config status                                                      
DFA_LINK_STAT1             |  0x1ed4  | DFA PCIe Link config status                                                      
DFA_OPA_LOG_CMP0           |  0x1e80  | OPA TLP Log Trigger Compare DW0                                                  
DFA_OPA_LOG_CMP1           |  0x1e84  | OPA TLP Log Trigger Compare DW1                                                  
DFA_OPA_LOG_CMP2           |  0x1e88  | OPA TLP Log Trigger Compare DW2                                                  
DFA_OPA_LOG_CMP3           |  0x1e8c  | OPA TLP Log Trigger Compare DW3                                                  
DFA_OPA_LOG_CSR            |  0x1e78  | OPA TLP Log Capture Setup                                                        
DFA_OPA_LOG_FILT           |  0x1e7c  | OPA TLP Log Capture Filter                                                       
DFA_OPA_LOG_MSK0           |  0x1e90  | OPA TLP Log Trigger Mask DW0                                                     
DFA_OPA_LOG_MSK1           |  0x1e94  | OPA TLP Log Trigger Mask DW1                                                     
DFA_OPA_LOG_MSK2           |  0x1e98  | OPA TLP Log Trigger Mask DW2                                                     
DFA_OPA_LOG_MSK3           |  0x1e9c  | OPA TLP Log Trigger Mask DW3                                                     
DFA_OPA_LOG_PTR            |  0x1ea0  | OPA TLP Log Read  and amp; Write Addresses                                       
DFA_OPA_LOG_RDAT           |  0x1ea8  | OPA TLP Log Read Data                                                            
DFA_OPA_PKT_ERR            |  0x1eac  | OPA Packet Error Status                                                          
DIG_ADC_IMM_DATA           |  0x0244  | Latest samples from the dual-ADC device                                          
DIG_CAPTURE_ADR            |  0x0264  | Capture start address register                                                   
DIG_CAPTURE_CNT            |  0x0268  | The number of samples actually recorded                                          
DIG_CAPTURE_SZ             |  0x0260  | Capture size register                                                            
DIG_CAP_DATA               |  0x0248  | Hydrant for internal FPGA capture memory                                         
DIG_CAP_DATA_P             |  0x024c  | Address pointer for DIG_CAP_DATA                                                 
DIG_CONTROL                |  0x0204  | Control of DIG operations                                                        
DIG_DDR_BIST_CSR           |  0x021c  | Capture memory BIST control and status                                           
DIG_DDR_BIST_DPTH          |  0x0220  | Capture memory BIST depth                                                        
DIG_DDR_BIST_EADR          |  0x0224  | Capture memory BIST error address                                                
DIG_DDR_BIST_EDAT          |  0x0228  | Capture memory BIST error bits                                                   
DIG_DPATH_DEL              |  0x028c  | ADC and Sailboat capture data path latency                                       
DIG_DSP                    |  0x0274  | DSP configuration of both ADC and FPGA                                           
DIG_JESD_CLK_FREQ          |  0x0208  | JESD interface clock frequency measurement                                       
DIG_JESD_CSR               |  0x025c  | JESD receive interface control and status                                        
DIG_JESD_INTREG            |  0x022c  | JESD-internal register access hydrant                                            
DIG_JESD_INTREG_P          |  0x0230  | Address for DG_JESD_INTREG hydrant                                               
DIG_JESD_PHY_DAT           |  0x026c  | JESD PHY AXI Lite Interface Hydrant                                              
DIG_JESD_PHY_DAT_P         |  0x0270  | Address pointer for DIG_JESD_PHY_DAT hydrant                                     
DIG_MEMDAT                 |  0x0214  | Hydrant for external DDR4 capture memory                                         
DIG_MEMDAT_P               |  0x0218  | Address pointer for DIG_MEMDAT                                                   
DIG_MEM_CSR                |  0x0210  | Capture memory control and status                                                
DIG_NUM_AVG_ACT            |  0x0298  | Actual number of UTP captures since last ARM                                     
DIG_NUM_AVG_REQ            |  0x0294  | Requested number of UTP cycles to capture                                        
DIG_NUM_LOOPS_ACT          |  0x02a0  | Actual number of Loops completed since last ARM                                  
DIG_NUM_LOOPS_REQ          |  0x029c  | Requested number of capture loops                                                
DIG_PRBS23_CSR             |  0x0250  | JESD link PRBS test checker control and status                                   
DIG_PRBS23_ERR_CNT         |  0x0258  | JESD link PRBS test error count                                                  
DIG_PRBS23_LEN             |  0x0254  | JESD link PRBS test length                                                       
DIG_PWR_DAT                |  0x02c4  | Power measure results hydrant                                                    
DIG_PWR_DAT_P              |  0x02c8  | Address pointer for DIG_PWR_DAT                                                  
DIG_PWR_HOLDOFF            |  0x02bc  | Hold-off after capture start for power measure                                   
DIG_PWR_TRG_CTL            |  0x02cc  | Power envelope trigger control                                                   
DIG_PWR_TRG_LVL1           |  0x02d0  | Power envelope threshold level 1                                                 
DIG_PWR_TRG_LVL2           |  0x02d4  | Power envelope threshold level 2                                                 
DIG_PWR_WINDOW             |  0x02c0  | Number of samples to accumulate in power measure                                 
DIG_REORDER_DAT            |  0x0278  | JESD core output sample reordering data table                                    
DIG_REORDER_DAT_P          |  0x027c  | Pointer for the DIG_REORDER_DAT hydrant                                          
DIG_SPI_CSR                |  0x0234  | Dual-ADC device SPI control and status                                           
DIG_SPI_RD                 |  0x023c  | Dual-ADC device SPI read                                                         
DIG_SPI_RD_DMA             |  0x0240  | Dual-ADC device SPI read DMA                                                     
DIG_SPI_WR                 |  0x0238  | Dual-ADC device SPI write                                                        
DIG_STATUS                 |  0x0200  | Status on DIG operations                                                         
DIG_SYNC_BUS               |  0x0280  | X-Series and Diamondx trigger event control                                      
DIG_TEST_AUX               |  0x0300  | Miscellaneous test control                                                       
DIG_TEST_DDS_CTL           |  0x02fc  | Test DDS Sine Wave generator control                                             
DIG_TEST_RAMP_GEN          |  0x02b8  | Test ramp sample data generator                                                  
DIG_TRG_CPU_CNT            |  0x02a8  | Number of CPU start triggers since last ARM                                      
DIG_TRG_LOG_CNT            |  0x02ac  | Number of trigger log entries                                                    
DIG_TRG_LOG_DAT            |  0x02b0  | Trigger Event Log data hydrant                                                   
DIG_TRG_LOG_DAT_P          |  0x02b4  | Address pointer for DIG_TRG_LOG_DAT                                              
DIG_TRG_NEG_DEL            |  0x0288  | User-specified negative trigger delay                                            
DIG_TRG_POS_DEL            |  0x0284  | User-specified capture start trigger positive delay                              
DIG_TRG_PWR_CNT            |  0x02d8  | Number of power envelope triggers since last ARM                                 
DIG_TRG_SYNC_CNT           |  0x02a4  | Number of backplane start triggers since last ARM                                
DIG_TUNE_H                 |  0x030c  | Most significant 16-bits of DDC phase increment                                  
DIG_TUNE_L                 |  0x0308  | Least significant 32-bits of DDC phase increment                                 
DIG_UTP_CSR                |  0x02dc  | UTP average read-back control register                                           
DIG_UTP_DATA               |  0x02e4  | UTP average data hydrant                                                         
DIG_UTP_DBG                |  0x02e8  | UTP average read-back debug register                                             
DIG_UTP_DBG2               |  0x02f8  | Second UTP average read-back debug register                                      
DIG_UTP_MULT_FAC0          |  0x02ec  | Bits 31:0 of UTP-averaged sample multiply factor                                 
DIG_UTP_MULT_FAC1          |  0x02f0  | Bits 63:32 of UTP-averaged sample multiply factor                                
DIG_UTP_PERIOD             |  0x0290  | UTP cycle period                                                                 
DIG_UTP_RDREQ_CNT          |  0x02f4  | Count of the number of DDR read requests issued                                  
DIG_UTP_SAMPLES            |  0x0310  | Number of UTP-averaged samples to read back                                      
DIG_UTP_START_ADR          |  0x02e0  | Start address for a UTP-average read-back operation                              
DIG_XSEG_CTL               |  0x0304  | Cross segment synchronization control                                            
DMA_CPUL                   |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU                   |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR                    |  0x0020  | None                                                                             
DSQ_BASE                   |  0x0038  | None                                                                             
DSQ_CTL                    |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR                   |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM                    |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                         
DSQ_MEM_P                  |  0x004c  | None                                                                             
DSQ_MFIFO                  |  0x0040  | None                                                                             
DSQ_MFIFO_P                |  0x0044  | None                                                                             
DSQ_STAT                   |  0x0034  | Status and Error flags                                                           
EVDSQ                      |  0x00d0  | Data Sequencer Flag map                                                          
EVGEN                      |  0x00d8  | Event Generator                                                                  
EVMAP                      |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG                     |  0x00e4  | Remote Event Debug                                                               
EVRGEN                     |  0x00e0  | Remote Event Generator                                                           
EVTRG_DLY                  |  0x00dc  | Event Alignment Delay                                                            
FLASH_SPI_CSR              |  0x0108  | Configuration flash SPI programming control/status                               
FLASH_SPI_RD               |  0x010c  | Configuration flash SPI read                                                     
FLASH_SPI_RD_DMA           |  0x0114  | Configuration flash SPI DMA read                                                 
FLASH_SPI_WR               |  0x0110  | Configuration flash SPI write                                                    
FPGA_DIAG                  |  0x00f8  | For DCV use in databus testing                                                   
FPGA_DIAG_Kayak            |  0x000c  | For DCV use to check data bus integrity                                          
FPGA_REV                   |  0x00fc  | FPGA Revision                                                                    
FPGA_REV_Kayak             |  0x0004  | FPGA Revision                                                                    
GPIO                       |  0x007c  | General Purpose IOs                                                              
I2C_CSR                    |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD                     |  0x0078  | I2C Read                                                                         
I2C_WR                     |  0x0074  | I2C Write                                                                        
ILA_CSR                    |  0x1f00  | ILA Control and Status                                                           
ILA_DAT                    |  0x1f08  | ILA Capture ram data                                                             
ILA_DAT_P                  |  0x1f04  | ILA Capture ram Pointer                                                          
ILA_TRG_HO                 |  0x1f18  | ILA Trigger Hold Off                                                             
ILA_TRG_LOC                |  0x1f0c  | ILA Trigger Location                                                             
ILA_TRG_MSK                |  0x1f14  | ILA Trigger data Mask                                                            
ILA_TRG_VAL                |  0x1f10  | ILA Trigger data Value                                                           
ITRG_CSR                   |  0x1fd8  | Input triggers control hydrant                                                   
ITRG_CSR_P                 |  0x1fdc  | Input trigger pointer                                                            
JTAG_CSR                   |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0                   |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1                   |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR                    |  0x0064  | JTAG write                                                                       
KAYAK_CONTROL_Kayak        |  0x011c  | Global control                                                                   
KAYAK_STATUS_Kayak         |  0x0100  | Global status                                                                    
KAYAK_TEST_TEMP_Kayak      |  0x0104  | Bus access test register                                                         
RSRC_MSK                   |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_Kayak             |  0x0010  | Resource Mask hydrant                                                            
RSRC_MSK_P                 |  0x00f4  | Resource Mask Hydrant pointer                                                    
RSRC_MSK_P_Kayak           |  0x0014  | Resource Mask Hydrant pointer                                                    
SAIL_CONTROL               |  0x0118  | Global control register                                                          
SAIL_DCV_CTL               |  0x0124  | DCV ADC switch override and cross-segment test                                   
SAIL_PATGEN                |  0x012c  | Pattern Generator memory hydrant                                                 
SAIL_PATGEN_P              |  0x0130  | Address pointer for SAIL_PATGEN                                                  
SAIL_PATGEN_SZ             |  0x0134  | Pattern size in Pattern Generator Pattern Memory                                 
SAIL_STATUS                |  0x0100  | Global status register                                                           
SAIL_SWITCH_CTL            |  0x0120  | ADC input switch control register                                                
SAIL_SWITCH_DEL            |  0x0128  | ADC input switch delay                                                           
SAIL_TEST_TEMP             |  0x0104  | Test register                                                                    
SAIL_TRG_TEST              |  0x011c  | Trigger I/O test register                                                        
SBSLV_REV                  |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_CTL                   |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR                  |  0x00e8  | Remote LFSR Debug Register                                                       
SBUS_LFSRU                 |  0x00ec  | Remote LFSR Upper Debug Register                                                 
SBUS_STAT                  |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG_DIAG                   |  0x0000  | FieldNames: B0, B1, B2, B3                                                       
SEG_LFSR                   |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU                  |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL                  |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU                  |  0x000c  | Segment Status (upper 32-bits)                                                   
SPI_CSR                    |  0x0080  | SPI Control, Config and Status                                                   
SPI_LFSR_Kayak             |  0x0008  | Spi LFSR test register                                                           
SPI_RD                     |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA                 |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR                     |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
STATUS_Kayak               |  0x0000  | Module status register                                                           
STP_CSR                    |  0x0058  | StatusPoller control/status register                                             
STP_INSTR                  |  0x0050  | None                                                                             
STP_INSTR_P                |  0x0054  | None                                                                             
TAGDELAY                   |  0x0004  | Tag and Delay Accum value                                                        
TRG_ARM_SEL_Kayak          |  0x030c  | Arm Trigger Sync Bus Selection                                                   
TRG_EXT_RCV_Kayak          |  0x0304  | Sync Bus External Receiver On                                                    
TRG_INT_RCV_Kayak          |  0x0300  | Sync Bus Internal Receiver On                                                    
TRG_START_SEL_Kayak        |  0x0308  | Start Trigger Sync Bus Selection                                                 
TRG_STOP_SEL_Kayak         |  0x0310  | Stop Trigger Sync Bus Selection                                                  
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/WDSP_DIG/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
