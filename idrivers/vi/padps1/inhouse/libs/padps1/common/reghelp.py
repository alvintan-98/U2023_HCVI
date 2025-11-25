#!/usr/bin/python3
from libs.generic.registry import registry

#################################################################################
registry['help']['reg']['AB_RELAY']='''

    0x004A:    AB_RELAY - Analog Bus Relay Control

        Analog Bus Relay ControlNote:  Setting Board Reset or DUT site power off opens all
        relays

        ------+---------+--------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                
        ------+---------+--------------------------------------------------------------------------------------------
           04 | CALBUS  | 0 - Open Relay                                                                             
              |         | 1 - Close Relay (Connect low side of the CalBus to ground on the PA-DPS1 being calibrated) 
        ------+---------+--------------------------------------------------------------------------------------------
           03 | AB_RLY4 | 0 - Open Relay                                                                             
              |         | 1 - Close Relay (Connecting sub-chan 3 and 4 Sense to Analog Bus line 4)                   
        ------+---------+--------------------------------------------------------------------------------------------
           02 | AB_RLY3 | 0 - Open Relay                                                                             
              |         | 1 - Close Relay (Connecting sub-chan 3 and 4 Force to Analog Bus line 3)                   
        ------+---------+--------------------------------------------------------------------------------------------
           01 | AB_RLY2 | 0 - Open Relay                                                                             
              |         | 1 - Close Relay (Connecting sub-chan 1 and 2 Sense to Analog Bus line 2)                   
        ------+---------+--------------------------------------------------------------------------------------------
           00 | AB_RLY1 | 0 - Open Relay                                                                             
              |         | 1 - Close Relay (Connecting sub-chan 1 and 2 Force to Analog Bus line 1)                   
        ------+---------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ALARM']='''

    0x000A:    ALARM - Alarm bits

        Alarm Bits (Registered)CH(1:8) Plus Error: Depending on mode, this bit indicates
        sourcing excessive current in force voltage mode, or excessive positive voltage inforce
        current mode.CH(1:8) Minus Error: Depending on mode, this bit indicates sinking
        excessive current in force voltage mode, or excessive negative voltage inforce current
        mode

        ------+---------------+--------------
          Bit | Name          | Description  
        ------+---------------+--------------
           15 | CH8_MINUS_ERR | None         
        ------+---------------+--------------
           14 | CH8_PLUS_ERR  | None         
        ------+---------------+--------------
           13 | CH7_MINUS_ERR | None         
        ------+---------------+--------------
           12 | CH7_PLUS_ERR  | None         
        ------+---------------+--------------
           11 | CH6_MINUS_ERR | None         
        ------+---------------+--------------
           10 | CH6_PLUS_ERR  | None         
        ------+---------------+--------------
           09 | CH5_MINUS_ERR | None         
        ------+---------------+--------------
           08 | CH5_PLUS_ERR  | None         
        ------+---------------+--------------
           07 | CH4_MINUS_ERR | None         
        ------+---------------+--------------
           06 | CH4_PLUS_ERR  | None         
        ------+---------------+--------------
           05 | CH3_MINUS_ERR | None         
        ------+---------------+--------------
           04 | CH3_PLUS_ERR  | None         
        ------+---------------+--------------
           03 | CH2_MINUS_ERR | None         
        ------+---------------+--------------
           02 | CH2_PLUS_ERR  | None         
        ------+---------------+--------------
           01 | CH1_MINUS_ERR | None         
        ------+---------------+--------------
           00 | CH1_PLUS_ERR  | None         
        ------+---------------+-------------- 
'''

#################################################################################
registry['help']['reg']['BOARD_CSR']='''

    0x0009:    BOARD_CSR - Board Control and Status

        Board Control and Status Register

        ------+----------------+-----------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                   
        ------+----------------+-----------------------------------------------------------------------------------------------
           15 | BOARD_RESET    | Setting this bit clears all FPGA registers as well as disabling all relay drivers and channel 
              |                | control registers.  This is the power-up state.  Careful!.                                    
              |                | Write value is pulsed.  FPGA PLL_LOCK is returned on read.                                    
        ------+----------------+-----------------------------------------------------------------------------------------------
           14 | CLAMP_FLAG_SET | None                                                                                          
        ------+----------------+-----------------------------------------------------------------------------------------------
           12 | CPU_TRIG_START | Generates a trigger pulse for Parallel Measure to initiate capture of ADC data.  Will be      
              |                | read back as '0'                                                                              
        ------+----------------+-----------------------------------------------------------------------------------------------
           11 | ALARM_CLEAR    | Setting this bit clears the alarm bit register.                                               
              |                | Write value is pulsed. ALARM_ERROR is returned on read.                                       
        ------+----------------+-----------------------------------------------------------------------------------------------
           09 | CLR_TEMP_ERR   | Clears temperature shut down bit. Temperature Flag register must be read to identify          
              |                | channel.                                                                                      
              |                | Write value is pulsed. TEMP_SHUT_DOWN is returned on read.                                    
        ------+----------------+-----------------------------------------------------------------------------------------------
           02 | EXT_RESET_EN   | Setting this bit connects the Tester Reset* line to the Board Reset control.  Careful!        
        ------+----------------+-----------------------------------------------------------------------------------------------
           01 | ALARM_EN       | Setting this bit connects the Tester Reset* line to the Board Reset control.  Careful!        
        ------+----------------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CA_RELAY']='''

    0x004B:    CA_RELAY - CAL Bus Relay Control

        Cal Bus Relay ControlNote:  Setting Board Reset or DUT site power off opens all relays

        ------+-------+---------------------------------------------------------------------------------
          Bit | Name  | Description                                                                     
        ------+-------+---------------------------------------------------------------------------------
        07:00 | CH    | FC_Relay                                                                        
              |       | Control bits - 8:1                                                              
              |       | 0 - Open Relay                                                                  
              |       | 1 - Close Relay (Connects the force output to the boards ForceH cal connection) 
        ------+-------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['COMP']='''

    0x0070-0x0078:    COMP - Channel 1-8 Compensation Control

        Channel 1 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH1_COMP']='''

    0x0070:    CH1_COMP - Channel 1 Compensation Control

        Channel 1 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSR']='''

    0x0060-0x0068:    CSR - Channel 1-8 Control and Status

        Channel 1 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

        ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH1_CSR']='''

    0x0060:    CH1_CSR - Channel 1 Control and Status

        Channel 1 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

        ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['FORCEDAC']='''

    0x0068-0x0070:    FORCEDAC - Channel 1-8 Force DAC

        Channel 1 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH1_FORCEDAC']='''

    0x0068:    CH1_FORCEDAC - Channel 1 Force DAC

        Channel 1 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH2_COMP']='''

    0x0071:    CH2_COMP - Channel 2 Compensation Control

        Channel 2 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH2_CSR']='''

    0x0061:    CH2_CSR - Channel 2 Control and Status

        Channel 2 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

         ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH2_FORCEDAC']='''

    0x0069:    CH2_FORCEDAC - Channel 2 Force DAC

        Channel 2 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH3_COMP']='''

    0x0072:    CH3_COMP - Channel 3 Compensation Control

        Channel 3 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH3_CSR']='''

    0x0062:    CH3_CSR - Channel 3 Control and Status

        Channel 3 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

         ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH3_FORCEDAC']='''

    0x006A:    CH3_FORCEDAC - Channel 3 Force DAC

        Channel 3 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH4_COMP']='''

    0x0073:    CH4_COMP - Channel 4 Compensation Control

        Channel 4 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH4_CSR']='''

    0x0063:    CH4_CSR - Channel 4 Control and Status

        Channel 4 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

         ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['CH4_FORCEDAC']='''

    0x006B:    CH4_FORCEDAC - Channel 4 Force DAC

        Channel 4 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH5_COMP']='''

    0x0074:    CH5_COMP - Channel 5 Compensation Control

        Channel 5 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH5_CSR']='''

    0x0064:    CH5_CSR - Channel 5 Control and Status

        Channel 5 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

        ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH5_FORCEDAC']='''

    0x006C:    CH5_FORCEDAC - Channel 5 Force DAC

        Channel 5 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH6_COMP']='''

    0x0075:    CH6_COMP - Channel 6 Compensation Control

        Channel 6 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH6_CSR']='''

    0x0065:    CH6_CSR - Channel 6 Control and Status

        Channel 6 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

         ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['CH6_FORCEDAC']='''

    0x006D:    CH6_FORCEDAC - Channel 6 Force DAC

        Channel 6 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH7_COMP']='''

    0x0076:    CH7_COMP - Channel 7 Compensation Control

        Channel 7 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH7_CSR']='''

    0x0066:    CH7_CSR - Channel 7 Control and Status

        Channel 7 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

         ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['CH7_FORCEDAC']='''

    0x006E:    CH7_FORCEDAC - Channel 7 Force DAC

        Channel 7 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CH8_COMP']='''

    0x0077:    CH8_COMP - Channel 8 Compensation Control

        Channel 8 Compensation ControlNote:   setting Board Reset or DUT site power off resets
        this reg to 0x0000.  Gate off will not change the reg data,  but  will  disconnect
        comprelays 1-8 and make loop gain 1.

        ------+---------+-----------------------------------------------
          Bit | Name    | Description                                   
        ------+---------+-----------------------------------------------
           12 | DC_TEST | 1 - Compensation DC test mode for diagnostics 
              |         | 0 - Default mode (all other events)           
        ------+---------+-----------------------------------------------
           08 | COMP_16 | 0 - Loop Gain is 1                            
              |         | 1 - Loop Gain is 16                           
        ------+---------+-----------------------------------------------
        07:00 | COMP    | Bits              Loop Gain Constant          
              |         | 0 0 0 0                   x0                  
              |         | 0 0 0 1                   x1                  
              |         | 0 0 1 0                   x2                  
              |         | 0 1 0 0                   x4                  
              |         | 1 0 0 0                   x8                  
        ------+---------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CH8_CSR']='''

    0x0067:    CH8_CSR - Channel 8 Control and Status

        Channel 8 Control and Status RegisterNote:   Setting Board Reset or DUT site power off
        opens all relays.For mi range switching, make before break is implemented in the FPGA.
        Gate off will not change the reg data,

        ------+---------------+------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        06:04 | I_RANGE       | Shared by ForceandMeasure, ( Sub-channel ranging)                                                    
              |               | IR[2:0]    Force I Range   R1_n   R1   R2_n   R3-6_EN   R3-6_A1   R3-6_A0                            
              |               | 0 0 0      Force I 5   uA     1    0      1         1         1         1    
              |               | 0 0 1      Force I 50  uA     1    0      1         1         1         0     
              |               | 0 1 0      Force I 500 uA     1    0      1         1         0         1      
              |               | 0 1 1      Force I 5   mA     1    0      1         1         0         0     
              |               | 1 0 0      Force I 50  mA     1    0      0         0         x         x      
              |               | 1 0 1      Force I 1    A     0    1      1         0         x         x   
              |               | 1 1 0      Force I 2.5 uA     1    0      1         1         1         1     
              |               | 1 1 1          Not Used       1    0      1         1         1         1   
              |               | When the 2.5uA range is selected 0x6 forcing is still performed on the 5uA range however the measure 
              |               | circuit will add an additional gain of two in front of the ADC effectively adding this extra 2.5uA   
              |               | sub-channel current range..                                                                          
        ------+---------------+------------------------------------------------------------------------------------------------------
        03:02 | FV_RANGE      | FV[1:0]   FV_Range       FV_X2_n   FV_8VRG_n   FV_4VRG_n                                        
              |               | 00 -            4V             0          1            0               
              |               | 01 -            8V             0          0            1               
              |               | 10 -         Not Used          1          1            0                    
              |               | 11 -           16V             1          0            1                
              |               | Note: FV_X2_n = 0, FV_8VRG_n=1, FV_4VRG_n=0 when GateOn Ch = 0                                       
        ------+---------------+------------------------------------------------------------------------------------------------------
           01 | FORCE_VOLTAGE | Bit    vmode_n   imode_n                                                                  
              |               | 0 -          1         0                                                           
              |               | 1 -          0         1                                                           
              |               | Note: When GateOn Channel = 0,  vmode_n=0, imode_n=1                                                 
        ------+---------------+------------------------------------------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['CH8_FORCEDAC']='''

    0x006F:    CH8_FORCEDAC - Channel 8 Force DAC

        Channel 8 Force DACNote:   Setting Board Reset or DUT site power off opens all
        relays.For mi range switching, make before break is implemented in the FPGA. Gate off
        will not change the reg data, but will put the board in fv 4vrange MI 5uA range mode

        ------+-------+------------------------------------------------------------
          Bit | Name  | Description                                                
        ------+-------+------------------------------------------------------------
        15:00 | DATA  | Offset Binary Coding                                       
              |       | All zeros = -FS (i.e. -16 V or -FS Current)                
              |       | All ones = +FS (i.e. +16 V or +FS Current)                 
              |       | Note: Reading is from shadow registers, not from the DACs. 
        ------+-------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CLAMPDAC']='''

    0x0080-0x0081:    CLAMPDAC - CH 1-8 Clamp DAC Data and Control

        Channel 1-8 Clamp DAC Data and ControlNote: Setting Board Reset to 1 drives preset
        signal low to load the data in the preset register to the output. Reset takes about
        2.4us (about 80scb_clk cycles) to finish.Two clamp dac registers share the serial clock
        and data lines. There is an internal FIFO with 16 entries. It takes about 1.2us (about
        40 scb_clkcycles) to pipe out one entry

        ------+---------+----------------------------------------------------------------------------------
          Bit | Name    | Description                                                                      
        ------+---------+----------------------------------------------------------------------------------
        15:12 | REG_SEL | 0 0 0 0 - CH1/CH5 NEG Clamp DAC                                                      
              |         | 0 0 0 1 - CH1/CH5 POS Clamp DAC                                                      
              |         | 0 0 1 0 - CH2/CH6 NEG Clamp DAC                                                      
              |         | 0 0 1 1 - CH2/CH6 POS Clamp DAC                                                      
              |         | 0 1 0 0 - CH3/CH7 NEG Clamp DAC                                                      
              |         | 0 1 0 1 - CH3/CH7 POS Clamp DAC                                                      
              |         | 0 1 1 0 - CH4/CH8 NEG Clamp DAC                                                      
              |         | 0 1 1 1 - CH4/CH8 POS Clamp DAC                                                      
              |         | 1 0 0 0 - CH1-4 CTRL 0                                                           
              |         | 1 0 0 1 - CH1-4 CTRL 1                                                           
              |         | 1 0 1 0 - CH1-4 Preset                                                           
              |         | 1 0 1 1 - Reserved                                                               
              |         | 1 1 0 0 - Unused                                                                 
              |         | 1 1 0 1 - Unused                                                                 
              |         | 1 1 1 0 - Unused                                                                 
              |         | 1 1 1 1 - Unused                                                                 
        ------+---------+----------------------------------------------------------------------------------
        11:00 | DATA    | Data Field depends on REG_SEL                                                    
              |         | CH1-4 POS/NEG Clamp data                                                         
              |         | [11:0] - Data                                                                    
              |         | CH1-4 CTRL 0                                                                     
              |         | [11:5] - Unused                                                                  
              |         | [4] - PD : Full device power down (0=Normal, 1=Power down)                       
              |         | [3] - D0 : DOUT Enable (0=disable, 1=Enable)                                     
              |         | [2:1] - R1:0 : Reference select bits (0=Exerternal??, 1=Ext, 2=Int 1V, 3=Int 2V) 
              |         | [0] - IM : Input Mode (0=binary, 1=2's complement)                               
              |         | CH1-4 CTRL 1                                                                     
              |         | [11:8] - Unused                                                                  
              |         | [7] - PGH : Power down DACGH (0=Normal, 1=Power down)                            
              |         | [6] - PEF  : Power down DACEF (0=Normal, 1=Power down)                           
              |         | [5] - PCD  : Power down DACCD (0=Normal, 1=Power down)                           
              |         | [4] - PAB  : Power down DACAB (0=Normal, 1=Power down)                           
              |         | [3] - SGH : Speed DACGH  (0=Slow, 1=Fast)                                        
              |         | [2] - SEF : Speed DACEF   (0=Slow, 1=Fast)                                       
              |         | [1] - SCD : Speed DACCD  (0=Slow, 1=Fast)                                        
              |         | [0] - SAB : Speed DACAB  (0=Slow, 1=Fast)                                        
        ------+---------+---------------------------------------------------------------------------------- 
'''


#################################################################################
registry['help']['reg']['CLAMPDAC_1_4']='''

    0x0080:    CLAMPDAC_1_4 - CH 1-4 Clamp DAC Data and Control

        Channel 1-4 Clamp DAC Data and ControlNote: Setting Board Reset to 1 drives preset
        signal low to load the data in the preset register to the output. Reset takes about
        2.4us (about 80scb_clk cycles) to finish.Two clamp dac registers share the serial clock
        and data lines. There is an internal FIFO with 16 entries. It takes about 1.2us (about
        40 scb_clkcycles) to pipe out one entry

        ------+---------+----------------------------------------------------------------------------------
          Bit | Name    | Description                                                                      
        ------+---------+----------------------------------------------------------------------------------
        15:12 | REG_SEL | 0 0 0 0 - CH1 NEG Clamp DAC                                                      
              |         | 0 0 0 1 - CH1 POS Clamp DAC                                                      
              |         | 0 0 1 0 - CH2 NEG Clamp DAC                                                      
              |         | 0 0 1 1 - CH2 POS Clamp DAC                                                      
              |         | 0 1 0 0 - CH3 NEG Clamp DAC                                                      
              |         | 0 1 0 1 - CH3 POS Clamp DAC                                                      
              |         | 0 1 1 0 - CH4 NEG Clamp DAC                                                      
              |         | 0 1 1 1 - CH4 POS Clamp DAC                                                      
              |         | 1 0 0 0 - CH1-4 CTRL 0                                                           
              |         | 1 0 0 1 - CH1-4 CTRL 1                                                           
              |         | 1 0 1 0 - CH1-4 Preset                                                           
              |         | 1 0 1 1 - Reserved                                                               
              |         | 1 1 0 0 - Unused                                                                 
              |         | 1 1 0 1 - Unused                                                                 
              |         | 1 1 1 0 - Unused                                                                 
              |         | 1 1 1 1 - Unused                                                                 
        ------+---------+----------------------------------------------------------------------------------
        11:00 | DATA    | Data Field depends on REG_SEL                                                    
              |         | CH1-4 POS/NEG Clamp data                                                         
              |         | [11:0] - Data                                                                    
              |         | CH1-4 CTRL 0                                                                     
              |         | [11:5] - Unused                                                                  
              |         | [4] - PD : Full device power down (0=Normal, 1=Power down)                       
              |         | [3] - D0 : DOUT Enable (0=disable, 1=Enable)                                     
              |         | [2:1] - R1:0 : Reference select bits (0=Exerternal??, 1=Ext, 2=Int 1V, 3=Int 2V) 
              |         | [0] - IM : Input Mode (0=binary, 1=2's complement)                               
              |         | CH1-4 CTRL 1                                                                     
              |         | [11:8] - Unused                                                                  
              |         | [7] - PGH : Power down DACGH (0=Normal, 1=Power down)                            
              |         | [6] - PEF  : Power down DACEF (0=Normal, 1=Power down)                           
              |         | [5] - PCD  : Power down DACCD (0=Normal, 1=Power down)                           
              |         | [4] - PAB  : Power down DACAB (0=Normal, 1=Power down)                           
              |         | [3] - SGH : Speed DACGH  (0=Slow, 1=Fast)                                        
              |         | [2] - SEF : Speed DACEF   (0=Slow, 1=Fast)                                       
              |         | [1] - SCD : Speed DACCD  (0=Slow, 1=Fast)                                        
              |         | [0] - SAB : Speed DACAB  (0=Slow, 1=Fast)                                        
        ------+---------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLAMPDAC_5_8']='''

    0x0081:    CLAMPDAC_5_8 - CH 5-8 Clamp DAC Data and Control

        Channel 5-8 Clamp DAC Data and ControlNote: Setting Board Reset to 1 drives preset
        signal low to load the data in the preset register to the output. Reset takes about
        2.4us (about 80scb_clk cycles) to finish.Two clamp dac registers share the serial clock
        and data lines. There is an internal FIFO with 16 entries. It takes about 1.2us (about
        40 scb_clkcycles) to pipe out one entry

        ------+---------+----------------------------------------------------------------------------------
          Bit | Name    | Description                                                                      
        ------+---------+----------------------------------------------------------------------------------
        15:12 | REG_SEL | 0 0 0 0 - CH1 NEG Clamp DAC                                                      
              |         | 0 0 0 1 - CH1 POS Clamp DAC                                                      
              |         | 0 0 1 0 - CH2 NEG Clamp DAC                                                      
              |         | 0 0 1 1 - CH2 POS Clamp DAC                                                      
              |         | 0 1 0 0 - CH3 NEG Clamp DAC                                                      
              |         | 0 1 0 1 - CH3 POS Clamp DAC                                                      
              |         | 0 1 1 0 - CH4 NEG Clamp DAC                                                      
              |         | 0 1 1 1 - CH4 POS Clamp DAC                                                      
              |         | 1 0 0 0 - CH1-4 CTRL 0                                                           
              |         | 1 0 0 1 - CH1-4 CTRL 1                                                           
              |         | 1 0 1 0 - CH1-4 Preset                                                           
              |         | 1 0 1 1 - Reserved                                                               
              |         | 1 1 0 0 - Unused                                                                 
              |         | 1 1 0 1 - Unused                                                                 
              |         | 1 1 1 0 - Unused                                                                 
              |         | 1 1 1 1 - Unused                                                                 
        ------+---------+----------------------------------------------------------------------------------
        11:00 | DATA    | Data Field depends on REG_SEL                                                    
              |         | CH1-4 POS/NEG Clamp data                                                         
              |         | [11:0] - Data                                                                    
              |         | CH1-4 CTRL 0                                                                     
              |         | [11:5] - Unused                                                                  
              |         | [4] - PD : Full device power down (0=Normal, 1=Power down)                       
              |         | [3] - D0 : DOUT Enable (0=disable, 1=Enable)                                     
              |         | [2:1] - R1:0 : Reference select bits (0=Exerternal??, 1=Ext, 2=Int 1V, 3=Int 2V) 
              |         | [0] - IM : Input Mode (0=binary, 1=2's complement)                               
              |         | CH1-4 CTRL 1                                                                     
              |         | [11:8] - Unused                                                                  
              |         | [7] - PGH : Power down DACGH (0=Normal, 1=Power down)                            
              |         | [6] - PEF  : Power down DACEF (0=Normal, 1=Power down)                           
              |         | [5] - PCD  : Power down DACCD (0=Normal, 1=Power down)                           
              |         | [4] - PAB  : Power down DACAB (0=Normal, 1=Power down)                           
              |         | [3] - SGH : Speed DACGH  (0=Slow, 1=Fast)                                        
              |         | [2] - SEF : Speed DACEF   (0=Slow, 1=Fast)                                       
              |         | [1] - SCD : Speed DACCD  (0=Slow, 1=Fast)                                        
              |         | [0] - SAB : Speed DACAB  (0=Slow, 1=Fast)                                        
        ------+---------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIFF_RELAY']='''

    0x004C:    DIFF_RELAY - DiffMode Relay Control

        Diff Mode Relay ControlNote:  Setting Board Reset or DUT site power off opens all relays

        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        07:00 | CH    | Diff Mode                                                                                      
              |       | Control bits - 8:1                                                                             
              |       | 0 - Open Relay (not diff mode)                                                                 
              |       | 1 - Close DIFF Relay (Diff Mode: Additional controls must be set in order to attain this mode) 
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['FO_RELAY']='''

    0x0048:    FO_RELAY - Force Relay Control

        Force Relay Control

        ------+-----------+-----------------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                               
        ------+-----------+-----------------------------------------------------------------------------------------------------------
        07:00 | FORCE_RLY | 0 - Open Relay                                                                                            
              |           | 1 - Close Relay (connects output to the output DUT pin)                                                   
              |           | Note:                                                                                                     
              |           | Setting Board Reset or DUT site power off opens all relays.                                               
              |           | Force Relay reg, Cal HF reg and ABUS relay reg share the same serial clock and data line. There is an     
              |           | internal FIFO for these 3 registers. It takes 4us (about 128 cycles of scb_clk) for the data to appear at 
              |           | the output after writing a register if the FIFO is empty.                                                 
        ------+-----------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['GATEOFF']='''

    0x0053:    GATEOFF - CPU Gate OFF Chan N

        CPU Gate Off Chan N

        ------+---------+------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                
        ------+---------+------------------------------------------------------------------------------------------------------------
           15 | LED_OFF | 0 - Off                                                                                                    
              |         | 1 - FPGA LED_OFF is 'OFF'                                                                                  
        ------+---------+------------------------------------------------------------------------------------------------------------
        07:00 | CH      | Gate Off CH                                                                                                
              |         | Control bits - 8:1                                                                                         
              |         | 0 - Do nothing                                                                                             
              |         | 1 - Gate On Channel [8:1], No Read Modify Writes required to gate on                                       
              |         | Reading from these bits returns the status of whether the channels is gated on (1) or off(0) (not what has 
              |         | been most recently written.)                                                                               
        ------+---------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['GATEON']='''

    0x0052:    GATEON - CPU Gate ON Chan N

        CPU Gate On Chan N

        ------+--------+------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                
        ------+--------+------------------------------------------------------------------------------------------------------------
           15 | LED_ON | 0 - Off                                                                                                    
              |        | 1 - FPGA LED_ON is 'ON'                                                                                    
        ------+--------+------------------------------------------------------------------------------------------------------------
        07:00 | CH     | Gate On CH                                                                                                 
              |        | Control bits - 8:1                                                                                         
              |        | 0 - Do nothing                                                                                             
              |        | 1 - Gate On Channel [8:1], No Read Modify Writes required to gate on                                       
              |        | Reading from these bits returns the status of whether the channels is gated on (1) or off(0) (not what has 
              |        | been most recently written.)                                                                               
        ------+--------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['IDENT']='''

    0x0000:    IDENT - Board ID

        Board ID

        ------+------------+------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                
        ------+------------+------------------------------------------------------------------------------------------------------------
        15:00 | BOARD_TYPE | 16b field representing the board type                                                                      
              |            | Note:  This ID register is not to be confused with the board ID information stored in the NVRAM accessible 
              |            | at address 0x001.                                                                                          
        ------+------------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['IDPROM']='''

    0x0001:    IDPROM - Inventory EEPROM

        Inventory EEPROM

        ------+-------------+------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                    
        ------+-------------+------------------------------------------------------------------------------------------------
        15:08 | FPGA_REV    | 8b field representing the version of the FPGA interface chip. This field is read only.( also   
              |             | used to read back temperature from the Dallas Semi DS1621S )                                   
        ------+-------------+------------------------------------------------------------------------------------------------
           07 | EE_RD_DATA  | The SDA line is connected to this pin. The EE write data bit must be set high i.e. no drive in 
              |             | order to read back on bit 7. The SDA line is pulled up externally                              
        ------+-------------+------------------------------------------------------------------------------------------------
           02 | EE_WRITE_EN | The inverse of this bit connects to WP on the EEPROM, it must be set in order to write to the  
              |             | prom                                                                                           
        ------+-------------+------------------------------------------------------------------------------------------------
           01 | EE_CLOCK    | This is the clock line which connects to SCL                                                   
        ------+-------------+------------------------------------------------------------------------------------------------
           00 | EE_WR_DATA  | This is an open collector output bit wired to the SDA line of the I2C inventory EEPROM         
        ------+-------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['ISHARE_EXTERNAL']='''

    0x0051:    ISHARE_EXTERNAL - External Ishare Control

        External Ishare ControlNote:  Setting Board Reset or DUT site power off opens all relays

        ------+------------+------------------------------------------------
          Bit | Name       | Description                                    
        ------+------------+------------------------------------------------
        15:12 | MST_OUT_EN | Master Out En                                  
              |            | Control bits - 4:1                             
              |            | 0 - Open Relay                                 
              |            | 1 - Connect Channel 1 to Ishare_bus[4:1]       
        ------+------------+------------------------------------------------
        11:08 | MST_IN_EN  | Master IN En                                   
              |            | Control bits - 4:1                             
              |            | 0 - Open Relay                                 
              |            | 1 - Selects Ishare_bus[4:1] as external master 
        ------+------------+------------------------------------------------
        07:00 | M_EXT_SLV  | M_ext_s                                        
              |            | Control bits - 8:1                             
              |            | 0 - Open Relay                                 
              |            | 1 - External Master : Chan[8:1] Slave          
        ------+------------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['ISHARE_INTERNAL']='''

    0x0050:    ISHARE_INTERNAL - Internal Ishare Control

        Internal Ishare ControlNote:  Setting Board Reset or DUT site power off opens all relays

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
           15 | M7_S8 | 0 - Open Relay                    
              |       | 1 - Chan7 (Master), Chan8 (Slave) 
        ------+-------+-----------------------------------
           13 | M3_S4 | 0 - Open Relay                    
              |       | 1 - Chan3 (Master), Chan4 (Slave) 
        ------+-------+-----------------------------------
           11 | M5_S8 | 0 - Open Relay                    
              |       | 1 - Chan5 (Master), Chan8 (Slave) 
        ------+-------+-----------------------------------
           10 | M5_S7 | 0 - Open Relay                    
              |       | 1 - Chan5 (Master), Chan7 (Slave) 
        ------+-------+-----------------------------------
           09 | M5_S6 | 0 - Open Relay                    
              |       | 1 - Chan5 (Master), Chan6 (Slave) 
        ------+-------+-----------------------------------
           07 | M1_S8 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan8 (Slave) 
        ------+-------+-----------------------------------
           06 | M1_S7 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan7 (Slave) 
        ------+-------+-----------------------------------
           05 | M1_S6 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan6 (Slave) 
        ------+-------+-----------------------------------
           04 | M1_S5 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan5 (Slave) 
        ------+-------+-----------------------------------
           03 | M1_S4 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan4 (Slave) 
        ------+-------+-----------------------------------
           02 | M1_S3 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan3 (Slave) 
        ------+-------+-----------------------------------
           01 | M1_S2 | 0 - Open Relay                    
              |       | 1 - Chan1 (Master), Chan2 (Slave) 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['MELTDOWN']='''

    0x000F:    MELTDOWN - Temp Flags

        Temp Flag

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        07:00 | TFLAG | Tflag                                                                                                      
              |       | Control bits - 8:1                                                                                         
              |       | Latched bit is set if a channel shuts down due to temperature. Bit 9 of the CSR register is used to clear  
              |       | the latched bit.  Note: These bits are also set if the DUT Site Power is turned off, therefore they should 
              |       | be cleared after DUT Site power is turned on.  Software can read a bit in the Board CSR of the SBA to      
              |       | determine if DUT Site Power is turned off                                                                  
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['P20V_POS_RAIL_EN']='''

    0x004D:    P20V_POS_RAIL_EN - 20V POS Rail Enable (formerly CBIT)

        20V POS Rail EnableNote: Setting Board Reset or DUT site power off opens all relays.
        Reset takes about 3us (96 scb_clk cycles). The relay drivers are turned off  atpower up.
        It takes about 0.6us (20 scb_clk cycles) for a reg content to appear at the outputs
        after writing it.

        ------+-------+---------------------------------------------------
          Bit | Name  | Description                                       
        ------+-------+---------------------------------------------------
        07:00 | CH    | 20V_CH                                            
              |       | Control bits - 8:1                                
              |       | 0 - Open Relay                                    
              |       | 1 - Close 20V Mode Relay                          
              |       | Note: Register bits are inverted prior to output. 
        ------+-------+--------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_ADC_CSR']='''

    0x00B2:    PAR_ADC_CSR - Parallel Measure  ADC CSR

        ADC Control

        ------+----------+-------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                     
        ------+----------+-------------------------------------------------------------------------------------------------
        14:12 | ADC_SM   | Encoded State of FSM in pmeas_capt.v  (Debug only)                                              
              |          | PM_IDLE                                                                                         
              |          | PM_CNVR                                                                                         
              |          | PM_EOC                                                                                          
              |          | PM_CNVF                                                                                         
              |          | PM_GETD                                                                                         
              |          | PM_WAIT500                                                                                      
              |          | PM_BR                                                                                           
              |          | PM_DONE                                                                                         
        ------+----------+-------------------------------------------------------------------------------------------------
           09 | ST_MBUSY | Measure is in progress                                                                          
        ------+----------+-------------------------------------------------------------------------------------------------
           07 | STRT     | SW trigger of the measurement                                                                   
              |          | 1 - Starts ADC Measurements                                                                     
              |          | 0 - Stops ADC Measurements                                                                      
        ------+----------+-------------------------------------------------------------------------------------------------
           06 | ET_WE    |                                                                                                 
        ------+----------+-------------------------------------------------------------------------------------------------
           05 | ET       | Uses SyncBus triggers to start ADC measurement                                                  
              |          | (UNUSED in PA-DPS1)                                                                             
        ------+----------+-------------------------------------------------------------------------------------------------
           04 | WEADCCR  | Write enable for ADC Configuration                                                              
              |          | Allow >500ns after configuration before enabling ADC Measurements (STRT).                       
        ------+----------+-------------------------------------------------------------------------------------------------
        03:00 | ADCCR    | ADC MAX11046 control register (write only). Don't use the values different from 0x4 (2's-comp), 
              |          | since the FPGA state machine interaction with the ADC will be unpredictable.                    
        ------+----------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_CSR']='''

    0x0110-0x0118:    PAR_CSR - Parallel Measure CSR CH1-CH8

        This register is used in conjunction with the PAR_NUM_SAMPLES_{N} and PAR_SKIP_{N} to
        define exactly what this channel's acquisition willcapture.Note:   When PAR_CSR_n[7] ==
        0 (current), the range select [6:4] is driven by CHn_CSR register [6:4] (FORCE_I_RANGE).
        When PAR_CSR_n[7] == 1(Voltage),  range bits [6:4]  are driven by this register.

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_1']='''

    0x0110:    PAR_CSR_1 - Parallel Measure CSR CH1

        This register is used in conjunction with the PAR_NUM_SAMPLES_{N} and PAR_SKIP_{N} to
        define exactly what this channel's acquisition willcapture.Note:   When PAR_CSR_n[7] ==
        0 (current), the range select [6:4] is driven by CHn_CSR register [6:4] (FORCE_I_RANGE).
        When PAR_CSR_n[7] == 1(Voltage),  range bits [6:4]  are driven by this register.

       ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_2']='''

    0x0111:    PAR_CSR_2 - Parallel Measure CSR CH2

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_3']='''

    0x0112:    PAR_CSR_3 - Parallel Measure CSR CH3

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_4']='''

    0x0113:    PAR_CSR_4 - Parallel Measure CSR CH4

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_5']='''

    0x0114:    PAR_CSR_5 - Parallel Measure CSR CH5

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_6']='''

    0x0115:    PAR_CSR_6 - Parallel Measure CSR CH6

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_CSR_7']='''

    0x0116:    PAR_CSR_7 - Parallel Measure CSR CH7

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['PAR_CSR_8']='''

    0x0117:    PAR_CSR_8 - Parallel Measure CSR CH8

        See register description in PAR_CSR_1

        ------+-------------+------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                          
        ------+-------------+------------------------------------------------------------------------------------------------------
           15 | MEAS_CLR    | -- Writing a 1 to this bit will abort any measurements underway and flushes out the result FIFO.     
              |             | -- Reading back a value of 1 indicates that the measure FIFO has overflowed.                         
        ------+-------------+------------------------------------------------------------------------------------------------------
        14:12 | CAP_STATE   | Meaning of read back values.                                                                         
              |             | -  0   Idle                                                                                          
              |             | -  1  MODE1  -- Armed waiting for board level CPU Start Trigger  (can occur when CAP_MODE ==1)       
              |             | -  2  MODE2  -- Armed waiting for first Sync Trigger  (can occur when CAP_MODE ==2 or 3)             
              |             | -  3  MODE3  -- Capture underway but currently blocked waiting for Sync Step Trigger. (CAP_MODE ==3) 
              |             | -  4  ERROR  -- Capture Error                                                                        
              |             | -  5  Reserved                                                                                       
              |             | -  6  CAPTURE [Underway]  ( can occur when using any CAP_MODE)                                       
              |             | -  7  DONE and FIFO needs emptying  (once FIFO has been emptied returns to "IDLE"                    
              |             | Writing a value of:                                                                                  
              |             | -  0  No impact                                                                                      
              |             | -  1  MODE1:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  2  MODE2:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  3  MODE3:      Artificially generate the trigger the state machine is waiting for   [debug hook]  
              |             | -  4  reserved                                                                                       
              |             | -  5  reserved                                                                                       
              |             | -  6  CAPTURE:   Start the measurement                                                               
              |             | If (CAP_MODE == 0 ) starts CAPTURING right away.                                                     
              |             | if (CAP_MODE ==1)  goes to the MODE1 State waiting for CPU trigger                                   
              |             | if (CAP_MODE == 2 ) goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | if (CAP_MODE==3)    goes to the MODE2 State waiting for 1st Sync trigger                             
              |             | -  7  TERMINATE:  Artificially end the capture  but do not clean out the Result FIFO  [debug hook]   
        ------+-------------+------------------------------------------------------------------------------------------------------
           11 | CAP_MODE_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        10:09 | CAP_MODE    | - 0 Mode0 Normal mode capture.  (Also see CAP_STATE field)                                           
              |             | - 1 Mode1  CPU Trigger Start on Bit [9] of BOARD_CS register                                         
              |             | - 2 Mode2  Sync Trigger Start of defined acquisition                                                 
              |             | - 3 Mode3  Sync Trigger Step capture one point per trigger                                           
        ------+-------------+------------------------------------------------------------------------------------------------------
           08 | MRANGE_WE   |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        07:04 | MRANGE      | Current : Note: When bit 7 ==0,   bits[6:4] driven by value on CHn_CSR[6:4]                          
              |             | -  0000      5  uA    (PG_A[1:0 = 0x1)  x2                                                          
              |             | -  0001     50  uA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0010    500  uA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0011      5  mA    (PG_A[1:0 = 0x1)  x2                                                           
              |             | -  0100     50  mA    (PG_A[1:0 = 0x1)  x2                                                            
              |             | -  0101      1   A    (PG_A[1:0 = 0x2)  x4                                                         
              |             | -  0110    2.5  uA    (PG_A[1:0 = 0x2)  x4                                                            
              |             | -  0111    Unused     (PG_A[1:0 = 0x1)  x2                                                             
              |             | Voltage                                                                                              
              |             | -  1000    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1001    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1010    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1011    Unused     (PG_A[1:0 = 0x0)  x1                                                             
              |             | -  1100    16V  Measure Range   (PG_A[1:0 = 0x0)  x1                                                   
              |             | -  1101     8V  Measure Range   (PG_A[1:0 = 0x1)  x2                                                  
              |             | -  1110     4V  Measure Range   (PG_A[1:0 = 0x2)  x4                                                  
              |             | -  1111     2V  Measure Range   (PG_A[1:0 = 0x3)  x8                                                  
        ------+-------------+------------------------------------------------------------------------------------------------------
           03 | SYNC_SEL_WE |                                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------------
        02:00 | SYNC_SEL    | -  0   Sync_trig_1                                                                                   
              |             | -  1   Sync_trig_2                                                                                   
              |             | -  2   Sync_trig_3                                                                                   
              |             | -  3   Sync_trig_4                                                                                   
              |             | -  4   Sync_trig_5                                                                                   
              |             | -  5   Sync_trig_6                                                                                   
              |             | -  6   Sync_trig_7                                                                                   
              |             | -  7   Sync_trig_8                                                                                   
        ------+-------------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG']='''

    0x0120-0x0128:    PAR_FIFO_MTAG - Parallel Measure FIFO_MTAG CH1-CH8

        This register can be used to read the result FIFO's measure tag describing what the
        corresponding PAR_FIFO_RESULT_{N} value represents.Reading this register will not pop
        anything out of the FIFO. Reading the PAR_FIFO_RESULT_{N} register will both the pop ADC
        result out as itsreturned value and advance this PAR_FIFO_MTAG_{N} register so it will
        describe next sample (if any)  If the FIFO is empty this register willreturn its last
        mtag value.  (This permits the software driver even after the FIFO has been drained to
        know determine the range, and

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_1']='''

    0x0120:    PAR_FIFO_MTAG_1 - Parallel Measure FIFO_MTAG CH1

        This register can be used to read the result FIFO's measure tag describing what the
        corresponding PAR_FIFO_RESULT_{N} value represents.Reading this register will not pop
        anything out of the FIFO. Reading the PAR_FIFO_RESULT_{N} register will both the pop ADC
        result out as itsreturned value and advance this PAR_FIFO_MTAG_{N} register so it will
        describe next sample (if any)  If the FIFO is empty this register willreturn its last
        mtag value.  (This permits the software driver even after the FIFO has been drained to
        know determine the range, and

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_2']='''

    0x0121:    PAR_FIFO_MTAG_2 - Parallel Measure FIFO_MTAG CH2

        See description in PAR_FIFO_MTAG_1.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_3']='''

    0x0122:    PAR_FIFO_MTAG_3 - Parallel Measure FIFO_MTAG CH3

        See description in PAR_FIFO_MTAG_1.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+--------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_4']='''

    0x0123:    PAR_FIFO_MTAG_4 - Parallel Measure FIFO_MTAG CH4

        See description in PAR_FIFO_MTAG_1.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+--------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_5']='''

    0x0124:    PAR_FIFO_MTAG_5 - Parallel Measure FIFO_MTAG CH5

        See description in PAR_FIFO_MTAG_1.

       ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_6']='''

    0x0125:    PAR_FIFO_MTAG_6 - Parallel Measure FIFO_MTAG CH6

        See description in PAR_FIFO_MTAG_1.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+--------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_7']='''

    0x0126:    PAR_FIFO_MTAG_7 - Parallel Measure FIFO_MTAG CH7

        See description in PAR_FIFO_MTAG_1.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+--------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_MTAG_8']='''

    0x0127:    PAR_FIFO_MTAG_8 - Parallel Measure FIFO_MTAG CH8

        See description in PAR_FIFO_MTAG_1.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           07 | FIRST  | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
           06 | SYNC   | Triggered this sample was the direct result of a sync trigger step 
              |        | Control bits - or start                                            
        ------+--------+--------------------------------------------------------------------
           05 | LAST   | Point of a capture                                                 
        ------+--------+--------------------------------------------------------------------
        03:00 | MRANGE | -  0    5 uA                                                      
              |        | -  1   50 uA                                                       
              |        | -  2  500 uA                                                        
              |        | -  3    5 mA                                                      
              |        | -  4   50 mA                                                        
              |        | -  5    1  A                                                       
              |        | -  6  2.5 uA                                                       
              |        | -  7              Reserved                                                      
              |        | -  8              Reserved                                                      
              |        | -  9              Reserved                                                      
              |        | -  A              Reserved                                                      
              |        | -  B              Reserved                                                      
              |        | -  C   16 V Range                                                    
              |        | -  D    8 V Range                                                   
              |        | -  E    4 V Range                                                   
              |        | -  F    2 V Range                                                   
        ------+--------+--------------------------------------------------------------------  
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT']='''

    0x0128-0x0130:    PAR_FIFO_RESULT - Parallel Measure FIFO_RESULT CH1-CH8

        Reading this register pops a captured ADC value out of this channel's Result FIFO.  If
        the FIFO is empty 0xDEAF is returned.  What this ADCvalue actually represents can be
        determined by the PAR_FIFO_MTAG_{N} register. As the software driver often knows from
        context exactly what theADC values represent it is not at all required to read the
        PAR_FIFO_MTAG_{N}.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_1']='''

    0x0128:    PAR_FIFO_RESULT_1 - Parallel Measure FIFO_RESULT CH1

        Reading this register pops a captured ADC value out of this channel's Result FIFO.  If
        the FIFO is empty 0xDEAF is returned.  What this ADCvalue actually represents can be
        determined by the PAR_FIFO_MTAG_{N} register. As the software driver often knows from
        context exactly what theADC values represent it is not at all required to read the
        PAR_FIFO_MTAG_{N}.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_2']='''

    0x0129:    PAR_FIFO_RESULT_2 - Parallel Measure FIFO_RESULT CH2

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_3']='''

    0x001A:    PAR_FIFO_RESULT_3 - Parallel Measure FIFO_RESULT CH3

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_4']='''

    0x012B:    PAR_FIFO_RESULT_4 - Parallel Measure FIFO_RESULT CH4

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_5']='''

    0x012C:    PAR_FIFO_RESULT_5 - Parallel Measure FIFO_RESULT CH5

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_6']='''

    0x012D:    PAR_FIFO_RESULT_6 - Parallel Measure FIFO_RESULT CH6

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_7']='''

    0x012E:    PAR_FIFO_RESULT_7 - Parallel Measure FIFO_RESULT CH7

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_RESULT_8']='''

    0x012F:    PAR_FIFO_RESULT_8 - Parallel Measure FIFO_RESULT CH8

        See description in PAR_FIFO_RESULT_1.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | ADC   | 2's complement value 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES']='''

    0x0118-0x0120:    PAR_FIFO_SAMPLES - Parallel Measure FIFO_SAMPLES CH1-CH8

        This value is incremented every time the ADC finishes converting and a value is written
        into the measure FIFO.  This value is decremented everytime a value is popped out of
        theThe FIFO and this counter can be cleared by writing a bit 15 of the PAR_CSR_{N}
        register.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_1']='''

    0x0118:    PAR_FIFO_SAMPLES_1 - Parallel Measure FIFO_SAMPLES CH1

        This value is incremented every time the ADC finishes converting and a value is written
        into the measure FIFO.  This value is decremented everytime a value is popped out of
        theThe FIFO and this counter can be cleared by writing a bit 15 of the PAR_CSR_{N}
        register.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_2']='''

    0x0119:    PAR_FIFO_SAMPLES_2 - Parallel Measure FIFO_SAMPLES CH2

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_3']='''

    0x011A:    PAR_FIFO_SAMPLES_3 - Parallel Measure FIFO_SAMPLES CH3

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_4']='''

    0x011B:    PAR_FIFO_SAMPLES_4 - Parallel Measure FIFO_SAMPLES CH4

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_5']='''

    0x011C:    PAR_FIFO_SAMPLES_5 - Parallel Measure FIFO_SAMPLES CH5

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_6']='''

    0x011D:    PAR_FIFO_SAMPLES_6 - Parallel Measure FIFO_SAMPLES CH6

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_7']='''

    0x011E:    PAR_FIFO_SAMPLES_7 - Parallel Measure FIFO_SAMPLES CH7

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_FIFO_SAMPLES_8']='''

    0x011F:    PAR_FIFO_SAMPLES_8 - Parallel Measure FIFO_SAMPLES CH8

        See description in PAR_FIFO_SAMPLES_1.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        11:00 | COUNT | Number of Results in channel'sParMeas FIFO 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES']='''

    0x0100-0x0108:    PAR_NUM_SAMPLES - Parallel Measure Number of Samples to capture on CH1-CH8

        Number of averages. Value in this register is loaded into a 16 bit counter which
        decrements until zero. The register itself is not decrementedand the value loaded will
        always be read back. Caveat: A value of 0 or 1 will make one measurement. A value of 2
        will make 2 measurements.  Asthe capture FIFO is currently only 4kS in length averaging
        (which means capturing) more than 4096 points will overflow the result FIFO.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_1']='''

    0x0100:    PAR_NUM_SAMPLES_1 - Parallel Measure Number of Samples to capture on CH1

        Number of averages. Value in this register is loaded into a 16 bit counter which
        decrements until zero. The register itself is not decrementedand the value loaded will
        always be read back. Caveat: A value of 0 or 1 will make one measurement. A value of 2
        will make 2 measurements.  Asthe capture FIFO is currently only 4kS in length averaging
        (which means capturing) more than 4096 points will overflow the result FIFO.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_2']='''

    0x0101:    PAR_NUM_SAMPLES_2 - Parallel Measure Number of Samples to capture on CH2

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_3']='''

    0x0102:    PAR_NUM_SAMPLES_3 - Parallel Measure Number of Samples to capture on CH3

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_4']='''

    0x0103:    PAR_NUM_SAMPLES_4 - Parallel Measure Number of Samples to capture on CH4

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_5']='''

    0x0104:    PAR_NUM_SAMPLES_5 - Parallel Measure Number of Samples to capture on CH5

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_6']='''

    0x0105:    PAR_NUM_SAMPLES_6 - Parallel Measure Number of Samples to capture on CH6

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_7']='''

    0x0106:    PAR_NUM_SAMPLES_7 - Parallel Measure Number of Samples to capture on CH7

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_NUM_SAMPLES_8']='''

    0x0107:    PAR_NUM_SAMPLES_8 - Parallel Measure Number of Samples to capture on CH8

        See description in PAR_NUM_SAMPLES_1.

        ------+---------+------------------------------
          Bit | Name    | Description                  
        ------+---------+------------------------------
        15:00 | SAMPLES | Number of Samples to capture 
        ------+---------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP']='''

    0x0108-0x0110:    PAR_SKIP - Parallel Measure  Skip CH1-CH8

        This register effectively lowers the sampling rate by skipping this number of points
        after every stored sample.Rate = ADC_SRate/(SKIP_COUNT+1) -- Where ADC_SRateset by
        HVVIX_PVSRATE reg.Assuming a ADC sample rate of 4us this register would allow for
        impractically slow sampling rates (250ms per point.)

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_1']='''

    0x0108:    PAR_SKIP_1 - Parallel Measure  Skip CH1

        This register effectively lowers the sampling rate by skipping this number of points
        after every stored sample.Rate = ADC_SRate/(SKIP_COUNT+1) -- Where ADC_SRateset by
        HVVIX_PVSRATE reg.Assuming a ADC sample rate of 4us this register would allow for
        impractically slow sampling rates (250ms per point.)

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_2']='''

    0x0109:    PAR_SKIP_2 - Parallel Measure Skip CH2

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_3']='''

    0x010A:    PAR_SKIP_3 - Parallel Measure Skip CH3

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_4']='''

    0x010B:    PAR_SKIP_4 - Parallel Measure Skip CH4

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_5']='''

    0x010C:    PAR_SKIP_5 - Parallel Measure Skip CH5

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_6']='''

    0x010D:    PAR_SKIP_6 - Parallel Measure Skip CH6

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_7']='''

    0x010E:    PAR_SKIP_7 - Parallel Measure Skip CH7

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SKIP_8']='''

    0x010F:    PAR_SKIP_8 - Parallel Measure Skip CH8

        See register description in PAR_SKIP_1

        ------+-------+---------------------------------------------------------------
          Bit | Name  | Description                                                   
        ------+-------+---------------------------------------------------------------
        15:00 | COUNT | Number of ADC cycles to skip after storing data into the FIFO 
        ------+-------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAR_SRATE']='''

    0x00B1:    PAR_SRATE - Parallel Measure (PM) sample rate


        ------+-------+----------------------------------------------------------------------------
          Bit | Name  | Description                                                                
        ------+-------+----------------------------------------------------------------------------
        15:00 | SR    | PM (Parallel Measurement) sample rate. Defaults to 4us in 160ns increments 
        ------+-------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SE_RELAY']='''

    0x0049:    SE_RELAY - Sense Relay Control

        Sense Relay ControlNote:  Setting Board Reset or DUT site power off opens all relays

        ------+-----------+--------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                
        ------+-----------+--------------------------------------------------------------------------------------------
           15 | GS_TO_GND | When set, connects all 8 channels locally to ground instead of the DUT site. Note Sense of 
              |           | this bit!                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------
        07:00 | SENSE_RLY | 0 - Open Relay                                                                             
              |           | 1 - Close Relay (connecting the sense input to the sense input DUT pin)                    
        ------+-----------+-------------------------------------------------------------------------------------------- 
'''
#################################################################################
registry['nohelp']['regs']='''
Name               |  Address | Description                                         
-------------------+ ---------+-----------------------------------------------------
AB_RELAY           |  0x004a  | Analog Bus Relay Control                            
ALARM              |  0x000a  | Alarm bits                                          
BOARD_CSR          |  0x0009  | Board Control and Status                            
CA_RELAY           |  0x004b  | CAL Bus Relay Control                               
CH1_COMP           |  0x0070  | Channel 1 Compensation Control                      
CH1_CSR            |  0x0060  | Channel 1 Control and Status                        
CH1_FORCEDAC       |  0x0068  | Channel 1 Force DAC                                 
CH2_COMP           |  0x0071  | Channel 2 Compensation Control                      
CH2_CSR            |  0x0061  | Channel 2 Control and Status                        
CH2_FORCEDAC       |  0x0069  | Channel 2 Force DAC                                 
CH3_COMP           |  0x0072  | Channel 3 Compensation Control                      
CH3_CSR            |  0x0062  | Channel 3 Control and Status                        
CH3_FORCEDAC       |  0x006a  | Channel 3 Force DAC                                 
CH4_COMP           |  0x0073  | Channel 4 Compensation Control                      
CH4_CSR            |  0x0063  | Channel 4 Control and Status                        
CH4_FORCEDAC       |  0x006b  | Channel 4 Force DAC                                 
CH5_COMP           |  0x0074  | Channel 5 Compensation Control                      
CH5_CSR            |  0x0064  | Channel 5 Control and Status                        
CH5_FORCEDAC       |  0x006c  | Channel 5 Force DAC                                 
CH6_COMP           |  0x0075  | Channel 6 Compensation Control                      
CH6_CSR            |  0x0065  | Channel 6 Control and Status                        
CH6_FORCEDAC       |  0x006d  | Channel 6 Force DAC                                 
CH7_COMP           |  0x0076  | Channel 7 Compensation Control                      
CH7_CSR            |  0x0066  | Channel 7 Control and Status                        
CH7_FORCEDAC       |  0x006e  | Channel 7 Force DAC                                 
CH8_COMP           |  0x0077  | Channel 8 Compensation Control                      
CH8_CSR            |  0x0067  | Channel 8 Control and Status                        
CH8_FORCEDAC       |  0x006f  | Channel 8 Force DAC                                 
CLAMPDAC_1_4       |  0x0080  | CH 1-4 Clamp DAC Data and Control                   
CLAMPDAC_5_8       |  0x0081  | CH 5-8 Clamp DAC Data and Control                   
DIFF_RELAY         |  0x004c  | DiffMode Relay Control                              
FO_RELAY           |  0x0048  | Force Relay Control                                 
GATEOFF            |  0x0053  | CPU Gate OFF Chan N                                 
GATEON             |  0x0052  | CPU Gate ON Chan N                                  
IDENT              |  0x0000  | Board ID                                            
IDPROM             |  0x0001  | Inventory EEPROM                                    
ISHARE_EXTERNAL    |  0x0051  | External Ishare Control                             
ISHARE_INTERNAL    |  0x0050  | Internal Ishare Control                             
MELTDOWN           |  0x000f  | Temp Flags                                          
P20V_POS_RAIL_EN   |  0x004d  | 20V POS Rail Enable (formerly CBIT)                 
PAR_ADC_CSR        |  0x00b2  | Parallel Measure  ADC CSR                           
PAR_CSR_1          |  0x0110  | Parallel Measure CSR CH1                            
PAR_CSR_2          |  0x0111  | Parallel Measure CSR CH2                            
PAR_CSR_3          |  0x0112  | Parallel Measure CSR CH3                            
PAR_CSR_4          |  0x0113  | Parallel Measure CSR CH4                            
PAR_CSR_5          |  0x0114  | Parallel Measure CSR CH5                            
PAR_CSR_6          |  0x0115  | Parallel Measure CSR CH6                            
PAR_CSR_7          |  0x0116  | Parallel Measure CSR CH7                            
PAR_CSR_8          |  0x0117  | Parallel Measure CSR CH8                            
PAR_FIFO_MTAG_1    |  0x0120  | Parallel Measure FIFO_MTAG CH1                      
PAR_FIFO_MTAG_2    |  0x0121  | Parallel Measure FIFO_MTAG CH2                      
PAR_FIFO_MTAG_3    |  0x0122  | Parallel Measure FIFO_MTAG CH3                      
PAR_FIFO_MTAG_4    |  0x0123  | Parallel Measure FIFO_MTAG CH4                      
PAR_FIFO_MTAG_5    |  0x0124  | Parallel Measure FIFO_MTAG CH5                      
PAR_FIFO_MTAG_6    |  0x0125  | Parallel Measure FIFO_MTAG CH6                      
PAR_FIFO_MTAG_7    |  0x0126  | Parallel Measure FIFO_MTAG CH7                      
PAR_FIFO_MTAG_8    |  0x0127  | Parallel Measure FIFO_MTAG CH8                      
PAR_FIFO_RESULT_1  |  0x0128  | Parallel Measure FIFO_RESULT CH1                    
PAR_FIFO_RESULT_2  |  0x0129  | Parallel Measure FIFO_RESULT CH2                    
PAR_FIFO_RESULT_3  |  0x001a  | Parallel Measure FIFO_RESULT CH3                    
PAR_FIFO_RESULT_4  |  0x012b  | Parallel Measure FIFO_RESULT CH4                    
PAR_FIFO_RESULT_5  |  0x012c  | Parallel Measure FIFO_RESULT CH5                    
PAR_FIFO_RESULT_6  |  0x012d  | Parallel Measure FIFO_RESULT CH6                    
PAR_FIFO_RESULT_7  |  0x012e  | Parallel Measure FIFO_RESULT CH7                    
PAR_FIFO_RESULT_8  |  0x012f  | Parallel Measure FIFO_RESULT CH8                    
PAR_FIFO_SAMPLES_1 |  0x0118  | Parallel Measure FIFO_SAMPLES CH1                   
PAR_FIFO_SAMPLES_2 |  0x0119  | Parallel Measure FIFO_SAMPLES CH2                   
PAR_FIFO_SAMPLES_3 |  0x011a  | Parallel Measure FIFO_SAMPLES CH3                   
PAR_FIFO_SAMPLES_4 |  0x011b  | Parallel Measure FIFO_SAMPLES CH4                   
PAR_FIFO_SAMPLES_5 |  0x011c  | Parallel Measure FIFO_SAMPLES CH5                   
PAR_FIFO_SAMPLES_6 |  0x011d  | Parallel Measure FIFO_SAMPLES CH6                   
PAR_FIFO_SAMPLES_7 |  0x011e  | Parallel Measure FIFO_SAMPLES CH7                   
PAR_FIFO_SAMPLES_8 |  0x011f  | Parallel Measure FIFO_SAMPLES CH8                   
PAR_NUM_SAMPLES_1  |  0x0100  | Parallel Measure Number of Samples to capture on CH1
PAR_NUM_SAMPLES_2  |  0x0101  | Parallel Measure Number of Samples to capture on CH2
PAR_NUM_SAMPLES_3  |  0x0102  | Parallel Measure Number of Samples to capture on CH3
PAR_NUM_SAMPLES_4  |  0x0103  | Parallel Measure Number of Samples to capture on CH4
PAR_NUM_SAMPLES_5  |  0x0104  | Parallel Measure Number of Samples to capture on CH5
PAR_NUM_SAMPLES_6  |  0x0105  | Parallel Measure Number of Samples to capture on CH6
PAR_NUM_SAMPLES_7  |  0x0106  | Parallel Measure Number of Samples to capture on CH7
PAR_NUM_SAMPLES_8  |  0x0107  | Parallel Measure Number of Samples to capture on CH8
PAR_SKIP_1         |  0x0108  | Parallel Measure  Skip CH1                          
PAR_SKIP_2         |  0x0109  | Parallel Measure Skip CH2                           
PAR_SKIP_3         |  0x010a  | Parallel Measure Skip CH3                           
PAR_SKIP_4         |  0x010b  | Parallel Measure Skip CH4                           
PAR_SKIP_5         |  0x010c  | Parallel Measure Skip CH5                           
PAR_SKIP_6         |  0x010d  | Parallel Measure Skip CH6                           
PAR_SKIP_7         |  0x010e  | Parallel Measure Skip CH7                           
PAR_SKIP_8         |  0x010f  | Parallel Measure Skip CH8                           
PAR_SRATE          |  0x00b1  | Parallel Measure (PM) sample rate                   
SE_RELAY           |  0x0049  | Sense Relay Control                                 
'''


#################################################################################
registry['help']['regs']='''
Name               |  Address    | Description                                         
-------------------+ ----------- +-----------------------------------------------------
AB_RELAY           |  0x004a (1) | Analog Bus Relay Control                            
ALARM              |  0x000a (1) | Alarm bits                                          
BOARD_CSR          |  0x0009 (1) | Board Control and Status                            
CA_RELAY           |  0x004b (1) | CAL Bus Relay Control     

CLAMPDAC           |  0x0080 (2) | Clamp DAC Data and Control Pseudo Register
CLAMPDAC_1_4       |  0x0080 (1) | CH 1-4 Clamp DAC Data and Control                   
CLAMPDAC_5_8       |  0x0081 (1) | CH 5-8 Clamp DAC Data and Control
     
COMP               |  0x0070 (8) | Compensation Control Pseudo Register
CH1_COMP           |  0x0070 (1) | Channel 1 Compensation Control
CH2_COMP           |  0x0071 (1) | Channel 2 Compensation Control
CH3_COMP           |  0x0072 (1) | Channel 3 Compensation Control
CH4_COMP           |  0x0073 (1) | Channel 4 Compensation Control
CH5_COMP           |  0x0074 (1) | Channel 5 Compensation Control
CH6_COMP           |  0x0075 (1) | Channel 6 Compensation Control
CH7_COMP           |  0x0076 (1) | Channel 7 Compensation Control
CH8_COMP           |  0x0077 (1) | Channel 8 Compensation Control

CSR                |  0x0060 (8) | Control and Status Pseudo Register
CH1_CSR            |  0x0060 (1) | Channel 1 Control and Status 
CH2_CSR            |  0x0061 (1) | Channel 2 Control and Status 
CH3_CSR            |  0x0062 (1) | Channel 3 Control and Status 
CH4_CSR            |  0x0063 (1) | Channel 4 Control and Status 
CH5_CSR            |  0x0064 (1) | Channel 5 Control and Status 
CH6_CSR            |  0x0065 (1) | Channel 6 Control and Status 
CH7_CSR            |  0x0066 (1) | Channel 7 Control and Status 
CH8_CSR            |  0x0067 (1) | Channel 8 Control and Status 

FORCEDAC           |  0x0068 (8) | Force DAC Pseudo Register    
CH1_FORCEDAC       |  0x0068 (1) | Channel 1 Force DAC
CH2_FORCEDAC       |  0x0069 (1) | Channel 2 Force DAC
CH3_FORCEDAC       |  0x006A (1) | Channel 3 Force DAC
CH4_FORCEDAC       |  0x006B (1) | Channel 4 Force DAC                            
CH5_FORCEDAC       |  0x006C (1) | Channel 5 Force DAC
CH6_FORCEDAC       |  0x006D (1) | Channel 6 Force DAC
CH7_FORCEDAC       |  0x006E (1) | Channel 7 Force DAC
CH8_FORCEDAC       |  0x006F (1) | Channel 8 Force DAC
                   
DIFF_RELAY         |  0x004c (1) | DiffMode Relay Control                              
FO_RELAY           |  0x0048 (1) | Force Relay Control                                 
GATEOFF            |  0x0053 (1) | CPU Gate OFF                                 
GATEON             |  0x0052 (1) | CPU Gate ON                                  
IDENT              |  0x0000 (1) | Board ID                                            
IDPROM             |  0x0001 (1) | Inventory EEPROM                                    
ISHARE_EXTERNAL    |  0x0051 (1) | External Ishare Control                             
ISHARE_INTERNAL    |  0x0050 (1) | Internal Ishare Control                             
MELTDOWN           |  0x000f (1) | Temp Flags                                          
P20V_POS_RAIL_EN   |  0x004d (1) | 20V POS Rail Enable (formerly CBIT)                 
PAR_ADC_CSR        |  0x00b2 (1) | Parallel Measure  ADC CSR

PAR_CSR            |  0x0110 (8) | Parallel Measure Pseudo Register
PAR_CSR_1          |  0x0110 (1) | Parallel Measure CSR CH1                            
PAR_CSR_2          |  0x0111 (1) | Parallel Measure CSR CH2                            
PAR_CSR_3          |  0x0112 (1) | Parallel Measure CSR CH3                            
PAR_CSR_4          |  0x0113 (1) | Parallel Measure CSR CH4                            
PAR_CSR_5          |  0x0114 (1) | Parallel Measure CSR CH5                            
PAR_CSR_6          |  0x0115 (1) | Parallel Measure CSR CH6                            
PAR_CSR_7          |  0x0116 (1) | Parallel Measure CSR CH7                            
PAR_CSR_8          |  0x0117 (1) | Parallel Measure CSR CH8                            

PAR_FIFO_MTAG      |  0x0120 (8) | Parallel Measure FIFO_MTAG Pseudo Register
PAR_FIFO_MTAG_1    |  0x0120 (1) | Parallel Measure FIFO_MTAG CH1                      
PAR_FIFO_MTAG_2    |  0x0121 (1) | Parallel Measure FIFO_MTAG CH2                      
PAR_FIFO_MTAG_3    |  0x0122 (1) | Parallel Measure FIFO_MTAG CH3                      
PAR_FIFO_MTAG_4    |  0x0123 (1) | Parallel Measure FIFO_MTAG CH4                      
PAR_FIFO_MTAG_5    |  0x0124 (1) | Parallel Measure FIFO_MTAG CH5                      
PAR_FIFO_MTAG_6    |  0x0125 (1) | Parallel Measure FIFO_MTAG CH6                      
PAR_FIFO_MTAG_7    |  0x0126 (1) | Parallel Measure FIFO_MTAG CH7                      
PAR_FIFO_MTAG_8    |  0x0127 (1) | Parallel Measure FIFO_MTAG CH8
                       
PAR_FIFO_RESULT    |  0x0128 (8) | Parallel Measure FIFO_RESULT Pseudo Register
PAR_FIFO_RESULT_1  |  0x0128 (1) | Parallel Measure FIFO_RESULT CH1                    
PAR_FIFO_RESULT_2  |  0x0129 (1) | Parallel Measure FIFO_RESULT CH2                    
PAR_FIFO_RESULT_3  |  0x001a (1) | Parallel Measure FIFO_RESULT CH3                    
PAR_FIFO_RESULT_4  |  0x012b (1) | Parallel Measure FIFO_RESULT CH4                    
PAR_FIFO_RESULT_5  |  0x012c (1) | Parallel Measure FIFO_RESULT CH5                    
PAR_FIFO_RESULT_6  |  0x012d (1) | Parallel Measure FIFO_RESULT CH6                    
PAR_FIFO_RESULT_7  |  0x012e (1) | Parallel Measure FIFO_RESULT CH7                    
PAR_FIFO_RESULT_8  |  0x012f (1) | Parallel Measure FIFO_RESULT CH8 
                    
PAR_FIFO_SAMPLES   |  0x0118 (8) | Parallel Measure FIFO_SAMPLES Pseudo Register
PAR_FIFO_SAMPLES_1 |  0x0118 (1) | Parallel Measure FIFO_SAMPLES CH1                   
PAR_FIFO_SAMPLES_2 |  0x0119 (1) | Parallel Measure FIFO_SAMPLES CH2                   
PAR_FIFO_SAMPLES_3 |  0x011a (1) | Parallel Measure FIFO_SAMPLES CH3                   
PAR_FIFO_SAMPLES_4 |  0x011b (1) | Parallel Measure FIFO_SAMPLES CH4                   
PAR_FIFO_SAMPLES_5 |  0x011c (1) | Parallel Measure FIFO_SAMPLES CH5                   
PAR_FIFO_SAMPLES_6 |  0x011d (1) | Parallel Measure FIFO_SAMPLES CH6                   
PAR_FIFO_SAMPLES_7 |  0x011e (1) | Parallel Measure FIFO_SAMPLES CH7                   
PAR_FIFO_SAMPLES_8 |  0x011f (1) | Parallel Measure FIFO_SAMPLES CH8
                   
PAR_NUM_SAMPLES    |  0x0100 (8) | Parallel Measure Number of Samples to capture Pseudo Register
PAR_NUM_SAMPLES_1  |  0x0100 (1) | Parallel Measure Number of Samples to capture on CH1
PAR_NUM_SAMPLES_2  |  0x0101 (1) | Parallel Measure Number of Samples to capture on CH2
PAR_NUM_SAMPLES_3  |  0x0102 (1) | Parallel Measure Number of Samples to capture on CH3
PAR_NUM_SAMPLES_4  |  0x0103 (1) | Parallel Measure Number of Samples to capture on CH4
PAR_NUM_SAMPLES_5  |  0x0104 (1) | Parallel Measure Number of Samples to capture on CH5
PAR_NUM_SAMPLES_6  |  0x0105 (1) | Parallel Measure Number of Samples to capture on CH6
PAR_NUM_SAMPLES_7  |  0x0106 (1) | Parallel Measure Number of Samples to capture on CH7
PAR_NUM_SAMPLES_8  |  0x0107 (1) | Parallel Measure Number of Samples to capture on CH8

PAR_SKIP           |  0x0108 (8) | Parallel Measure Skip Pseudo Register
PAR_SKIP_1         |  0x0108 (1) | Parallel Measure Skip CH1                          
PAR_SKIP_2         |  0x0109 (1) | Parallel Measure Skip CH2                           
PAR_SKIP_3         |  0x010a (1) | Parallel Measure Skip CH3                           
PAR_SKIP_4         |  0x010b (1) | Parallel Measure Skip CH4                           
PAR_SKIP_5         |  0x010c (1) | Parallel Measure Skip CH5                           
PAR_SKIP_6         |  0x010d (1) | Parallel Measure Skip CH6                           
PAR_SKIP_7         |  0x010e (1) | Parallel Measure Skip CH7                           
PAR_SKIP_8         |  0x010f (1) | Parallel Measure Skip CH8                           

PAR_SRATE          |  0x00b1 (1) | Parallel Measure (PM) sample rate                   
SE_RELAY           |  0x0049 (1) | Sense Relay Control
'''