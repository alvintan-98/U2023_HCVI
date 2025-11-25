#!/usr/bin/python3
# Mon Oct 11 11:12:00 2021
from ..generic.registry import registry
from  ..generic.utils import nohup

#################################################################################
registry['help']['reg']['AD5560_ALARM_REG']='''

    0x0418:    AD5560_ALARM_REG - Alarm Setup Register (See chapter  3.6)


        ------+---------------+----------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                        
        ------+---------------+----------------------------------------------------------------------------------------------------
           31 | L_TMPALM_WE   |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           30 | DIS_TMPALM_WE |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           29 | L_OSALM_WE    |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           28 | DIS_OSALM_WE  |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           27 | L_DUTALM_WE   |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           26 | DIS_DUTALM_WE |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           25 | L_CLALM_WE    |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           24 | DIS_CLALM_WE  |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           23 | L_GRDALM_WE   |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           22 | DIS_GRDALM_WE |                                                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           15 | L_TMPALM      | Set this latched bit high to program the open-drain TMPALM alarm pin as a latched output; leave    
              |               | low for an unlatched alarm pin.                                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           14 | DIS_TMPALM    | Set this bit high to disable the open-drain TMPALM alarm pin; leave low to leave enabled           
        ------+---------------+----------------------------------------------------------------------------------------------------
           13 | L_OSALM       | Set this latched bit high to program the OSALM as a latched alarm on the open-drain KELALM pin;    
              |               | leave low for an unlatched alarm pin.                                                              
        ------+---------------+----------------------------------------------------------------------------------------------------
           12 | DIS_OSALM     | Set this bit high to disable the OSALM alarm function flagging the open-drain KELALM pin; leave    
              |               | low to remain enabled. The disable GRDALM, DUTALM, and OSALM alarm functions share one open-drain  
              |               | KELALM alarm pin. These bits allow users to choose if they wish to have all or selected            
              |               | information flagged to the alarm pin.                                                              
        ------+---------------+----------------------------------------------------------------------------------------------------
           11 | L_DUTALM      | Set this latched bit high to program the DUTALM as a latched alarm on the open-drain KELALM pin;   
              |               | leave low for an unlatched alarm pin.                                                              
        ------+---------------+----------------------------------------------------------------------------------------------------
           10 | DIS_DUTALM    | Set this bit high to disable the DUTALM alarm function flagging the open-drain KELALM pin. Leave   
              |               | low to leave enabled (default). The disable GRDALM, DUTALM, and OSALM alarm functions share one    
              |               | open drain KELALM alarm pin. These bits allow users to choose if they wish to have all or any      
              |               | information flagged to the alarm pin. The DUTGND pin has a 50 ?A pull-up to allow for detection of 
              |               | an error in the DUTGND path. Setting this bit high also disables the 50 ?A pull-up.                
        ------+---------------+----------------------------------------------------------------------------------------------------
           09 | L_CLALM       | Set this latched bit high to program the open-drain CLALM clamp alarm pin as a latched output;     
              |               | leave low for an unlatched alarm pin (default).                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           08 | DIS_CLALM     | Set this bit high to disable the open drain CLALM alarm pin; leave low to leave enabled (default). 
        ------+---------------+----------------------------------------------------------------------------------------------------
           07 | L_GRDALM      | Set this latched bit high to program the GRDALM as a latched alarm on the open-drain KELALM pin;   
              |               | leave low for an unlatched alarm pin (default).                                                    
        ------+---------------+----------------------------------------------------------------------------------------------------
           06 | DIS_GRDALM    | Set this bit high to disable the GRDALM alarm function flagging the open-drain KELALM pin; leave   
              |               | low to leave enabled (default). The disable GRDALM, DUTALM and OSALM alarm functions share one     
              |               | open-drain KELALM alarm pin. These bits allow users to choose if they wish to have all or any      
              |               | information flagged to the KELALM alarm pin.                                                       
        ------+---------------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_ALARM_STATUS']='''

    0x050C:    AD5560_ALARM_STATUS - (See chapter  3.8)


        ------+---------+----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                  
        ------+---------+----------------------------------------------------------------------------------------------
           15 | LTMPALM | Latched temperature alarm bit; if low, this bit indicates that an alarm event has occurred.  
        ------+---------+----------------------------------------------------------------------------------------------
           14 | TMPALM  | Unlatched alarm bit; if low, these bit indicates that an alarm event is still present.       
        ------+---------+----------------------------------------------------------------------------------------------
           13 | LOSALM  | Latched open-sense alarm bit; if low, indicates that an alarm event has occurred.            
        ------+---------+----------------------------------------------------------------------------------------------
           12 | OSALM   | Unlatched open-sense alarm bit; if low, indicates that an alarm event is still present.      
        ------+---------+----------------------------------------------------------------------------------------------
           11 | LDUTALM | Latched DUTGND Kelvin sense alarm; if low, indicates that an alarm event has occurred.       
        ------+---------+----------------------------------------------------------------------------------------------
           10 | DUTALM  | Unlatched DUTGND Kelvin sense alarm; if low, indicates that an alarm event is still present. 
        ------+---------+----------------------------------------------------------------------------------------------
           09 | LCLALM  | Latched clamp alarm; if low, indicates that an alarm event has occurred.                     
        ------+---------+----------------------------------------------------------------------------------------------
           08 | CLALM   | Unlatched clamp alarm; if low, indicates that an alarm event is still present.               
        ------+---------+----------------------------------------------------------------------------------------------
           07 | LGRDALM | Latched guard alarm; if low, indicates that an alarm event has occurred.                     
        ------+---------+----------------------------------------------------------------------------------------------
           06 | GRDALM  | Unlatched guard alarm; if low, indicates that an alarm event is still present.               
        ------+---------+----------------------------------------------------------------------------------------------
           05 | CPOL    | Comparator output low condition as per the comparator output pin.                            
        ------+---------+----------------------------------------------------------------------------------------------
           04 | CPOH    | Comparator output high condition as per the comparator output pin.                           
        ------+---------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_ALARM_STATUS_CLEAR']='''

    0x0510:    AD5560_ALARM_STATUS_CLEAR - (See chapter  3.8)

        This register is a read-only register providing information on the status of the alarm functions and the comparator outputs. Reading this
        register also automatically clears any latched alarm pins or bits. The structure of this register is the same as register 0x43. Descriptions are
        in the AD5560_ALARM_STATUS register, above.

        ------+---------+--------------
          Bit | Name    | Description  
        ------+---------+--------------
           15 | LTMPALM | None         
        ------+---------+--------------
           14 | TMPALM  | None         
        ------+---------+--------------
           13 | LOSALM  | None         
        ------+---------+--------------
           12 | OSALM   | None         
        ------+---------+--------------
           11 | LDUTALM | None         
        ------+---------+--------------
           10 | DUTALM  | None         
        ------+---------+--------------
           09 | LCLALM  | None         
        ------+---------+--------------
           08 | CLALM   | None         
        ------+---------+--------------
           07 | LGRDALM | None         
        ------+---------+--------------
           06 | GRDALM  | None         
        ------+---------+--------------
           05 | CPOL    | None         
        ------+---------+--------------
           04 | CPOH    | None         
        ------+---------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CLH_DAC_C']='''

    0x0448:    AD5560_CLH_DAC_C - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CLH_DAC_M']='''

    0x0444:    AD5560_CLH_DAC_M - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CLH_DAC_X1']='''

    0x0440:    AD5560_CLH_DAC_X1 - None


        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        15:00 | VAL   | D15 to D0; the high clamp level can only be positive; the MSB is always 1 to ensure this. 
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CLL_DAC_C']='''

    0x043C:    AD5560_CLL_DAC_C - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CLL_DAC_M']='''

    0x0438:    AD5560_CLL_DAC_M - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CLL_DAC_X1']='''

    0x0434:    AD5560_CLL_DAC_X1 - None


        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        15:00 | VAL   | D15 to D0; the low clamp level can only be negative; the MSB is always 0 to ensure this. 
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['AD5560_COMP_REG1']='''

    0x0410:    AD5560_COMP_REG1 - Compensation Register 1


        ------+-------------+----------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                        
        ------+-------------+----------------------------------------------------------------------------------------------------
        31:28 | CDUT_WE     |                                                                                                    
        ------+-------------+----------------------------------------------------------------------------------------------------
        27:24 | ESR_WE      |                                                                                                    
        ------+-------------+----------------------------------------------------------------------------------------------------
           23 | SAFEMODE_WE |                                                                                                    
        ------+-------------+----------------------------------------------------------------------------------------------------
        15:12 | CDUT        | Use these control bits to tell the device how much capacitive load there is so that the device can 
              |             | optimize the compensation used. Do not overestimate CDUT because this can cause oscillations.      
              |             | Underestimating CDUT gives suboptimal but stable performance.                                      
              |             | CDUT                                                                                               
              |             | CDUT Min                                                                                           
              |             | CDUT Max                                                                                           
              |             | 0 nF                                                                                               
              |             | 50 nF                                                                                              
              |             | 50 nF                                                                                              
              |             | 83 nF                                                                                              
              |             | 83 nF                                                                                              
              |             | 138 nF                                                                                             
              |             | 138 nF                                                                                             
              |             | 229 nF                                                                                             
              |             | 229 nF                                                                                             
              |             | 380 nF                                                                                             
              |             | 380 nF                                                                                             
              |             | 630 nF                                                                                             
              |             | 630 nF                                                                                             
              |             | 1.1 ?F                                                                                             
              |             | 1.1 ?F                                                                                             
              |             | 1.7 ?F                                                                                             
              |             | 1.7 ?F                                                                                             
              |             | 2.9 ?F                                                                                             
              |             | 2.9 ?F                                                                                             
              |             | 4.8 ?F                                                                                             
              |             | 10                                                                                                 
              |             | 4.8 ?F                                                                                             
              |             | 7.9 ?F                                                                                             
              |             | 11                                                                                                 
              |             | 7.9 ?F                                                                                             
              |             | 13 ?F                                                                                              
              |             | 12                                                                                                 
              |             | 13 ?F                                                                                              
              |             | 22 ?F                                                                                              
              |             | 13                                                                                                 
              |             | 22 ?F                                                                                              
              |             | 36 ?F                                                                                              
              |             | 14                                                                                                 
              |             | 36 ?F                                                                                              
              |             | 60 ?F                                                                                              
              |             | 15                                                                                                 
              |             | 60 ?F                                                                                              
              |             | 160 ?F                                                                                             
        ------+-------------+----------------------------------------------------------------------------------------------------
        11:08 | ESR         | Use these control bits to tell the device how much ESR there is in series with CDUT so that the    
              |             | device can optimize the compensation used. Do not underestimate ESR because this can cause         
              |             | oscillations. Overestimating ESR gives suboptimal but stable performance.                          
              |             | ESR                                                                                                
              |             | ESR Min                                                                                            
              |             | ESR Max                                                                                            
              |             | 0 m?                                                                                               
              |             | 1 m?                                                                                               
              |             | 1 m?                                                                                               
              |             | 1.8 m?                                                                                             
              |             | 1.8 m?                                                                                             
              |             | 3.4 m?                                                                                             
              |             | 3.4 m?                                                                                             
              |             | 6.3 m?                                                                                             
              |             | 6.3 m?                                                                                             
              |             | 12 m?                                                                                              
              |             | 12 m?                                                                                              
              |             | 21 m?                                                                                              
              |             | 21 m?                                                                                              
              |             | 40 m?                                                                                              
              |             | 40 m?                                                                                              
              |             | 74 m?                                                                                              
              |             | 74 m?                                                                                              
              |             | 140 m?                                                                                             
              |             | 140 m?                                                                                             
              |             | 250 m?                                                                                             
              |             | 10                                                                                                 
              |             | 250 m?                                                                                             
              |             | 460 m?                                                                                             
              |             | 11                                                                                                 
              |             | 460 m?                                                                                             
              |             | 860 m?                                                                                             
              |             | 12                                                                                                 
              |             | 860 m?                                                                                             
              |             | 1500 m?                                                                                            
              |             | 13                                                                                                 
              |             | 1500 m?                                                                                            
              |             | 2900 m?                                                                                            
              |             | 14                                                                                                 
              |             | 2900 m?                                                                                            
              |             | 5400 m?                                                                                            
              |             | 15                                                                                                 
              |             | 6400 m?                                                                                            
              |             | 10,000 m?                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------
           07 | SAFEMODE    | = 0 overrides values in Compensation Register 0x410 to make the force amplifier stable             
              |             | under most load conditions. This mode is useful if it is unknown what the DPS is driving, but it   
              |             | does result in an extremely slow response. The default operation on power-on or reset is SAFEMODE. 
              |             | SAFEMODE settings are always gm[1:0] = 2, RP[2:0] = 0, RZ[2:0] = 0, CC[3:1] = 111, CF[2:0] = 5,    
              |             | and CC0 = 1.                                                                                       
              |             | Set this bit high to enable autocompensation.                                                      
        ------+-------------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_COMP_REG2']='''

    0x0414:    AD5560_COMP_REG2 - Compensation Register 2


        ------+--------+----------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                        
        ------+--------+----------------------------------------------------------------------------------------------------
           31 | MC_WE  |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
        30:28 | RZ_WE  |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
        27:25 | RP_WE  |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
        24:23 | GM_WE  |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
        22:20 | CF_WE  |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
           19 | CC3_WE |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
           18 | CC2_WE |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
           17 | CC1_WE |                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------
           15 | MC     | Manual compensation                                                                                
              |        | The AD5560 can be manually configured to compensate the force amplifier into a wide range of load  
              |        | conditions. When this bit is high, manual compensation mode is active, and it overrides the        
              |        | settings of Compensation Register 1. Readback when in manual compensation mode returns the         
              |        | compensation settings loaded to the force amplifier and loaded to this register. Similarly, when   
              |        | in autocompensation mode, readback of this register address returns the compensation settings of   
              |        | the force amplifier. However, readback of this register address when in safe mode does not reflect 
              |        | SAFEMODE settings. SAFEMODE settings are gm[1:0] = 2, RP[2:0] = 0, RZ[2:0] = 0, CC[3:1] = 111,     
              |        | CF[2:0] = 5, and CC0 = 1.                                                                          
        ------+--------+----------------------------------------------------------------------------------------------------
        14:12 | RZ     | Set the value of RZ to add a zero at the following frequencies. This calculation assumes that CC0  
              |        | = 100 pF.                                                                                          
              |        | RZ                                                                                                 
              |        | RZx(?)                                                                                             
              |        | FZ (Hz)                                                                                            
              |        | 500                                                                                                
              |        | 3.2 M                                                                                              
              |        | 1.6 k                                                                                              
              |        | 1 M                                                                                                
              |        | 5 k                                                                                                
              |        | 320 k                                                                                              
              |        | 16 k                                                                                               
              |        | 100 k                                                                                              
              |        | 50 k                                                                                               
              |        | 32 k                                                                                               
              |        | 160 k                                                                                              
              |        | 10 k                                                                                               
              |        | 500 k                                                                                              
              |        | 3.2 k                                                                                              
              |        | 1.6 M                                                                                              
              |        | 1 k                                                                                                
        ------+--------+----------------------------------------------------------------------------------------------------
        11:09 | RP     | Set the value of RP to add an additional pole. There is an internal 8 pF capacitor to provide an   
              |        | RC filter, creating a pole at one of the following frequencies.                                    
              |        | RP[2:0]                                                                                            
              |        | RP (?)                                                                                             
              |        | FP (Hz)                                                                                            
              |        | 200                                                                                                
              |        | 100 M                                                                                              
              |        | 675                                                                                                
              |        | 29 M                                                                                               
              |        | 2280                                                                                               
              |        | 8.7 M                                                                                              
              |        | 7700                                                                                               
              |        | 2.6 M                                                                                              
              |        | 26 k                                                                                               
              |        | 760 k                                                                                              
              |        | 88 k                                                                                               
              |        | 220 k                                                                                              
              |        | 296 k                                                                                              
              |        | 67 k                                                                                               
              |        | 1 M                                                                                                
              |        | 20 k                                                                                               
        ------+--------+----------------------------------------------------------------------------------------------------
        08:07 | GM     | Set the transconductance of the force amplifiers input stage. The gain bandwidth (GBW) of the      
              |        | force voltage loop is equal to gmx/CC0. The following values assume CC0 = 100 pF.                  
              |        | gmx                                                                                                
              |        | gmx (?A/V)                                                                                         
              |        | GBW (Hz)                                                                                           
              |        | 40                                                                                                 
              |        | 64 k                                                                                               
              |        | 80                                                                                                 
              |        | 130 k                                                                                              
              |        | 300                                                                                                
              |        | 480 k (default)                                                                                    
              |        | 900                                                                                                
              |        | 1.3 M                                                                                              
        ------+--------+----------------------------------------------------------------------------------------------------
        06:04 | CF     | These bits determine which feedforward capacitor CFx is switched in.                               
              |        | CFx                                                                                                
              |        | Action                                                                                             
              |        | None                                                                                               
              |        | CF0                                                                                                
              |        | CF1                                                                                                
              |        | CF2                                                                                                
              |        | CF3                                                                                                
              |        | CF4                                                                                                
              |        | None                                                                                               
              |        | None                                                                                               
        ------+--------+----------------------------------------------------------------------------------------------------
           03 | CC3    | Connect CC3 in series with 100 k?1                                                                 
        ------+--------+----------------------------------------------------------------------------------------------------
           02 | CC2    | Connect CC2 in series with 25 k?1                                                                  
        ------+--------+----------------------------------------------------------------------------------------------------
           01 | CC1    | Connect CC1 in series with 6 k?1                                                                   
        ------+--------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C']='''

    0x0528:    AD5560_CPH_DAC_C - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_250UA']='''

    0x04C0:    AD5560_CPH_DAC_C_250UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_25MA']='''

    0x04D8:    AD5560_CPH_DAC_C_25MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_25UA']='''

    0x04B4:    AD5560_CPH_DAC_C_25UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_2_5MA']='''

    0x04CC:    AD5560_CPH_DAC_C_2_5MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_5UA']='''

    0x04A8:    AD5560_CPH_DAC_C_5UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_EXT_R1']='''

    0x04F0:    AD5560_CPH_DAC_C_EXT_R1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_C_EXT_R2']='''

    0x04E4:    AD5560_CPH_DAC_C_EXT_R2 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M']='''

    0x0524:    AD5560_CPH_DAC_M - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_250UA']='''

    0x04BC:    AD5560_CPH_DAC_M_250UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_25MA']='''

    0x04D4:    AD5560_CPH_DAC_M_25MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_25UA']='''

    0x04B0:    AD5560_CPH_DAC_M_25UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_2_5MA']='''

    0x04C8:    AD5560_CPH_DAC_M_2_5MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_5UA']='''

    0x04A4:    AD5560_CPH_DAC_M_5UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_EXT_R1']='''

    0x04EC:    AD5560_CPH_DAC_M_EXT_R1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_M_EXT_R2']='''

    0x04E0:    AD5560_CPH_DAC_M_EXT_R2 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1']='''

    0x0520:    AD5560_CPH_DAC_X1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_250UA']='''

    0x04B8:    AD5560_CPH_DAC_X1_250UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_25MA']='''

    0x04D0:    AD5560_CPH_DAC_X1_25MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_25UA']='''

    0x04AC:    AD5560_CPH_DAC_X1_25UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_2_5MA']='''

    0x04C4:    AD5560_CPH_DAC_X1_2_5MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_5UA']='''

    0x04A0:    AD5560_CPH_DAC_X1_5UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_EXT_R1']='''

    0x04E8:    AD5560_CPH_DAC_X1_EXT_R1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPH_DAC_X1_EXT_R2']='''

    0x04DC:    AD5560_CPH_DAC_X1_EXT_R2 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C']='''

    0x051C:    AD5560_CPL_DAC_C - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_250UA']='''

    0x046C:    AD5560_CPL_DAC_C_250UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_25MA']='''

    0x0484:    AD5560_CPL_DAC_C_25MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_25UA']='''

    0x0460:    AD5560_CPL_DAC_C_25UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_2_5MA']='''

    0x0478:    AD5560_CPL_DAC_C_2_5MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_5UA']='''

    0x0454:    AD5560_CPL_DAC_C_5UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_EXT_R1']='''

    0x049C:    AD5560_CPL_DAC_C_EXT_R1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_C_EXT_R2']='''

    0x0490:    AD5560_CPL_DAC_C_EXT_R2 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M']='''

    0x0518:    AD5560_CPL_DAC_M - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_250UA']='''

    0x0468:    AD5560_CPL_DAC_M_250UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_25MA']='''

    0x0480:    AD5560_CPL_DAC_M_25MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_25UA']='''

    0x045C:    AD5560_CPL_DAC_M_25UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_2_5MA']='''

    0x0474:    AD5560_CPL_DAC_M_2_5MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_5UA']='''

    0x0450:    AD5560_CPL_DAC_M_5UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_EXT_R1']='''

    0x0498:    AD5560_CPL_DAC_M_EXT_R1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_M_EXT_R2']='''

    0x048C:    AD5560_CPL_DAC_M_EXT_R2 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1']='''

    0x0514:    AD5560_CPL_DAC_X1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_250UA']='''

    0x0464:    AD5560_CPL_DAC_X1_250UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_25MA']='''

    0x047C:    AD5560_CPL_DAC_X1_25MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_25UA']='''

    0x0458:    AD5560_CPL_DAC_X1_25UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_2_5MA']='''

    0x0470:    AD5560_CPL_DAC_X1_2_5MA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_5UA']='''

    0x044C:    AD5560_CPL_DAC_X1_5UA - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_EXT_R1']='''

    0x0494:    AD5560_CPL_DAC_X1_EXT_R1 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_CPL_DAC_X1_EXT_R2']='''

    0x0488:    AD5560_CPL_DAC_X1_EXT_R2 - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_DGS_DAC']='''

    0x04F4:    AD5560_DGS_DAC - D15 to D0 DUTGND SENSE DAC, 0 V to 5 V range.


        ------+-------+-----------------------------------------------
          Bit | Name  | Description                                   
        ------+-------+-----------------------------------------------
        15:00 | VAL   | D15 to D0 DUTGND SENSE DAC, 0 V to 5 V range. 
        ------+-------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_DIAG_REG']='''

    0x041C:    AD5560_DIAG_REG - Diagnostic Register


        ------+--------------+-----------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                         
        ------+--------------+-----------------------------------------------------------------------------------------------------
        31:28 | DIAG_WE      |                                                                                                     
        ------+--------------+-----------------------------------------------------------------------------------------------------
        27:23 | TSENSE_WE    |                                                                                                     
        ------+--------------+-----------------------------------------------------------------------------------------------------
        22:21 | TESTFORCE_WE |                                                                                                     
        ------+--------------+-----------------------------------------------------------------------------------------------------
        15:12 | DIAG         | Select                                                                                              
              |              | Control bits - 3:0                                                                                  
              |              | DIAG select selects the set of diagnostic signals that can be made available on MEASOUT. First, use 
              |              | MEASOUT addressing (DPS Register 1) to select either the DIAG A or the DIAG B node to be made       
              |              | available on MEASOUT.                                                                               
              |              | DIAG Select                                                                                         
              |              | Selected Measure Block                                                                              
              |              | DIAG A                                                                                              
              |              | DIAG B                                                                                              
              |              | 0:3                                                                                                 
              |              | Disabled                                                                                            
              |              | Disabled                                                                                            
              |              | Disabled                                                                                            
              |              | Force amplifier                                                                                     
              |              | Disabled                                                                                            
              |              | Disabled                                                                                            
              |              | EXTFORCE1A                                                                                          
              |              | EXTFORCE2A                                                                                          
              |              | FINP                                                                                                
              |              | FINM                                                                                                
              |              | Output 2.5 mA                                                                                       
              |              | Output 25 mA                                                                                        
              |              | Measure block                                                                                       
              |              | VPTAT low                                                                                           
              |              | VPTAT high                                                                                          
              |              | VTSD low (ref V for -273 degC)                                                                      
              |              | VTSD high (ref V for +130 degC)                                                                     
              |              | 10                                                                                                  
              |              | MI                                                                                                  
              |              | VMID Code                                                                                           
              |              | 11                                                                                                  
              |              | MV                                                                                                  
              |              | VMIN Code                                                                                           
              |              | 12                                                                                                  
              |              | DAC block                                                                                           
              |              | FORCE DAC                                                                                           
              |              | VOS DAC                                                                                             
              |              | 13                                                                                                  
              |              | CLL DAC                                                                                             
              |              | CLH DAC                                                                                             
              |              | 14                                                                                                  
              |              | CPL DAC                                                                                             
              |              | CPH DAC                                                                                             
              |              | 15                                                                                                  
              |              | OSD DAC                                                                                             
              |              | DGS DAC                                                                                             
              |              | VPTAT low/VPTAT high are temperature sensor devices in the middle of the enabled power stage, which 
              |              | gives a voltage level that can be mapped back to the VTSD low and VTSD high reference points to get 
              |              | a temperature value. These sensors are used in the thermal shutdown feature. See the Die            
              |              | Temperature Sensor and Thermal Shutdown section.                                                    
              |              | VMID code is the midscale voltage of the DACs; the offset DAC has a direct effect on this voltage   
              |              | level.                                                                                              
              |              | VMIN code is the zero-scale voltage of the DACs; again the offset DAC has a direct effect.          
        ------+--------------+-----------------------------------------------------------------------------------------------------
        11:07 | TSENSE       | Select                                                                                              
              |              | Control bits - 4:0                                                                                  
              |              | The following codes allow selection of one of three sets of eight thermal diodes. The D+ of the     
              |              | selected thermal diode is available on the GPO pin; the D- is on the AGND.                          
              |              | These thermal diodes are located across the die, in the cool parts and in the power stages. Diodes  
              |              | [16:23] are located in the force amplifier NPNs (power output devices for supplying current).       
              |              | Similarly, Diodes [24:31] are located in the force amplifier PNP devices (output devices for        
              |              | sinking current).                                                                                   
              |              | TSENSE Select                                                                                       
              |              | Selected Thermal Block                                                                              
              |              | Connected Sensor                                                                                    
              |              | 0:7                                                                                                 
              |              | N/A-normal GPO operation                                                                            
              |              | No sensor connected                                                                                 
              |              | Cool block                                                                                          
              |              | Cool end of high current drivers, hot side of digital block                                         
              |              | 25 mA output stage                                                                                  
              |              | 10                                                                                                  
              |              | Hottest part of sensitive measurement circuitry and cool part of force amplifier                    
              |              | 11                                                                                                  
              |              | Coolest end of force amplifier block                                                                
              |              | 12                                                                                                  
              |              | Coolest end of DACs                                                                                 
              |              | 13                                                                                                  
              |              | Beside TSENSE available on MEASOUT                                                                  
              |              | 14                                                                                                  
              |              | Hottest part of DACs                                                                                
              |              | 15                                                                                                  
              |              | Cool side of digital block                                                                          
              |              | 16                                                                                                  
              |              | Force amplifier PNPs                                                                                
              |              | 1A-1                                                                                                
              |              | 17                                                                                                  
              |              | 1A-2                                                                                                
              |              | 18                                                                                                  
              |              | 2A (similar location to VPTAT low for EXTFORCE2 range)                                              
              |              | 19                                                                                                  
              |              | 1B-1 (similar location to VPTAT low for EXTFORCE1 range)                                            
              |              | 20                                                                                                  
              |              | 1B-2                                                                                                
              |              | 21                                                                                                  
              |              | 2B                                                                                                  
              |              | 22                                                                                                  
              |              | 1C-1                                                                                                
              |              | 23                                                                                                  
              |              | 1C-2                                                                                                
              |              | 24                                                                                                  
              |              | Force amplifier NPNs                                                                                
              |              | 1A-1                                                                                                
              |              | 25                                                                                                  
              |              | 1A-2                                                                                                
              |              | 26                                                                                                  
              |              | 2A (similar location to VPTAT high for EXTFORCE2 range)                                             
              |              | 27                                                                                                  
              |              | 1B-1 (similar location to VPTAT high for EXTFORCE1 range)                                           
              |              | 28                                                                                                  
              |              | 1B-2                                                                                                
              |              | 29                                                                                                  
              |              | 2B                                                                                                  
              |              | 30                                                                                                  
              |              | 1C-1                                                                                                
              |              | 31                                                                                                  
              |              | 1C-2                                                                                                
        ------+--------------+-----------------------------------------------------------------------------------------------------
        06:05 | TESTFORCE    | AMP                                                                                                 
              |              | Control bits - 1:0                                                                                  
              |              | These register bits allow disabling of stages of the force amplifier. They can be used to ensure    
              |              | connectivity in each parallel stage. The enabled stage depends also on which current range is       
              |              | selected.                                                                                           
              |              | Current Range                                                                                       
              |              | Test Force Amplifier                                                                                
              |              | Enabled Stage                                                                                       
              |              | EXTFORCE1                                                                                           
              |              | All stages                                                                                          
              |              | EXTFORCE1                                                                                           
              |              | EXTFORCE1C                                                                                          
              |              | EXTFORCE1                                                                                           
              |              | EXTFORCE1B                                                                                          
              |              | EXTFORCE1                                                                                           
              |              | EXTFORCE1A                                                                                          
              |              | EXTFORCE2                                                                                           
              |              | All stages                                                                                          
              |              | EXTFORCE2                                                                                           
              |              | Reserved                                                                                            
              |              | EXTFORCE2                                                                                           
              |              | EXTFORCE2B                                                                                          
              |              | EXTFORCE2                                                                                           
              |              | EXTFORCE2A                                                                                          
        ------+--------------+----------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_DPS_REG1']='''

    0x0408:    AD5560_DPS_REG1 - DPS Register 1


        ------+-----------+----------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------------------
           31 | SW_INH_WE |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
           30 | R14_WE    |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
        29:27 | I_WE      |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
        26:25 | CMP_WE    |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
        24:21 | ME_WE     |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
           20 | CLEN_WE   |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
           15 | SW_INH    | This bit enables the force amplifier when high and disables the amplifier when low. This           
              |           | bit is AND'd with the HW_INH hardware inhibit pin.                                                 
        ------+-----------+----------------------------------------------------------------------------------------------------
           14 | R14       | Reserved, set to 0.                                                                                
        ------+-----------+----------------------------------------------------------------------------------------------------
        13:11 | I         | Current range addressing. These bits allow selection of the required current                       
              |           | range.                                                                                             
              |           | I (Range)                                                                                          
              |           | Action                                                                                             
              |           | 5 ?A current range.                                                                                
              |           | 25 ?A current range.                                                                               
              |           | 250 ?A current range.                                                                              
              |           | 2.5 mA current range.                                                                              
              |           | 25 mA current range.                                                                               
              |           | External Range 2.                                                                                  
              |           | External Range 1.                                                                                  
              |           | Reserved                                                                                           
        ------+-----------+----------------------------------------------------------------------------------------------------
        10:09 | CMP       | Comparator function. CMP1 acts as a comparator output enable, whereas CMP0                         
              |           | Selects between a comparing DUT current or voltage; by default, the comparators are                
              |           | high-Z on power-on.                                                                                
              |           | CMP                                                                                                
              |           | Action                                                                                             
              |           | Comparator outputs high-Z.                                                                         
              |           | Comparator outputs high-Z.                                                                         
              |           | Compare DUT current.                                                                               
              |           | Compare DUT voltage.                                                                               
        ------+-----------+----------------------------------------------------------------------------------------------------
        08:05 | ME        | Bits ME allow selection of the required measure mode, allowing the MEASOUT line to be              
              |           | Control bits - 3:0                                                                                 
              |           | disabled; connect to the temperature sensor or enable it for measurement. ME3 is MEASOUT           
              |           | enable/disable; when high, MEASOUT is enabled, and ME[2:0] can be used to preselect the measuring  
              |           | parameter. Where a number of MEASOUT lines are connected together and passed to a common ADC, this 
              |           | function can allow for much faster measurement time between channels because the slew time of the  
              |           | measurement buffer is reduced. For details on diagnostic functions, see Address 0x7, the           
              |           | diagnostic register.                                                                               
              |           | ME[2:0]                                                                                            
              |           | Action                                                                                             
              |           | MEASOUT high-Z.                                                                                    
              |           | Connect MEASOUT to ISENSE.                                                                         
              |           | Connect MEASOUT to VSENSE.                                                                         
              |           | Connect MEASOUT to KSENSE.                                                                         
              |           | Connect MEASOUT to TSENSE.                                                                         
              |           | Connect MEASOUT to DUTGND SENSE.                                                                   
              |           | Connect MEASOUT to diagnostic functions: DIAG A (see Address 0x41C).                               
              |           | Connect MEASOUT to diagnostic functions: DIAG B (see Address 0x41C).                               
        ------+-----------+----------------------------------------------------------------------------------------------------
           04 | CLEN      | Set high to enable the clamp; set low to disable the clamp. This bit is OR'd with the              
              |           | hardware CLEN pin.                                                                                 
        ------+-----------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_DPS_REG2']='''

    0x040C:    AD5560_DPS_REG2 - DPS Register 2


        ------+-----------+---------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                       
        ------+-----------+---------------------------------------------------------------------------------------------------
           31 | SF0_WE    |                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------
        30:28 | SR_WE     |                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------
           27 | GPO_WE    |                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------
        26:25 | SLAVE_WE  |                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------
           24 | INT10K_WE |                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------
           23 | GUARD_WE  |                                                                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------
           15 | SF0       | Function (SF0)                                                                                    
              |           | System force and sense line addressing, SF0. Bit SF0 addresses each of the different combinations 
              |           | of switching the system force and sense lines to the force and sense pins at the DUT.             
              |           | Guard High-Z (Bit 7)                                                                              
              |           | SFO                                                                                               
              |           | SYS_SENSE Pin                                                                                     
              |           | SYS_FORCE Pin                                                                                     
              |           | GUARD/SYS_DUTGND Pin                                                                              
              |           | Open                                                                                              
              |           | Open                                                                                              
              |           | Guard                                                                                             
              |           | Sense                                                                                             
              |           | Force                                                                                             
              |           | Guard                                                                                             
              |           | Open                                                                                              
              |           | Open                                                                                              
              |           | Open                                                                                              
              |           | Sense                                                                                             
              |           | Force                                                                                             
              |           | DUTGND                                                                                            
        ------+-----------+---------------------------------------------------------------------------------------------------
        14:12 | SR        | Slew rate control, SR2, SR1, SR0. Selects the slew rate for the main DAC output amp.              
              |           | SR                                                                                                
              |           | Action                                                                                            
              |           | 1 V/?s                                                                                            
              |           | 0.875 V/?s                                                                                        
              |           | 0.75 V/?s                                                                                         
              |           | 0.62 V/?s                                                                                         
              |           | 0.5 V/?s                                                                                          
              |           | 0.43 V/?s                                                                                         
              |           | 0.35 V/?s                                                                                         
              |           | 0.3125 V/?s                                                                                       
        ------+-----------+---------------------------------------------------------------------------------------------------
           11 | GPO       | This pin controls the switch that connects the DUTGND to the board ground or  the DUT Ground      
              |           | on the DIB.                                                                                       
              |           | GPO                                                                                               
              |           | DUTGND Condition                                                                                  
              |           | DUTGND is connected to the CON_LS_GND                                                             
              |           | DUTGND is connected to the Board Ground                                                           
        ------+-----------+---------------------------------------------------------------------------------------------------
        10:09 | SLAVE     | Ganging multiple devices increases the current drive available. Use these bits to enable          
              |           | selection of the ganging mode and place the device in slave or master mode. In default operation, 
              |           | each device is a master (gang of one).                                                            
              |           | SLAVE                                                                                             
              |           | Action                                                                                            
              |           | Master: MASTER_OUT = internally connects to active EXTFORCE1/ EXTFORCE2 output                    
              |           | Master: MASTER_OUT = master MI                                                                    
              |           | SLAVE FV to EXTFORCE1/EXTFORCE2 connected internally to close the FVAMP loop                      
              |           | SLAVE FI                                                                                          
        ------+-----------+---------------------------------------------------------------------------------------------------
           08 | INT10K    | Setting this bit high allows the user to connect an internal sense short resistor of              
              |           | 10 k? between the force and the sense lines (closes SW11). This resistor is actually made up of   
              |           | series 4 k? resistors followed by a 2 k? switch and another 4 k? resistor. There is a 10          
              |           | k?resistor that can be connected between the FORCE and SENSE pins by use of SW11. This 10         
              |           | k?resistor is intended to maintain a force/sense connection when a DUT is not in place. It is not 
              |           | intended to be connected when measurements are being made because this defeats the purpose of the 
              |           | OSD circuit in identifying an open circuit between FORCE and SENSE. In addition, the sense path   
              |           | has a 2.5 k? resistor in series; therefore, if the 10 k?switch is closed, errors may become       
              |           | apparent when in high current ranges.                                                             
        ------+-----------+---------------------------------------------------------------------------------------------------
           07 | GUARD     | Set this bit high to high-Z the guard amplifier. This is required if using the GUARD/             
              |           | SYS_DUTGND pin in the SYS_DUTGND function.                                                        
        ------+-----------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_ENABLE_RAMP']='''

    0x0504:    AD5560_ENABLE_RAMP - 0xFFFF to enable.


        ------+-------+-------------------
          Bit | Name  | Description       
        ------+-------+-------------------
        15:00 | VAL   | 0xFFFF to enable. 
        ------+-------+------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_FIN_DAC_C']='''

    0x0428:    AD5560_FIN_DAC_C - c register; D15 to D0, MSB first.


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        15:00 | VAL   | C register; D15 to D0, MSB first. 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_FIN_DAC_M']='''

    0x0424:    AD5560_FIN_DAC_M - m register; D15 to D0, MSB first.


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        15:00 | VAL   | M register; D15 to D0, MSB first. 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_FIN_DAC_X1']='''

    0x0420:    AD5560_FIN_DAC_X1 - x1 DAC register; D15 to D0, MSB first


        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | VAL   | X1 DAC register; D15 to D0, MSB first 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_INT_RAMP']='''

    0x0508:    AD5560_INT_RAMP - 0x0000 to interrupt.


        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        15:00 | VAL   | 0x0000 to interrupt. 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_NOP']='''

    0x0400:    AD5560_NOP - NOP


        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        15:00 | VAL   | Command; performs no operation. 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_OFFSET_DAC_X']='''

    0x042C:    AD5560_OFFSET_DAC_X - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_OSD_DAC_X']='''

    0x0430:    AD5560_OSD_DAC_X - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | D15 to D0.   
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_RAMP_END_CODE']='''

    0x04F8:    AD5560_RAMP_END_CODE - D15 to D0; this is the ramp end code. The ramp start


        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        15:00 | VAL   | D15 to D0; this is the ramp end code. The ramp start code is the code that is in the FIN DAC 
              |       | register.                                                                                    
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_RAMP_STEP_SIZE']='''

    0x04FC:    AD5560_RAMP_STEP_SIZE - 0000 0000 D6 to D0.


        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
        15:00 | VAL   | 0000 0000 D6 to D0.                                                                               
              |       | D6:D0 set the ramp step size in increments of 16 LSB per code, with a 5 V reference, 16 LSB = 6.1 
              |       | mV.                                                                                               
              |       | For example,                                                                                      
              |       | 000 0000 = 16 LSBs (6.1 mV) step                                                                  
              |       | 000 0001 = 16 LSBs (6.1 mV) step                                                                  
              |       | ...                                                                                               
              |       | 111 1111 = 2032 LSBs (775 mV) step.                                                               
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_RCLK_DIV']='''

    0x0500:    AD5560_RCLK_DIV - 0000 0000 D7 to D0.


        ------+-------+-----------------------------
          Bit | Name  | Description                 
        ------+-------+-----------------------------
        15:00 | VAL   | 0000 0000 D7 to D0.         
              |       | D7:D0 set the RCLK divider. 
              |       | 0000 0000 = divide by 1     
              |       | 0000 0001 = divide by 1     
              |       | 0000 0010 = divide by 2     
              |       | 0000 0011 = divide by 3     
              |       | ...                         
              |       | 1111 1111 = divide by 255   
        ------+-------+----------------------------- 
'''

#################################################################################
registry['help']['reg']['AD5560_SYS_CTRL']='''

    0x0404:    AD5560_SYS_CTRL - System control register


        ------+-----------+----------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                        
        ------+-----------+----------------------------------------------------------------------------------------------------
        31:30 | TMP_WE    |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
        29:28 | GAIN_WE   |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
           27 | FINGND_WE |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
           26 | CPO_WE    |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
           25 | PD_WE     |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
        24:23 | LOAD_WE   |                                                                                                    
        ------+-----------+----------------------------------------------------------------------------------------------------
        15:14 | TMP       | Thermal shutdown bits. TMP1, TMP0 allow the user to program the thermal shutdown temperature       
              |           | of operation.                                                                                      
              |           | TMP                                                                                                
              |           | Action                                                                                             
              |           | Shutdown at a TJ of 130 degC (power-on default)                                                    
              |           | Shutdown at a TJ of 120 degC                                                                       
              |           | Shutdown at a TJ of 110 degC                                                                       
              |           | Shutdown at a TJ of 100 degC                                                                       
        ------+-----------+----------------------------------------------------------------------------------------------------
        13:12 | GAIN      | MEASOUT output range. The MEASOUT range defaults to the voltage force span for voltage and         
              |           | current measurements (this is +-12.81 V), which includes some overrange to allow for error         
              |           | correction. The MEASOUT range can be reduced by using the gain bits. This allows for use of        
              |           | asymmetrical supplies or for use of a smaller input range ADC.                                     
              |           | MEASOUT gain settings do not translate the low voltage temperature sensor signal (TSENSE).         
              |           | Gain                                                                                               
              |           | MEASOUT Gain                                                                                       
              |           | MI Gain                                                                                            
              |           | 20                                                                                                 
              |           | 10                                                                                                 
              |           | 0.2                                                                                                
              |           | 20                                                                                                 
              |           | 0.2                                                                                                
              |           | 10                                                                                                 
              |           | To allow for system error correction, there is an additional gain of 0.125 for the force function  
              |           | if this error correction is used as intended; then the output range on MEASOUT scales accordingly  
              |           | (see Table 9 in ref doc #5).                                                                       
        ------+-----------+----------------------------------------------------------------------------------------------------
           11 | FINGND    | Writing a 1 to FINGND switches the positive input of the force amplifier to GND; when 0,           
              |           | the input of the force amplifier is connected to the output of the force DAC.                      
        ------+-----------+----------------------------------------------------------------------------------------------------
           10 | CPO       | Write a 1 to the CPO bit to enable a simple window comparator function. In this mode, only         
              |           | one comparator output is available (CPOH/CPO). This provides two bits of information. The compared 
              |           | value is either inside or outside the window and enables the user to bring only one line back to   
              |           | the controller per DPS device.                                                                     
        ------+-----------+----------------------------------------------------------------------------------------------------
           09 | PD        | This bit powers down the force amplifier block. Note that the amplifier must be powered up but     
              |           | inhibited (SW-INH or HW_INH), to meet leakage specifications. A 0 powers this block down           
              |           | (default).                                                                                         
        ------+-----------+----------------------------------------------------------------------------------------------------
        08:07 | LOAD      | Updates to registers listed in the following LOAD function column do not occur until the           
              |           | active LOAD pin is brought low (or in the case of LOAD 3, until BUSY goes high).                   
              |           | LOAD                                                                                               
              |           | LOAD Function                                                                                      
              |           | Default operation, CLEN and HW_INH function normally.                                              
              |           | The CLEN pin is a LOAD input.                                                                      
              |           | The HW_INH pin is a LOAD input.                                                                    
              |           | The device senses the BUSY open-drain pin and doesn't update until that goes high. No LOAD         
              |           | hardware pin. CLEN and HW_INH function normally.                                                   
        ------+-----------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_EVENTS_SKIPPED']='''

    0x0544:    ADC_EVENTS_SKIPPED - Number of ADC events that are skipped because the ADC was busy.


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        15:00 | FAIL  | Number of ADC Events that are skipped because the ADC in the FW was Busy.                   
              |       | A write to this register clears the counter and also the EVENT_OVERFLOW flag in FPGA_STATUS 
              |       | register.                                                                                   
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['BUSY_FLAGS']='''

    0x0178:    BUSY_FLAGS - Individual Busy Flags


        ------+-----------+--------------
          Bit | Name      | Description  
        ------+-----------+--------------
           06 | TMU_BUSY  | None         
        ------+-----------+--------------
           05 | DDR2_BUSY | None         
        ------+-----------+--------------
           04 | BLK4_BUSY | None         
        ------+-----------+--------------
           03 | BLK3_BUSY | None         
        ------+-----------+--------------
           02 | BLK2_BUSY | None         
        ------+-----------+--------------
           01 | BLK1_BUSY | None         
        ------+-----------+--------------
           00 | BLK0_BUSY | None         
        ------+-----------+-------------- 
'''

#################################################################################
registry['help']['reg']['CAPTURE_MEMORY_DATA']='''

    0x0290:    CAPTURE_MEMORY_DATA - Data in/out of the Capture DDR memory.


        ------+-----------+-----------------------------------------------------
          Bit | Name      | Description                                         
        ------+-----------+-----------------------------------------------------
        31:30 | M_MODE    | Measure MODE                                        
              |           | '00' = MV_DPS                                       
              |           | '01' = MI_DPS                                       
              |           | '10' = MI_PCL                                       
              |           | '11' = MV_PVM                                       
        ------+-----------+-----------------------------------------------------
        29:27 | RANGE     | DPS Range (IR6..IR0) / PCL_Connect_Mode / PVM Range 
              |           | MV_DPS                                              
              |           | MI_DPS                                              
              |           | MI_PCL                                              
              |           | MV_PVM                                              
              |           | 0 = +/-5V                                           
              |           | 0 = 5uA                                             
              |           | 0 = Disabled                                        
              |           | Bit[27] = 0 Range=6V                                
              |           | Bit[27] = 1 Range = 20V                             
              |           | 1 = +/- 10V                                         
              |           | 1 = 25uA                                            
              |           | 1 = Q2 Mode                                         
              |           | Bit[28] = 0 Normal                                  
              |           | Bit[28] = 1 NULL                                    
              |           | 2 = +/- 25V                                         
              |           | 2 = 250uA                                           
              |           | 2 = Q4_Low Mode                                     
              |           | Bit[29] = 0 Single                                  
              |           | Bit[29] = 1 AUTO_NULL                               
              |           | 3 = +/- 50V                                         
              |           | 3 = 2.5mA                                           
              |           | 3 = Q4_High Mode                                    
              |           | 4 = 25mA                                            
              |           | 5 = 500mA                                           
              |           | 6 = 1A                                              
        ------+-----------+-----------------------------------------------------
           26 | ADC_OVLD  | Flag (1=Overload)                                   
        ------+-----------+-----------------------------------------------------
           25 | ADC_ERROR | Occurred (Inconsistent parameters)                  
        ------+-----------+-----------------------------------------------------
           24 | PCL_ERROR | Measurement on a not connected channel              
        ------+-----------+-----------------------------------------------------
        23:00 | M_VAL     | Measured Value.                                     
        ------+-----------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLH_DAC']='''

    0x0564:    CLH_DAC - Range Independent IClamps (ICCH)


        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        31:00 | VAL   | Range Independent IClamps. 
              |       | Resolution 19.5nA          
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['CLL_DAC']='''

    0x0560:    CLL_DAC - Range Independent IClamps (ICCL)


        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        31:00 | VAL   | Range Independent IClamps. 
              |       | Resolution 19.5nA          
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_CAPTURE_POINTER']='''

    0x0280:    DDR_CAPTURE_POINTER - Memory Address  Select (Capture)


        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        15:00 | ADR   | Read Pointer in the Buffer 
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_SOURCE_POINTER']='''

    0x0200:    DDR_SOURCE_POINTER - Memory Address  Select


        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        15:00 | ADR   | Read Pointer in the Buffer 
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['DDR_STATUS']='''

    0x0204:    DDR_STATUS - DDR Status


        ------+--------------------+-------------------------
          Bit | Name               | Description             
        ------+--------------------+-------------------------
           24 | SRC_ERROR_WE       |                         
        ------+--------------------+-------------------------
           23 | SRC_OVERFLOW_WE    |                         
        ------+--------------------+-------------------------
           22 | CAP_WR_ERROR_WE    |                         
        ------+--------------------+-------------------------
           21 | CAP_WR_UNDERRUN_WE |                         
        ------+--------------------+-------------------------
           20 | WR_ERROR_WE        |                         
        ------+--------------------+-------------------------
           19 | WR_UNDERRUN_WE     |                         
        ------+--------------------+-------------------------
           18 | RD_ERROR_WE        |                         
        ------+--------------------+-------------------------
           17 | RD_OVERFLOW_WE     |                         
        ------+--------------------+-------------------------
           08 | SRC_ERROR          | Capture write error     
        ------+--------------------+-------------------------
           07 | SRC_OVERFLOW       | Capture write underrun  
        ------+--------------------+-------------------------
           06 | CAP_WR_ERROR       | Capture write error     
        ------+--------------------+-------------------------
           05 | CAP_WR_UNDERRUN    | Capture write underrun  
        ------+--------------------+-------------------------
           04 | WR_ERROR           | Write error occurred    
        ------+--------------------+-------------------------
           03 | WR_UNDERRUN        | Write underrun occurred 
        ------+--------------------+-------------------------
           02 | RD_ERROR           | Read error occurred     
        ------+--------------------+-------------------------
           01 | RD_OVERFLOW        | Read overflow occurred  
        ------+--------------------+-------------------------
           00 | BUSY               | Busy                    
        ------+--------------------+------------------------- 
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
registry['help']['reg']['DPS_ADC_CONFIG']='''

    0x0180:    DPS_ADC_CONFIG - Configures the Segment Wide Settings for the DPS ADC


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        18:16 | OS_WE |              
        ------+-------+--------------
        02:00 | OS    | None         
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['DPS_ALARM_1']='''

    0x0140:    DPS_ALARM_1 - Level Ored Alarm Lines AD5560 Channels 31..0


        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        31:00 | ALM   | Alarm Lines for DPS31 thru DPS0 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['DPS_ALARM_2']='''

    0x0144:    DPS_ALARM_2 - Level Ored Alarm Lines AD5560 Channels 49..32


        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        07:00 | ALM   | Alarm Lines for DPS39 thru DPS32 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['DPS_MEASURE_CONFIG']='''

    0x0680:    DPS_MEASURE_CONFIG - Configuration of the DPS Measurements


        ------+------------------+---------------------------------------------------------------------------------
          Bit | Name             | Description                                                                     
        ------+------------------+---------------------------------------------------------------------------------
           31 | STORE_ALL_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        27:24 | AVG_COUNT_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        23:16 | SAMPLE_PERIOD_WE |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
           15 | STORE_ALL        | 0 = Average the measurement do the Offset/Gain Calculation and store the result 
              |                  | 1 = No Averaging (Store every sample 24-Bits) = No Offset/Gain correction.      
        ------+------------------+---------------------------------------------------------------------------------
        11:08 | AVG_COUNT        | Average Count Used                                                              
              |                  | 0 = Single Sample                                                               
              |                  | 1 = 2 Samples                                                                   
              |                  | 2 = 4 Samples                                                                   
              |                  | 3 = 8 Samples                                                                   
              |                  | 15 = 32768 Samples                                                              
        ------+------------------+---------------------------------------------------------------------------------
        07:00 | SAMPLE_PERIOD    | Sample Period (OS[2:0] != 0) TCYCLE                                             
              |                  | 0 = (2OS[2:0])*5uS+0uS/Sample                                                   
              |                  | 1 = (2OS[2:0])*5uS+0.96uS/Sample                                                
              |                  | 2 = (2OS[2:0])*5uS+1.92uS/Sample                                                
              |                  | 3 = (2OS[2:0])*5uS+2.88uS/Sample                                                
              |                  | ..                                                                              
              |                  | ..                                                                              
              |                  | 253 = (2OS[2:0])*5uS+242uS/Sample = 4.12kS/s                                    
              |                  | 254 = (2OS[2:0])*5uS+244uS/Sample = 4.10kS/s                                    
              |                  | 255 = (2OS[2:0])*5uS+245uS/Sample = 4.08kS/s                                    
              |                  | If  OS[2:0]==0 the Sample Period is 10uS+Bit[7:0]*0.96uS                        
        ------+------------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DPS_SETTLING_DELAY']='''

    0x0684:    DPS_SETTLING_DELAY - Settling time of the DPS Measurement


        ------+----------+-------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                         
        ------+----------+-------------------------------------------------------------------------------------
           24 | RANGE_WE |                                                                                     
        ------+----------+-------------------------------------------------------------------------------------
        23:16 | DELAY_WE |                                                                                     
        ------+----------+-------------------------------------------------------------------------------------
           08 | RANGE    | 0=5V, 1=10V Range                                                                   
              |          | A change of this field creates an extra delay of 172uS in the first ADC Conversion. 
        ------+----------+-------------------------------------------------------------------------------------
        07:00 | DELAY    | Bit*Sample Period                                                                   
              |          | Control bits - 7:0                                                                  
        ------+----------+------------------------------------------------------------------------------------- 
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
registry['help']['reg']['EVENTS_SKIPPED']='''

    0x0540:    EVENTS_SKIPPED - Number of events that are skipped.


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        15:00 | FAIL  | Number of Events that are skipped because the Event Handler in the FW was Busy.             
              |       | A write to this register clears the counter and also the EVENT_OVERFLOW flag in FPGA_STATUS 
              |       | register.                                                                                   
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['EVENT_TIMER']='''

    0x0160:    EVENT_TIMER - This timer generates events that can initiate a Wave/Measurement.


        ------+-------+-------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                         
        ------+-------+-------------------------------------------------------------------------------------
        31:00 | VAL   | This timer generates events that can initiate a Wave/Measurement.                   
              |       | 32 bits x 20ns = 85.9 S                                                             
              |       | The timer value must be bigger than 5.12uS (0xFF) or else the timer is not started. 
        ------+-------+------------------------------------------------------------------------------------- 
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
registry['help']['reg']['FORCE_EVENTS_CONFIG']='''

    0x0610:    FORCE_EVENTS_CONFIG - Wave Event Configuration


        ------+-------------+---------------------------------------------------------
          Bit | Name        | Description                                             
        ------+-------------+---------------------------------------------------------
           24 | EVNT1_EN_WE |                                                         
        ------+-------------+---------------------------------------------------------
        23:21 | EVNT1_NO_WE |                                                         
        ------+-------------+---------------------------------------------------------
           20 | EVNT_EN_WE  |                                                         
        ------+-------------+---------------------------------------------------------
        19:16 | EVNT_NO_WE  |                                                         
        ------+-------------+---------------------------------------------------------
           08 | EVNT1_EN    | Enable Events (Used for starting the wave by a trigger) 
        ------+-------------+---------------------------------------------------------
        07:05 | EVNT1_NO    | Wave Enable Events                                      
              |             | 7..0   Event coming from the Segbus Interface           
        ------+-------------+---------------------------------------------------------
           04 | EVNT_EN     | Enable Wave Events                                      
        ------+-------------+---------------------------------------------------------
        03:00 | EVNT_NO     | FV/FI Event No                                          
              |             | 8       Event coming from the Internal Timer            
              |             | 7..0   Event coming from the Segbus Interface           
        ------+-------------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FPGA_BUILD_DATE']='''

    0x0104:    FPGA_BUILD_DATE - DPS Generation Date (Reserved for Debug Only)


        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        23:16 | YEAR  | Major version number 
        ------+-------+----------------------
        15:08 | MONTH | Minor version number 
        ------+-------+----------------------
        07:00 | DAY   | Revision number      
        ------+-------+---------------------- 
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
registry['help']['reg']['FPGA_STATUS']='''

    0x0110:    FPGA_STATUS - HAWK Status (Read Only)


        ------+---------------------+-------------------------------------------------------------------------------------------------
          Bit | Name                | Description                                                                                     
        ------+---------------------+-------------------------------------------------------------------------------------------------
           26 | PWR_OVLD_LATCHED_WE |                                                                                                 
        ------+---------------------+-------------------------------------------------------------------------------------------------
           20 | DPS_FULL_WE         |                                                                                                 
        ------+---------------------+-------------------------------------------------------------------------------------------------
           19 | EVNT_OVLD_WE        |                                                                                                 
        ------+---------------------+-------------------------------------------------------------------------------------------------
           12 | MULTI_MEAS_BUSY     | This bit indicates that a sequence of measurements are busy.                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------
           11 | WAVE_BUSY           | This bit indicates that a Wave is busy                                                          
        ------+---------------------+-------------------------------------------------------------------------------------------------
           10 | PWR_OVLD_LATCHED    | This is the latched version of PWR_OVLD (bit5).                                                 
              |                     | I must be cleared with a write to this bit.                                                     
        ------+---------------------+-------------------------------------------------------------------------------------------------
           09 | DDR2_HF             | DDR2 FIFO Half Full                                                                             
        ------+---------------------+-------------------------------------------------------------------------------------------------
           08 | DDR2_RW_ERR         | DDR2 read/write Error                                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------
           07 | PCL_ALM             | PCL Alarm                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------
           06 | DPS_ALM             | DPS Alarm                                                                                       
        ------+---------------------+-------------------------------------------------------------------------------------------------
           05 | PWR_OVLD            | Current Power Overload Error                                                                    
        ------+---------------------+-------------------------------------------------------------------------------------------------
           04 | DPS_FULL            | DPS fifo overflow                                                                               
        ------+---------------------+-------------------------------------------------------------------------------------------------
           03 | EVNT_OVLD           | Event Overflow                                                                                  
        ------+---------------------+-------------------------------------------------------------------------------------------------
           02 | TMU_BSY             | This is a OR function of the TMU_LB_FREQ_CSR.BSY, TSU_LB_CSR.WT, TSU_LB_Mode.Busy[all channels] 
              |                     | and if one of the TMU Gates are open.                                                           
        ------+---------------------+-------------------------------------------------------------------------------------------------
           01 | DPS_BSY             | DPS Busy                                                                                        
        ------+---------------------+-------------------------------------------------------------------------------------------------
           00 | MOD_BSY             | Module Busy (overall)                                                                           
        ------+---------------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['GATE_EVENT_CONFIG']='''

    0x0624:    GATE_EVENT_CONFIG - Gate Event Selection


        ------+------------+-------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                               
        ------+------------+-------------------------------------------------------------------------------------------
        31:20 | M_CNT_WE   |                                                                                           
        ------+------------+-------------------------------------------------------------------------------------------
           19 | EVNT_EN_WE |                                                                                           
        ------+------------+-------------------------------------------------------------------------------------------
        18:16 | EVNT_NO_WE |                                                                                           
        ------+------------+-------------------------------------------------------------------------------------------
        15:04 | M_CNT      | Measurement Counter (Used for Event triggered measurements (0=Endless))                   
              |            | (Maximal 4k Samples else endless)                                                         
        ------+------------+-------------------------------------------------------------------------------------------
           03 | EVNT_EN    | Enable Gate Events (A write to this bit Enables the Gate Event). This bit is cleared when 
              |            | an event occurs. This means that the Gate Event is a one-shot occurrence.                 
        ------+------------+-------------------------------------------------------------------------------------------
        02:00 | EVNT_NO    | 7..0   Event coming from the Segbus Interface                                             
        ------+------------+------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['MEASURED_VALUE']='''

    0x0628:    MEASURED_VALUE - Measured Value


        ------+-----------+-----------------------------------------------------
          Bit | Name      | Description                                         
        ------+-----------+-----------------------------------------------------
        31:30 | M_MODE    | Measure MODE                                        
              |           | '00' = MV_DPS                                       
              |           | '01' = MI_DPS                                       
              |           | '10' = MI_PCL                                       
              |           | '11' = MV_PVM                                       
        ------+-----------+-----------------------------------------------------
        29:27 | RANGE     | DPS Range (IR6..IR0) / PCL_Connect_Mode / PVM Range 
              |           | MV_DPS                                              
              |           | MI_DPS                                              
              |           | MI_PCL                                              
              |           | MV_PVM                                              
              |           | 0 = +/-5V                                           
              |           | 0 = 5uA                                             
              |           | 0 = Disabled                                        
              |           | Bit[27] = 0 Range=6V                                
              |           | Bit[27] = 1 Range = 20V                             
              |           | 1 = +/- 10V                                         
              |           | 1 = 25uA                                            
              |           | 1 = Q2 Mode                                         
              |           | Bit[28] = 0 Normal                                  
              |           | Bit[28] = 1 NULL                                    
              |           | 2 = +/- 25V                                         
              |           | 2 = 250uA                                           
              |           | 2 = Q4_Low Mode                                     
              |           | Bit[29] = 0 Single                                  
              |           | Bit[29] = 1 AUTO_NULL                               
              |           | 3 = +/- 50V                                         
              |           | 3 = 2.5mA                                           
              |           | 3 = Q4_High Mode                                    
              |           | 4 = 25mA                                            
              |           | 5 = 500mA                                           
              |           | 6 = 1A                                              
        ------+-----------+-----------------------------------------------------
           26 | ADC_OVLD  | Flag (1=Overload)                                   
        ------+-----------+-----------------------------------------------------
           24 | PCL_ERROR | Measurement on a not connected channel              
        ------+-----------+-----------------------------------------------------
        23:00 | M_VAL     | Measured Value.                                     
        ------+-----------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEASURE_EVENTS_CONFIG']='''

    0x0638:    MEASURE_EVENTS_CONFIG - Event Control for the Measurements


        ------+---------------+-----------------------------------------------
          Bit | Name          | Description                                   
        ------+---------------+-----------------------------------------------
           30 | PVM_ENABLE_WE |                                               
        ------+---------------+-----------------------------------------------
        29:26 | PVM_WE        |                                               
        ------+---------------+-----------------------------------------------
           25 | PCL_ENABLE_WE |                                               
        ------+---------------+-----------------------------------------------
        24:21 | PCL_WE        |                                               
        ------+---------------+-----------------------------------------------
           20 | DPS_ENABLE_WE |                                               
        ------+---------------+-----------------------------------------------
        19:16 | DPS_WE        |                                               
        ------+---------------+-----------------------------------------------
           14 | PVM_ENABLE    | Enable Measure Event PVM                      
        ------+---------------+-----------------------------------------------
        13:10 | PVM           | (AD7691 PVM)                                  
              |               | 8       Event coming from the Internal Timer  
              |               | 7..0   Event coming from the Segbus Interface 
        ------+---------------+-----------------------------------------------
           09 | PCL_ENABLE    | Enable Measure Event PCL                      
        ------+---------------+-----------------------------------------------
        08:05 | PCL           | (AD7606-4 PCL)                                
              |               | 8       Event coming from the Internal Timer  
              |               | 7..0   Event coming from the Segbus Interface 
        ------+---------------+-----------------------------------------------
           04 | DPS_ENABLE    | Enable Measure Event DPS                      
        ------+---------------+-----------------------------------------------
        03:00 | DPS           | MV/MI  Event No (AD7608 DPS)                  
              |               | 8       Event coming from the Internal Timer  
              |               | 7..0   Event coming from the Segbus Interface 
        ------+---------------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEASURE_EVENTS_COUNT']='''

    0x063C:    MEASURE_EVENTS_COUNT - Measure Event Counter


        ------+----------+-----------------------------------------------------
          Bit | Name     | Description                                         
        ------+----------+-----------------------------------------------------
           15 | GATE_EN  | Gate Enabled for Measurements                       
        ------+----------+-----------------------------------------------------
           14 | LOOP     | Endless Measure Loop (GATE_EVENT_CONFIG.M_CNT==000) 
        ------+----------+-----------------------------------------------------
        11:00 | LOOP_CNT | Counts the Number of measurements occurred.         
              |          | When LOOP==1 (Endless) the LOOP_CNT=0x000           
        ------+----------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MEAS_BUF_POINTER']='''

    0x0630:    MEAS_BUF_POINTER - Measurement Buffer Pointer


        ------+----------+-------------------------------------------------------------
          Bit | Name     | Description                                                 
        ------+----------+-------------------------------------------------------------
           16 | OVERFLOW | Overflow Bit (Set when buffer full)                         
        ------+----------+-------------------------------------------------------------
        15:00 | POINTER  | Pointer to the first empty place in the buffer (Size = 64k) 
        ------+----------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL0_CONFIG']='''

    0x0790:    PCL0_CONFIG - Configure the PCL with this bitwise setting (Debug Only)

        Note1: The read on this register returns the last write on this register. The actual values can be read on registers PORT_EXP1..2

        ------+------------+--------------
          Bit | Name       | Description  
        ------+------------+--------------
           28 | LO_CON_WE  |              
        ------+------------+--------------
           27 | HI_CON_WE  |              
        ------+------------+--------------
           26 | LO_EN_WE   |              
        ------+------------+--------------
           25 | HI_EN_WE   |              
        ------+------------+--------------
           24 | SEL_Q4_WE  |              
        ------+------------+--------------
        23:20 | CON_SNS_WE |              
        ------+------------+--------------
        19:16 | CON_FRC_WE |              
        ------+------------+--------------
           12 | LO_CON     | None         
        ------+------------+--------------
           11 | HI_CON     | None         
        ------+------------+--------------
           10 | LO_EN      | None         
        ------+------------+--------------
           09 | HI_EN      | None         
        ------+------------+--------------
           08 | SEL_Q4     | None         
        ------+------------+--------------
        07:04 | CON_SNS    | None         
        ------+------------+--------------
        03:00 | CON_FRC    | None         
        ------+------------+-------------- 
'''

#################################################################################
registry['help']['reg']['PCL1_CONFIG']='''

    0x0794:    PCL1_CONFIG - Configure the PCL with this bitwise setting (Debug Only)

        Note1: The read on this register returns the last write on this register. The actual values can be read on registers PORT_EXP1..2

        ------+------------+--------------
          Bit | Name       | Description  
        ------+------------+--------------
           28 | LO_CON_WE  |              
        ------+------------+--------------
           27 | HI_CON_WE  |              
        ------+------------+--------------
           26 | LO_EN_WE   |              
        ------+------------+--------------
           25 | HI_EN_WE   |              
        ------+------------+--------------
           24 | SEL_Q4_WE  |              
        ------+------------+--------------
        23:20 | CON_SNS_WE |              
        ------+------------+--------------
        19:16 | CON_FRC_WE |              
        ------+------------+--------------
           12 | LO_CON     | None         
        ------+------------+--------------
           11 | HI_CON     | None         
        ------+------------+--------------
           10 | LO_EN      | None         
        ------+------------+--------------
           09 | HI_EN      | None         
        ------+------------+--------------
           08 | SEL_Q4     | None         
        ------+------------+--------------
        07:04 | CON_SNS    | None         
        ------+------------+--------------
        03:00 | CON_FRC    | None         
        ------+------------+-------------- 
'''

#################################################################################
registry['help']['reg']['PCL_ADC_CONFIG']='''

    0x0184:    PCL_ADC_CONFIG - Configures the Segment Wide Settings for the PCL ADC


        ------+----------+--------------
          Bit | Name     | Description  
        ------+----------+--------------
           19 | RANGE_WE |              
        ------+----------+--------------
        18:16 | OS_WE    |              
        ------+----------+--------------
           03 | RANGE    | None         
        ------+----------+--------------
        02:00 | OS       | None         
        ------+----------+-------------- 
'''

#################################################################################
registry['help']['reg']['PCL_ALARM']='''

    0x0148:    PCL_ALARM - Level Alarm Lines PCL 9..0


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
           09 | ALM9  | Alarm PCL 9  
        ------+-------+--------------
           08 | ALM8  | Alarm PCL 8  
        ------+-------+--------------
           07 | ALM7  | Alarm PCL 7  
        ------+-------+--------------
           06 | ALM6  | Alarm PCL 6  
        ------+-------+--------------
           05 | ALM5  | Alarm PCL 5  
        ------+-------+--------------
           04 | ALM4  | Alarm PCL 4  
        ------+-------+--------------
           03 | ALM3  | Alarm PCL 3  
        ------+-------+--------------
           02 | ALM2  | Alarm PCL 2  
        ------+-------+--------------
           01 | ALM1  | Alarm PCL 1  
        ------+-------+--------------
           00 | ALM0  | Alarm PCL 0  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['PCL_CONNECT']='''

    0x0788:    PCL_CONNECT - Control Connect Modes


        ------+-------------+-----------------------------------------------------------------------------
          Bit | Name        | Description                                                                 
        ------+-------------+-----------------------------------------------------------------------------
           21 | ENABLE_WE   |                                                                             
        ------+-------------+-----------------------------------------------------------------------------
           20 | CON_SNS_WE  |                                                                             
        ------+-------------+-----------------------------------------------------------------------------
           19 | CON_FRC_WE  |                                                                             
        ------+-------------+-----------------------------------------------------------------------------
           18 | CONNECT_WE  |                                                                             
        ------+-------------+-----------------------------------------------------------------------------
        17:16 | PCL_MODE_WE |                                                                             
        ------+-------------+-----------------------------------------------------------------------------
        11:08 | PCL_SEL     | PCL Connection Selection (GATE_PCL resources).                              
        ------+-------------+-----------------------------------------------------------------------------
           05 | ENABLE      | 0 = Disable the LT1970A                                                     
              |             | 1 = Enable the LT1970A (Power Calculation is done)                          
        ------+-------------+-----------------------------------------------------------------------------
           04 | CON_SNS     | Connect the PCL to the DUT (CON_SNS=1). Only one resource can be connected. 
              |             | Control bits - resource                                                     
        ------+-------------+-----------------------------------------------------------------------------
           03 | CON_FRC     | Connect the PCL to the DUT (CON_FRC=1). Only one resource can be connected. 
              |             | Control bits - resource                                                     
        ------+-------------+-----------------------------------------------------------------------------
           02 | CONNECT     | Connect/Disconnect the PCL                                                  
              |             | The connect configuration depends on the CON_STAT configuration.            
              |             | CONNECT                                                                     
              |             | CON_STAT                                                                    
              |             | LO_CON                                                                      
              |             | HI_CON                                                                      
        ------+-------------+-----------------------------------------------------------------------------
        01:00 | PCL_MODE    | 0 = Disabled (Disable the LT1970A , SEL_Q4=0)                               
              |             | 1 = Q2 Load Enabled (SEL_Q4=0)                                              
              |             | 2 = Q4 Low current Enabled (SEL_Q4=1)                                       
              |             | 3 = Q4 High current Enabled  (SEL_Q4=1)                                     
        ------+-------------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_INTERNAL']='''

    0x064C:    PCL_INTERNAL - Internal use only


        ------+-------------+--------------------------------------------
          Bit | Name        | Description                                
        ------+-------------+--------------------------------------------
           18 | CON_PCL_WE  |                                            
        ------+-------------+--------------------------------------------
        17:16 | CON_STAT_WE |                                            
        ------+-------------+--------------------------------------------
           02 | CON_PCL     | Connect PCL (Only 1 of 4 can be connected) 
        ------+-------------+--------------------------------------------
        01:00 | CON_STAT    | 0 = Disabled                               
              |             | 1 = Q2 Load Enabled                        
              |             | 2 = Q4 Low current Enabled                 
              |             | 3 = Q4 High current Enabled                
        ------+-------------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_LEV_GAIN']='''

    0x0668:    PCL_LEV_GAIN - Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | VAL   | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0) 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_LEV_OFFSET']='''

    0x066C:    PCL_LEV_OFFSET - 0x7FFF = 9.8V, 0x8000 = -9.8V (Resolution = 0.3mV)


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        15:00 | VAL   | None         
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['PCL_MEASURE_CONFIG']='''

    0x0780:    PCL_MEASURE_CONFIG - Control the Measurement Configuration


        ------+------------------+---------------------------------------------------------------------------------
          Bit | Name             | Description                                                                     
        ------+------------------+---------------------------------------------------------------------------------
           31 | STORE_ALL_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        27:24 | AVG_COUNT_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        23:16 | SAMPLE_PERIOD_WE |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
           15 | STORE_ALL        | 0 = Average the measurement do the Offset/Gain Calculation and store the result 
              |                  | 1 = No Averaging (Store every sample 16-Bits) = No Offset/Gain correction.      
        ------+------------------+---------------------------------------------------------------------------------
        11:08 | AVG_COUNT        | Average Count Used                                                              
              |                  | 0 = Single Sample                                                               
              |                  | 1 = 2 Samples                                                                   
              |                  | 2 = 4 Samples                                                                   
              |                  | 3 = 8 Samples                                                                   
              |                  | 15 = 32768 Samples                                                              
        ------+------------------+---------------------------------------------------------------------------------
        07:00 | SAMPLE_PERIOD    | Sample Period                                                                   
              |                  | 0 = (2OS[2:0])*5uS+0uS/Sample                                                   
              |                  | 1 = (2OS[2:0])*5uS+1uS/Sample                                                   
              |                  | 2 = (2OS[2:0]])*5uS+2uS/Sample                                                  
              |                  | 3 = (2OS[2:0]])*5uS+3uS/Sample                     ..                           
              |                  | ..                                                                              
              |                  | 253 (2OS[2:0])*5uS+253uS/Sample = 3.95kS/s                                      
              |                  | 254 = (2OS[2:0])*5uS+254uS/Sample = 3.86kS/s                                    
              |                  | 255 = (2OS[2:0])*5uS+255uS/Sample = 3.84kS/s                                    
              |                  | If  OS[2:0]==0 the Sample Period is 10uS+Bit[7:0]*0.96uS                        
        ------+------------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_Q2_GAIN']='''

    0x0650:    PCL_Q2_GAIN - Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | VAL   | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0) 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_Q2_OFFSET']='''

    0x0654:    PCL_Q2_OFFSET - 0x7FFF = +500mA,  0x8000 = -500mA


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        15:00 | VAL   | 0x7FFF = +500mA,  0x8000 = -500mA 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_Q4_HI_GAIN']='''

    0x0660:    PCL_Q4_HI_GAIN - Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | VAL   | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0) 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_Q4_HI_OFFSET']='''

    0x0664:    PCL_Q4_HI_OFFSET - 0x7FFF = +500mA,  0x8000 = -500mA


        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        15:00 | VAL   | 0x7FFF = +1000mA,  0x8000 = -1000mA 
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_Q4_LO_GAIN']='''

    0x0658:    PCL_Q4_LO_GAIN - Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | VAL   | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0) 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_Q4_LO_OFFSET']='''

    0x065C:    PCL_Q4_LO_OFFSET - 0x7FFF = +500mA,  0x8000 = -500mA


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        15:00 | VAL   | 0x7FFF = +500mA,  0x8000 = -500mA 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_SETTLING_DELAY']='''

    0x0784:    PCL_SETTLING_DELAY - ADC Settling Delay = Bit[7:0]*Sample Period


        ------+--------+----------------------------------------
          Bit | Name   | Description                            
        ------+--------+----------------------------------------
        23:16 | VAL_WE |                                        
        ------+--------+----------------------------------------
        07:00 | VAL    | ADC Settling Delay = Bit*Sample Period 
              |        | Control bits - 7:0                     
        ------+--------+---------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_SET_CURRENT']='''

    0x0640:    PCL_SET_CURRENT - Current setting of the PCL


        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        15:00 | VAL   | Current setting of the PCL                           
              |       | 1LSB is 1,1A/65535 for the all Modes.   (~17uA/Step) 
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PCL_SET_LEVEL']='''

    0x0644:    PCL_SET_LEVEL - Voltage Level of the PCL


        ------+-------+------------------------------------------------
          Bit | Name  | Description                                    
        ------+-------+------------------------------------------------
        15:00 | VAL   | Voltage Level setting of the PCL               
              |       | 1LSB is SPAN/65535 for the all Modes (=300uV). 
              |       | The SPAN is from -3.07V .. 16.58V = 19.66V     
        ------+-------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PCL_STATUS']='''

    0x078C:    PCL_STATUS - PCL Alarm and Connect States

        PCL_STATUS bits[4:0] are latched bits and must be cleared. The other 4 bits [8:5] are the actual levels on these pins.

        ------+--------------+-----------------------------------------------------
          Bit | Name         | Description                                         
        ------+--------------+-----------------------------------------------------
           20 | TSD_HI_WE    |                                                     
        ------+--------------+-----------------------------------------------------
           19 | TSD_LO_WE    |                                                     
        ------+--------------+-----------------------------------------------------
           17 | PCL_OVLD_WE  |                                                     
        ------+--------------+-----------------------------------------------------
           16 | ALM_WE       |                                                     
        ------+--------------+-----------------------------------------------------
           08 | TSD_HI_LEV   | Level Thermal Shutdown High Side PCL (inverted)     
        ------+--------------+-----------------------------------------------------
           07 | TSD_LO_LEV   | Level Thermal Shutdown Low Side PCL (inverted)      
        ------+--------------+-----------------------------------------------------
           05 | PCL_OLVD_LEV | Level of the PCL_OVLD pin                           
        ------+--------------+-----------------------------------------------------
           04 | TSD_HI       | Thermal Shutdown High Side PCL                      
              |              | Write a "1" to clear this bit                       
        ------+--------------+-----------------------------------------------------
           03 | TSD_LO       | Thermal Shutdown Low Side PCL                       
              |              | Write a "1" to clear this bit                       
        ------+--------------+-----------------------------------------------------
           01 | PCL_OVLD     | Overvoltage detected on the PCL                     
              |              | Write a "1" to clear this bit                       
        ------+--------------+-----------------------------------------------------
           00 | ALM          | Alarm (=Shutdown or VProt active) = causes Gate_OFF 
              |              | Write a "1" to clear this bit and the Alarm Flag    
        ------+--------------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_VPROT_POS_GAIN']='''

    0x0670:    PCL_VPROT_POS_GAIN - Max(0x8FFF) = *1.125,  Min(0x7000) = *0.875 (Default=1.0)


        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        15:00 | VAL   | Max(0x8FFF) = *1.125,  Min(0x7000) = *0.875 (Default=1.0)                   
              |       | The FW keeps the highest nibble of the gain on 0x8(>1) or 0x7(less than 1). 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PCL_VPROT_POS_OFFSET']='''

    0x0674:    PCL_VPROT_POS_OFFSET - 0x7FFF = +164mV,  0x8000 = -164mV


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        15:00 | VAL   | 0x7FFF = +164mV,  0x8000 = -164mV 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PORT_EXP1']='''

    0x07C0:    PORT_EXP1 - Readback Port Expander bits 0 thru 31


        ------+------------------+--------------
          Bit | Name             | Description  
        ------+------------------+--------------
           25 | PCL1_SEL_Q4      | None         
        ------+------------------+--------------
           24 | PCL1_HI_CON      | None         
        ------+------------------+--------------
           23 | PCL1_CON_FRC_CH0 | None         
        ------+------------------+--------------
           22 | PCL1_LO_CON      | None         
        ------+------------------+--------------
           21 | PCL0_HI_EN       | None         
        ------+------------------+--------------
           20 | PCL1_LO_EN       | None         
        ------+------------------+--------------
           19 | PCL0_HI_CON      | None         
        ------+------------------+--------------
           18 | PCL0_CON_FRC_CH2 | None         
        ------+------------------+--------------
           17 | PCL0_CON_FRC_CH1 | None         
        ------+------------------+--------------
           16 | PCL0_CON_FRC_CH3 | None         
        ------+------------------+--------------
           15 | PCL1_CON_FRC_CH1 | None         
        ------+------------------+--------------
           14 | PCL1_CON_FRC_CH2 | None         
        ------+------------------+--------------
           13 | PCL1_CON_SNS_CH1 | None         
        ------+------------------+--------------
           12 | PCL1_CON_SNS_CH0 | None         
        ------+------------------+--------------
           11 | PCL1_CON_SNS_CH2 | None         
        ------+------------------+--------------
           10 | PCL1_CON_FRC_CH3 | None         
        ------+------------------+--------------
           09 | PCL1_CON_SNS_CH3 | None         
        ------+------------------+--------------
           08 | PCL0_SEL_Q4      | None         
        ------+------------------+--------------
           07 | PCL0_LO_EN       | None         
        ------+------------------+--------------
           06 | PCL0_CON_SNS_CH2 | None         
        ------+------------------+--------------
           05 | PCL0_CON_SNS_CH3 | None         
        ------+------------------+--------------
           04 | PCL0_CON_SNS_CH1 | None         
        ------+------------------+--------------
           03 | PCL0_CON_SNS_CH0 | None         
        ------+------------------+--------------
           02 | PCL0_LO_CON      | None         
        ------+------------------+--------------
           01 | PCL0_CON_FRC_CH0 | None         
        ------+------------------+--------------
           00 | PCL1_HI_EN       | None         
        ------+------------------+-------------- 
'''

#################################################################################
registry['help']['reg']['PORT_EXP2']='''

    0x07C8:    PORT_EXP2 - Readback Port Expander bits 32 thru 63


        ------+-------------+--------------------------------------------------------
          Bit | Name        | Description                                            
        ------+-------------+--------------------------------------------------------
        31:24 | CON_BP      | Connects the HI SENSE to the CBIT line                 
        ------+-------------+--------------------------------------------------------
        23:16 | CBIT        | Pulls the CBIT line with a 100Ohm resistor to GND      
        ------+-------------+--------------------------------------------------------
        15:08 | DPS_CON_CAL | Connects the Hi Force to the Calbus                    
        ------+-------------+--------------------------------------------------------
           07 | PVM_BYPASS3 | Connects the Sense en DGS from Channel 3 to the Calbus 
        ------+-------------+--------------------------------------------------------
           06 | PVM_BYPASS6 | None                                                   
        ------+-------------+--------------------------------------------------------
           05 | PVM_BYPASS4 | None                                                   
        ------+-------------+--------------------------------------------------------
           04 | PVM_BYPASS7 | None                                                   
        ------+-------------+--------------------------------------------------------
           03 | PVM_BYPASS1 | None                                                   
        ------+-------------+--------------------------------------------------------
           02 | PVM_BYPASS0 | None                                                   
        ------+-------------+--------------------------------------------------------
           01 | PVM_BYPASS2 | None                                                   
        ------+-------------+--------------------------------------------------------
           00 | PVM_BYPASS5 | None                                                   
        ------+-------------+-------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PVM_LOOP_DATA']='''

    0x0708:    PVM_LOOP_DATA - This data is returned as measured data from the ADC


        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        20:00 | VAL   | This data is returned as measured data from the ADC 
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PVM_MEASURE_CONFIG']='''

    0x0700:    PVM_MEASURE_CONFIG - Configuration of the PVM Measurements


        ------+------------------+----------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                        
        ------+------------------+----------------------------------------------------------------------------------------------------
           31 | STORE_ALL_WE     |                                                                                                    
        ------+------------------+----------------------------------------------------------------------------------------------------
           30 | LOOPBACK_WE      |                                                                                                    
        ------+------------------+----------------------------------------------------------------------------------------------------
           29 | NULL_WE          |                                                                                                    
        ------+------------------+----------------------------------------------------------------------------------------------------
           28 | AUTO_NULL_WE     |                                                                                                    
        ------+------------------+----------------------------------------------------------------------------------------------------
        27:24 | AVG_COUNT_WE     |                                                                                                    
        ------+------------------+----------------------------------------------------------------------------------------------------
        23:16 | SAMPLE_PERIOD_WE |                                                                                                    
        ------+------------------+----------------------------------------------------------------------------------------------------
           15 | STORE_ALL        | 0 = Average the measurement do the Offset/Gain Calculation and store the result                    
              |                  | 1 = No Averaging (Store every sample 18-Bits) = No Offset/Gain correction.                         
        ------+------------------+----------------------------------------------------------------------------------------------------
           14 | LOOPBACK         | 0 = Normal Operation                                                                               
              |                  | 1 = Data from reg 0x708 is looped through the ADC                                                  
        ------+------------------+----------------------------------------------------------------------------------------------------
           13 | NULL             | 0 = Normal Operation                                                                               
              |                  | 1 = NULL measurement                                                                               
        ------+------------------+----------------------------------------------------------------------------------------------------
           12 | AUTO_NULL        | 0 = Single Measurement                                                                             
              |                  | 1 = Automatic NULL Measurement. First the NULL measurement is done and then the actual measurement 
              |                  | is done. The NULL measurement generates a new offset that can be used during the second            
              |                  | measurement.                                                                                       
        ------+------------------+----------------------------------------------------------------------------------------------------
        11:08 | AVG_COUNT        | Average Count Used                                                                                 
              |                  | 0 = Single Sample                                                                                  
              |                  | 1 = 2 Samples                                                                                      
              |                  | 2 = 4 Samples                                                                                      
              |                  | 3 = 8 Samples                                                                                      
              |                  | 15 = 32768 Samples                                                                                 
        ------+------------------+----------------------------------------------------------------------------------------------------
        07:00 | SAMPLE_PERIOD    | Sample Period                                                                                      
              |                  | 0 = 0+4uS/Sample = 250kS/s                                                                         
              |                  | 1 = 1+4uS/Sample = 200kS/s                                                                         
              |                  | 2 = 2+4uS/Sample = 166kS/s                                                                         
              |                  | 3 = 3+4uS/Sample = 143kS/s                                                                         
              |                  | ..                                                                                                 
              |                  | ..                                                                                                 
              |                  | 253 = 253 + 4uS/Sample = 3.89kS/s                                                                  
              |                  | 254 = 254 + 4uS/Sample = 3.88kS/s                                                                  
              |                  | 255 = 255 + 4uS/Sample = 3.86kS/s                                                                  
        ------+------------------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PVM_SETTLING_DELAY']='''

    0x0704:    PVM_SETTLING_DELAY - Settling delay of the PVM Measurements


        ------+----------+--------------------------------------------------------------
          Bit | Name     | Description                                                  
        ------+----------+--------------------------------------------------------------
           25 | MANU_WE  |                                                              
        ------+----------+--------------------------------------------------------------
           24 | RANGE_WE |                                                              
        ------+----------+--------------------------------------------------------------
        23:16 | VAL_WE   |                                                              
        ------+----------+--------------------------------------------------------------
           09 | MANU     | The switching of the PVM_BYPASS is controlled manual.        
              |          | 0 = The Firmware switches automatically between DPS Channels 
              |          | 1 = The Firmware leaves the settings of the MAX4648 intact.  
        ------+----------+--------------------------------------------------------------
           08 | RANGE    | Level of the Range pin on the PVM module.                    
              |          | 0 = 6V Range                                                 
              |          | 1= 20V Range                                                 
        ------+----------+--------------------------------------------------------------
        07:00 | VAL      | ADC Settling Delay = Bit*Sample Period*16                    
              |          | Control bits - 7:0                                           
        ------+----------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_BLK0']='''

    0x0300:    PWR_BLK0 - Total power of Block 0 in the FPGA


        ------+-------+----------------------------------------------------------------------------
          Bit | Name  | Description                                                                
        ------+-------+----------------------------------------------------------------------------
        15:00 | VAL   | This register show the power used by block 0 in the FPGA (Resolution 0.1W) 
        ------+-------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_BLK1']='''

    0x0304:    PWR_BLK1 - Total power of Block 1 in the FPGA


        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        15:00 | VAL   | This register show the power used by block 1 in the FPGA. (Resolution 0.1W) 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_BLK2']='''

    0x0308:    PWR_BLK2 - Total power of Block 2 in the FPGA


        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        15:00 | VAL   | This register show the power used by block 2 in the FPGA. (Resolution 0.1W) 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_BLK3']='''

    0x030C:    PWR_BLK3 - Total power of Block 3 in the FPGA


        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        15:00 | VAL   | This register show the power used by block 3 in the FPGA. (Resolution 0.1W) 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_BLK4']='''

    0x0310:    PWR_BLK4 - Total power of Block 4 in the FPGA


        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        15:00 | VAL   | This register show the power used by block 4 in the FPGA. (Resolution 0.1W) 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_CUR_FPGA']='''

    0x0314:    PWR_CUR_FPGA - Total power of the Current FPGA


        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        15:00 | VAL   | This register show the power used in this FPGA. (Resolution 0.1W) 
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_LIMIT']='''

    0x0324:    PWR_LIMIT - Maximum Power that allowed (Resolution 0.1W)


        ------+-------+-------------------------------------------------------------------------------
          Bit | Name  | Description                                                                   
        ------+-------+-------------------------------------------------------------------------------
        15:00 | VAL   | Maximum Power that is allowed on this board (default 240W). (Resolution 0.1W) 
        ------+-------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_LIMIT_CODE']='''

    0x0320:    PWR_LIMIT_CODE - Code that must be written before the PWR_LIMIT can be adjusted


        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        15:00 | VAL   | Code to modify the PWR LIMIT (16'h8024) 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PWR_OTHER_FPGA']='''

    0x0318:    PWR_OTHER_FPGA - Total power of the Next FPGA


        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        15:00 | VAL   | This register show the power used in the other FPGA. (Resolution 0.1W) 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['READ_HW_REGISTER']='''

    0x0570:    READ_HW_REGISTER - Bits[11:0] = Address to read out of the AD5560 chip


        ------+----------------------+-------------------------------------------------------------------------------------------------
          Bit | Name                 | Description                                                                                     
        ------+----------------------+-------------------------------------------------------------------------------------------------
           28 | BLK_SHADOW_UPDATE_WE |                                                                                                 
        ------+----------------------+-------------------------------------------------------------------------------------------------
        27:16 | ADDR_WE              |                                                                                                 
        ------+----------------------+-------------------------------------------------------------------------------------------------
           12 | BLK_SHADOW_UPDATE    | When this bit is set the shadow registers of the AD5560 are not updated in the                  
              |                      | FPGA (Used for debugging purposes). When this bit is set the read below (ADDR) is not executed. 
              |                      | This is only for the current read.                                                              
        ------+----------------------+-------------------------------------------------------------------------------------------------
        11:00 | ADDR                 | Address in the AD5560 to read.                                                                  
        ------+----------------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RESET_AD5560']='''

    0x0114:    RESET_AD5560 - Reset AD5560 Chips


        ------+----------+-----------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                             
        ------+----------+-----------------------------------------------------------------------------------------
           16 | RESET_WE |                                                                                         
        ------+----------+-----------------------------------------------------------------------------------------
           00 | RESET    | This bit generates a pulse of 100ns to reset all the AD5560 chips. After this reset the 
              |          | shadows are updated out of the AD5560 chips.                                            
        ------+----------+----------------------------------------------------------------------------------------- 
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

    0x0174:    SEG_DIAG - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        31:00 | VAL   | None         
        ------+-------+-------------- 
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
registry['help']['reg']['SOURCE_MEMORY_DATA']='''

    0x0210:    SOURCE_MEMORY_DATA - Data in/out of the Source DDR memory.


        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        31:00 | VAL   | Data in/out of the Source DDR memory. 
        ------+-------+--------------------------------------- 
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
registry['help']['reg']['START_MEASUREMENT']='''

    0x0620:    START_MEASUREMENT - Start Measurement


        ------+------------+--------------------------------------
          Bit | Name       | Description                          
        ------+------------+--------------------------------------
           19 | GATE_EN_WE |                                      
        ------+------------+--------------------------------------
           18 | PVM_WE     |                                      
        ------+------------+--------------------------------------
           17 | PCL_WE     |                                      
        ------+------------+--------------------------------------
           16 | DPS_WE     |                                      
        ------+------------+--------------------------------------
           03 | GATE_EN    | Open/Close the gate for the Triggers 
        ------+------------+--------------------------------------
           02 | PVM        | Start Measurement PVM                
        ------+------------+--------------------------------------
           01 | PCL        | Start Measurement PCL                
        ------+------------+--------------------------------------
           00 | DPS        | Start Measurement DPS                
        ------+------------+-------------------------------------- 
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
registry['help']['reg']['SWITCH_CONTROL']='''

    0x056C:    SWITCH_CONTROL - Controls the extra switches for the 24-Channel board.


        ------+------------+--------------------------------------------------------
          Bit | Name       | Description                                            
        ------+------------+--------------------------------------------------------
           21 | BYPASS_WE  |                                                        
        ------+------------+--------------------------------------------------------
           20 | CBIT_WE    |                                                        
        ------+------------+--------------------------------------------------------
           19 | CAL_MOS_WE |                                                        
        ------+------------+--------------------------------------------------------
           17 | CON_PVM_WE |                                                        
        ------+------------+--------------------------------------------------------
           05 | BYPASS     | Open/Close the ByPass Switches                         
              |            | 0=Open                                                 
              |            | 1=Closed                                               
        ------+------------+--------------------------------------------------------
           04 | CBIT       | Open/Close the CBit Switches                           
              |            | 0=Open                                                 
              |            | 1=Closed                                               
        ------+------------+--------------------------------------------------------
           03 | CAL_MOS    | Connect the Force pin to the Calbus (SYS_FRC)          
        ------+------------+--------------------------------------------------------
           01 | CON_PVM    | Connects the DUTGND (AD5560) to the SYS_DGS (AD5560).  
              |            | Connects pin 40 to pin 43 of the AD5560 and            
              |            | Connects the SENSE (AD5560) to the SYS_SENSE (AD5560). 
              |            | Connects pin 29 to pin 41 of the AD5560                
        ------+------------+-------------------------------------------------------- 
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
registry['help']['reg']['TEST_REG']='''

    0x0170:    TEST_REG - None


        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        31:00 | VAL   | None         
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['TMU_LB_FREQ_CSR']='''

    0x0800:    TMU_LB_FREQ_CSR - Frequency measurement control


        ------+--------------------+---------------------------------------------------------------------------------
          Bit | Name               | Description                                                                     
        ------+--------------------+---------------------------------------------------------------------------------
        31:29 | MB                 | Mask Bits                                                                       
        ------+--------------------+---------------------------------------------------------------------------------
        28:27 | RESOURCE_TYPE_WE   |                                                                                 
        ------+--------------------+---------------------------------------------------------------------------------
        26:21 | RESOURCE_NUMBER_WE |                                                                                 
        ------+--------------------+---------------------------------------------------------------------------------
        20:18 | EN_WE              |                                                                                 
        ------+--------------------+---------------------------------------------------------------------------------
           15 | TMU_WRITE_ERROR    | This caused when try to configure the TMU when it is Busy (Cleared when read)   
        ------+--------------------+---------------------------------------------------------------------------------
        12:11 | RESOURCE_TYPE      | 0=CPOH, 1=TMU, 2=Event. 3=NOP                                                   
        ------+--------------------+---------------------------------------------------------------------------------
        10:05 | RESOURCE_NUMBER    | (depending on the register above)                                               
              |                    | 0 ..39 CPOH Events from adjacent DPS's                                          
              |                    | 0..4 Events from the TMU FPGA                                                   
              |                    | 0..7 events from the CPI segment event bus                                      
        ------+--------------------+---------------------------------------------------------------------------------
        04:02 | EN                 | Enable the frequency counter gate                                               
              |                    | 0: close gate                                                                   
              |                    | 1: open gate on selected Event bus trigger                                      
              |                    | 2: open gate immediately for TMU_FREQ_GATE time                                 
              |                    | 3: open gate manually, for event counting, no valid gate time, close with EN =0 
        ------+--------------------+---------------------------------------------------------------------------------
           01 | ARMD               | Enabled waiting for trigger to open gate                                        
        ------+--------------------+---------------------------------------------------------------------------------
           00 | BSY                | TMU is enabled and not Ready                                                    
        ------+--------------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TMU_LB_FREQ_CTR']='''

    0x0808:    TMU_LB_FREQ_CTR - Frequency counter channel result


        ------+-------+-----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                   
        ------+-------+-----------------------------------------------------------------------------------------------
           28 | OVF   | Overflow, the GATE count is too long and the counter overflowed due to the number of stimulus 
              |       | events                                                                                        
        ------+-------+-----------------------------------------------------------------------------------------------
        27:00 | CTR   | Count value.                                                                                  
              |       | Frequency = CTR/TM_FREQ_GATE/20ns                                                             
        ------+-------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TMU_LB_FREQ_GATE']='''

    0x0804:    TMU_LB_FREQ_GATE - Frequency measurement gate


        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        31:00 | VAL   | Gate time, during which the frequency counter is allowed to increment. 
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TMU_LB_GATE_DLY']='''

    0x080C:    TMU_LB_GATE_DLY - Gate Delay to Channel


        ------+--------+--------------------------------------------------------------------------
          Bit | Name   | Description                                                              
        ------+--------+--------------------------------------------------------------------------
           25 | EN_WE  |                                                                          
        ------+--------+--------------------------------------------------------------------------
           24 | CMP_WE |                                                                          
        ------+--------+--------------------------------------------------------------------------
        23:16 | DLY_WE |                                                                          
        ------+--------+--------------------------------------------------------------------------
           09 | EN     | 0: do not make a measurement, do not reset CTR on GATE                   
              |        | 1: make a measurement on receiving a gate signal. This allows individual 
              |        | channels to be enabled while preserving data in disabled channels.       
        ------+--------+--------------------------------------------------------------------------
           08 | CMP    | Comparator selection for clock input to the counter                      
              |        | 0: CLO falling DUT output                                                
              |        | 1: CHI rising DUT output                                                 
        ------+--------+--------------------------------------------------------------------------
        07:00 | DLY    | Delay value with 5ns resolution.                                         
        ------+--------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TOTAL_CALCULATED_POWER']='''

    0x031C:    TOTAL_CALCULATED_POWER - Result of Ptotal (Resolution 0.1W)


        ------+-------+--------------------------------------------------------------------------
          Bit | Name  | Description                                                              
        ------+-------+--------------------------------------------------------------------------
        15:00 | VAL   | This register show the total calculated power that is used by the board. 
              |       | (Resolution 0.1W)                                                        
        ------+-------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_ADDR']='''

    0x0818:    TSU_LB_ADDR - Time stamp memory address

        Time Stamp Unit results memory.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        08:00 | ADR   | Address pointer to the TSU_MEM (0..511) 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_CAPT_ADDR']='''

    0x0820:    TSU_LB_CAPT_ADDR - Current Address were samples are stored

        Time Stamp Unit memory control per channel. This controls the memory writes and reads. The enabled edges cause the TSU_STMP to be written into
        the TSU_MEM.

        ------+-------+-------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                     
        ------+-------+-------------------------------------------------------------------------------------------------
        08:00 | VAL   | Pointer to TMU_TSU_MEM is incremented on writes and reads of the ram, including during capture. 
              |       | This is reset by TM_TSU_CSR.EN                                                                  
        ------+-------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_CSR']='''

    0x0810:    TSU_LB_CSR - Time Stamp control


        ------+--------------+-----------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                   
        ------+--------------+-----------------------------------------------------------------------------------------------
        28:27 | RSRC_TYPE_WE |                                                                                               
        ------+--------------+-----------------------------------------------------------------------------------------------
        26:21 | RSRC_NUM_WE  |                                                                                               
        ------+--------------+-----------------------------------------------------------------------------------------------
        20:18 | EN_WE        |                                                                                               
        ------+--------------+-----------------------------------------------------------------------------------------------
           15 | TSU_WR_ERR   | This caused when try to configure the TMU when it is Busy (Cleared when read)                 
        ------+--------------+-----------------------------------------------------------------------------------------------
        12:11 | RSRC_TYPE    | 0=CPOH, 1=TMU, 2=Event. 3=NOP                                                                 
        ------+--------------+-----------------------------------------------------------------------------------------------
        10:05 | RSRC_NUM     | (depending on the register above)                                                             
              |              | 0 ..39 CPOH Events from adjacent DPS's                                                        
              |              | 0..4 Events from the TMU FPGA                                                                 
              |              | 0..7 events from the CPI segment event bus                                                    
        ------+--------------+-----------------------------------------------------------------------------------------------
        04:02 | EN           | Enable the TSU Timestamp counter                                                              
              |              | 0: disable, stop counter and recording                                                        
              |              | 1: enable on segment event bus trigger selected by TRG, counter resets to 0 on trigger, reset 
              |              | memory pointers to 0 immediately, enable recording at trigger                                 
              |              | 2: enable manually, TSU counter resets to 0, reset memory pointers to 0 immediately, enable   
              |              | Recording                                                                                     
        ------+--------------+-----------------------------------------------------------------------------------------------
           01 | WT           | Enabled waiting for trigger                                                                   
        ------+--------------+-----------------------------------------------------------------------------------------------
           00 | BSY          | The timestamp counter is running.                                                             
        ------+--------------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_MEM']='''

    0x081C:    TSU_LB_MEM - Time stamp results memory

        Time Stamp Unit results memory.

        ------+-------+----------------------------------------------------------
          Bit | Name  | Description                                              
        ------+-------+----------------------------------------------------------
           31 | CHR   | DUT rising through VOH, DUT > VOH                        
        ------+-------+----------------------------------------------------------
           30 | CHF   | DUT falling through VOH, VOH > DUT                       
        ------+-------+----------------------------------------------------------
           29 | CLF   | DUT falling through VOL, VOL > DUT                       
        ------+-------+----------------------------------------------------------
           28 | CLR   | DUT rising through VOL, DUT > VOL                        
        ------+-------+----------------------------------------------------------
        27:00 | DATA  | Timestamp value, recording TMU_TSU_STMP at time of event 
        ------+-------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_MODE']='''

    0x0828:    TSU_LB_MODE - Time stamp channel mode


        ------+---------+-----------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                   
        ------+---------+-----------------------------------------------------------------------------------------------
           25 | CHR_WE  |                                                                                               
        ------+---------+-----------------------------------------------------------------------------------------------
           24 | CHF_WE  |                                                                                               
        ------+---------+-----------------------------------------------------------------------------------------------
           23 | CLF_WE  |                                                                                               
        ------+---------+-----------------------------------------------------------------------------------------------
           22 | CLR_WE  |                                                                                               
        ------+---------+-----------------------------------------------------------------------------------------------
        20:18 | REC_WE  |                                                                                               
        ------+---------+-----------------------------------------------------------------------------------------------
           17 | BUSY_WE |                                                                                               
        ------+---------+-----------------------------------------------------------------------------------------------
           11 | CPOH    | Current Level of CPOH pin                                                                     
        ------+---------+-----------------------------------------------------------------------------------------------
           10 | CPOL    | Current Level of CPOL pin                                                                     
        ------+---------+-----------------------------------------------------------------------------------------------
           09 | CHR     | Enable DUT rising through VOH, DUT > VOH                                                      
        ------+---------+-----------------------------------------------------------------------------------------------
           08 | CHF     | Enable DUT falling through VOH, DUT less than VOH                                             
        ------+---------+-----------------------------------------------------------------------------------------------
           07 | CLF     | Enable DUT falling through VOL, VOL > DUT                                                     
        ------+---------+-----------------------------------------------------------------------------------------------
           06 | CLR     | Enable DUT rising through VOL, DUT > VOL                                                      
        ------+---------+-----------------------------------------------------------------------------------------------
        04:02 | REC     | Record arm control. This will delay the recording of events until the specified event occurs. 
              |         | The arming event is not recorded.                                                             
              |         | 0: all enabled events are recorded after the counter is started                               
              |         | 1: Start recording on DUT rising through VOH, DUT > VOH                                       
              |         | 2: Start recording on DUT falling through VOH, VOH > DUT                                      
              |         | 3: Start recording on DUT falling through VOL, VOL > DUT                                      
              |         | 4: Start recording on DUT rising through VOL, DUT > VOL                                       
        ------+---------+-----------------------------------------------------------------------------------------------
           01 | BUSY    | The REQS number of samples has not been reached.                                              
        ------+---------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_REQ_SMPL']='''

    0x0824:    TSU_LB_REQ_SMPL - Defines number of samples to be stored

        Time Stamp Unit memory control per channel. This controls the memory writes and reads. The enabled edges cause the TSU_STMP to be written into
        the TSU_MEM.

        ------+-------+----------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                  
        ------+-------+----------------------------------------------------------------------------------------------
        08:00 | VAL   | This register defines the number of required samples that must be stored in the memory. BUSY 
              |       | remains at 1 until this count is met.                                                        
        ------+-------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TSU_LB_STMP']='''

    0x0814:    TSU_LB_STMP - Time Stamp counter


        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        27:00 | DAT   | Current timestamp counter value 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['WAVE_BUF_END']='''

    0x060C:    WAVE_BUF_END - Wave Buffer Stop


        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        15:00 | VAL   | Wave Buffer Stop Address 
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['WAVE_BUF_POINTER']='''

    0x0604:    WAVE_BUF_POINTER - Wave Buffer Pointer


        ------+-------+-----------------------
          Bit | Name  | Description           
        ------+-------+-----------------------
        15:00 | VAL   | Wave Buffer Pointer . 
        ------+-------+----------------------- 
'''

#################################################################################
registry['help']['reg']['WAVE_BUF_START']='''

    0x0608:    WAVE_BUF_START - Wave Buffer Start


        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        15:00 | VAL   | Wave Buffer Start Address                                                                        
              |       | A write to this register initiates the FPGA to read the first wave entry out of the DDR2 memory. 
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WAVE_CONFIG']='''

    0x0600:    WAVE_CONFIG - Control the WAVE functionality


        ------+---------------+----------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                            
        ------+---------------+----------------------------------------------------------------------------------------
           25 | START_WAVE_WE |                                                                                        
        ------+---------------+----------------------------------------------------------------------------------------
           24 | PRELOAD_WE    |                                                                                        
        ------+---------------+----------------------------------------------------------------------------------------
        23:16 | LOOPCOUNT_WE  |                                                                                        
        ------+---------------+----------------------------------------------------------------------------------------
           09 | START_WAVE    | This flag is used to start the wave manually by a register write. The wave can also be 
              |               | started using  an event (See register FORCE_EVENTS_CONFIG).                            
        ------+---------------+----------------------------------------------------------------------------------------
           08 | PRELOAD       | Pre-Load Vector                                                                        
        ------+---------------+----------------------------------------------------------------------------------------
        07:00 | LOOPCOUNT     | 0=Endless looping                                                                      
              |               | #= LoopCount between start en stop                                                     
        ------+---------------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['WAVE_STATUS']='''

    0x0618:    WAVE_STATUS - Current Status of the Wave


        ------+--------------+---------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                 
        ------+--------------+---------------------------------------------------------------------------------------------
           09 | STARTED_WAVE | This flag indicates if the Wave is Started/Busy.                                            
        ------+--------------+---------------------------------------------------------------------------------------------
        07:00 | LOOPCOUNT    | 0=Endless looping                                                                           
              |              | #= LoopCount between start en stop                                                          
              |              | This LoopCount is decremented with every loop that occurred. When  it reaches 1 the wave is 
              |              | stopped.                                                                                    
        ------+--------------+--------------------------------------------------------------------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                      |  Address | Description                                                                      
--------------------------+ ---------+----------------------------------------------------------------------------------
AD5560_ALARM_REG          |  0x0418  | Alarm Setup Register (See chapter  3.6)                                          
AD5560_ALARM_STATUS       |  0x050c  | (See chapter  3.8)                                                               
AD5560_ALARM_STATUS_CLEAR |  0x0510  | (See chapter  3.8)                                                               
AD5560_CLH_DAC_C          |  0x0448  | None                                                                             
AD5560_CLH_DAC_M          |  0x0444  | None                                                                             
AD5560_CLH_DAC_X1         |  0x0440  | None                                                                             
AD5560_CLL_DAC_C          |  0x043c  | None                                                                             
AD5560_CLL_DAC_M          |  0x0438  | None                                                                             
AD5560_CLL_DAC_X1         |  0x0434  | None                                                                             
AD5560_COMP_REG1          |  0x0410  | Compensation Register 1                                                          
AD5560_COMP_REG2          |  0x0414  | Compensation Register 2                                                          
AD5560_CPH_DAC_C          |  0x0528  | None                                                                             
AD5560_CPH_DAC_C_250UA    |  0x04c0  | None                                                                             
AD5560_CPH_DAC_C_25MA     |  0x04d8  | None                                                                             
AD5560_CPH_DAC_C_25UA     |  0x04b4  | None                                                                             
AD5560_CPH_DAC_C_2_5MA    |  0x04cc  | None                                                                             
AD5560_CPH_DAC_C_5UA      |  0x04a8  | None                                                                             
AD5560_CPH_DAC_C_EXT_R1   |  0x04f0  | None                                                                             
AD5560_CPH_DAC_C_EXT_R2   |  0x04e4  | None                                                                             
AD5560_CPH_DAC_M          |  0x0524  | None                                                                             
AD5560_CPH_DAC_M_250UA    |  0x04bc  | None                                                                             
AD5560_CPH_DAC_M_25MA     |  0x04d4  | None                                                                             
AD5560_CPH_DAC_M_25UA     |  0x04b0  | None                                                                             
AD5560_CPH_DAC_M_2_5MA    |  0x04c8  | None                                                                             
AD5560_CPH_DAC_M_5UA      |  0x04a4  | None                                                                             
AD5560_CPH_DAC_M_EXT_R1   |  0x04ec  | None                                                                             
AD5560_CPH_DAC_M_EXT_R2   |  0x04e0  | None                                                                             
AD5560_CPH_DAC_X1         |  0x0520  | None                                                                             
AD5560_CPH_DAC_X1_250UA   |  0x04b8  | None                                                                             
AD5560_CPH_DAC_X1_25MA    |  0x04d0  | None                                                                             
AD5560_CPH_DAC_X1_25UA    |  0x04ac  | None                                                                             
AD5560_CPH_DAC_X1_2_5MA   |  0x04c4  | None                                                                             
AD5560_CPH_DAC_X1_5UA     |  0x04a0  | None                                                                             
AD5560_CPH_DAC_X1_EXT_R1  |  0x04e8  | None                                                                             
AD5560_CPH_DAC_X1_EXT_R2  |  0x04dc  | None                                                                             
AD5560_CPL_DAC_C          |  0x051c  | None                                                                             
AD5560_CPL_DAC_C_250UA    |  0x046c  | None                                                                             
AD5560_CPL_DAC_C_25MA     |  0x0484  | None                                                                             
AD5560_CPL_DAC_C_25UA     |  0x0460  | None                                                                             
AD5560_CPL_DAC_C_2_5MA    |  0x0478  | None                                                                             
AD5560_CPL_DAC_C_5UA      |  0x0454  | None                                                                             
AD5560_CPL_DAC_C_EXT_R1   |  0x049c  | None                                                                             
AD5560_CPL_DAC_C_EXT_R2   |  0x0490  | None                                                                             
AD5560_CPL_DAC_M          |  0x0518  | None                                                                             
AD5560_CPL_DAC_M_250UA    |  0x0468  | None                                                                             
AD5560_CPL_DAC_M_25MA     |  0x0480  | None                                                                             
AD5560_CPL_DAC_M_25UA     |  0x045c  | None                                                                             
AD5560_CPL_DAC_M_2_5MA    |  0x0474  | None                                                                             
AD5560_CPL_DAC_M_5UA      |  0x0450  | None                                                                             
AD5560_CPL_DAC_M_EXT_R1   |  0x0498  | None                                                                             
AD5560_CPL_DAC_M_EXT_R2   |  0x048c  | None                                                                             
AD5560_CPL_DAC_X1         |  0x0514  | None                                                                             
AD5560_CPL_DAC_X1_250UA   |  0x0464  | None                                                                             
AD5560_CPL_DAC_X1_25MA    |  0x047c  | None                                                                             
AD5560_CPL_DAC_X1_25UA    |  0x0458  | None                                                                             
AD5560_CPL_DAC_X1_2_5MA   |  0x0470  | None                                                                             
AD5560_CPL_DAC_X1_5UA     |  0x044c  | None                                                                             
AD5560_CPL_DAC_X1_EXT_R1  |  0x0494  | None                                                                             
AD5560_CPL_DAC_X1_EXT_R2  |  0x0488  | None                                                                             
AD5560_DGS_DAC            |  0x04f4  | D15 to D0 DUTGND SENSE DAC, 0 V to 5 V range.                                    
AD5560_DIAG_REG           |  0x041c  | Diagnostic Register                                                              
AD5560_DPS_REG1           |  0x0408  | DPS Register 1                                                                   
AD5560_DPS_REG2           |  0x040c  | DPS Register 2                                                                   
AD5560_ENABLE_RAMP        |  0x0504  | 0xFFFF to enable.                                                                
AD5560_FIN_DAC_C          |  0x0428  | c register; D15 to D0, MSB first.                                                
AD5560_FIN_DAC_M          |  0x0424  | m register; D15 to D0, MSB first.                                                
AD5560_FIN_DAC_X1         |  0x0420  | x1 DAC register; D15 to D0, MSB first                                            
AD5560_INT_RAMP           |  0x0508  | 0x0000 to interrupt.                                                             
AD5560_NOP                |  0x0400  | NOP                                                                              
AD5560_OFFSET_DAC_X       |  0x042c  | None                                                                             
AD5560_OSD_DAC_X          |  0x0430  | None                                                                             
AD5560_RAMP_END_CODE      |  0x04f8  | D15 to D0; this is the ramp end code. The ramp start                             
AD5560_RAMP_STEP_SIZE     |  0x04fc  | 0000 0000 D6 to D0.                                                              
AD5560_RCLK_DIV           |  0x0500  | 0000 0000 D7 to D0.                                                              
AD5560_SYS_CTRL           |  0x0404  | System control register                                                          
ADC_EVENTS_SKIPPED        |  0x0544  | Number of ADC events that are skipped because the ADC was busy.                  
BUSY_FLAGS                |  0x0178  | Individual Busy Flags                                                            
CAPTURE_MEMORY_DATA       |  0x0290  | Data in/out of the Capture DDR memory.                                           
CLH_DAC                   |  0x0564  | Range Independent IClamps (ICCH)                                                 
CLL_DAC                   |  0x0560  | Range Independent IClamps (ICCL)                                                 
DDR_CAPTURE_POINTER       |  0x0280  | Memory Address  Select (Capture)                                                 
DDR_SOURCE_POINTER        |  0x0200  | Memory Address  Select                                                           
DDR_STATUS                |  0x0204  | DDR Status                                                                       
DMA_CPUL                  |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU                  |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR                   |  0x0020  | None                                                                             
DPS_ADC_CONFIG            |  0x0180  | Configures the Segment Wide Settings for the DPS ADC                             
DPS_ALARM_1               |  0x0140  | Level Ored Alarm Lines AD5560 Channels 31..0                                     
DPS_ALARM_2               |  0x0144  | Level Ored Alarm Lines AD5560 Channels 49..32                                    
DPS_MEASURE_CONFIG        |  0x0680  | Configuration of the DPS Measurements                                            
DPS_SETTLING_DELAY        |  0x0684  | Settling time of the DPS Measurement                                             
DSQ_BASE                  |  0x0038  | None                                                                             
DSQ_CTL                   |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR                  |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM                   |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                         
DSQ_MEM_P                 |  0x004c  | None                                                                             
DSQ_MFIFO                 |  0x0040  | None                                                                             
DSQ_MFIFO_P               |  0x0044  | None                                                                             
DSQ_STAT                  |  0x0034  | Status and Error flags                                                           
EVDSQ                     |  0x00d0  | Data Sequencer Flag map                                                          
EVENTS_SKIPPED            |  0x0540  | Number of events that are skipped.                                               
EVENT_TIMER               |  0x0160  | This timer generates events that can initiate a Wave/Measurement.                
EVGEN                     |  0x00d8  | Event Generator                                                                  
EVMAP                     |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG                    |  0x00e4  | Remote Event Debug                                                               
EVRGEN                    |  0x00e0  | Remote Event Generator                                                           
EVTRG_DLY                 |  0x00dc  | Event Alignment Delay                                                            
FORCE_EVENTS_CONFIG       |  0x0610  | Wave Event Configuration                                                         
FPGA_BUILD_DATE           |  0x0104  | DPS Generation Date (Reserved for Debug Only)                                    
FPGA_DIAG                 |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV                  |  0x00fc  | FPGA Revision                                                                    
FPGA_STATUS               |  0x0110  | HAWK Status (Read Only)                                                          
GATE_EVENT_CONFIG         |  0x0624  | Gate Event Selection                                                             
GPIO                      |  0x007c  | General Purpose IOs                                                              
I2C_CSR                   |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD                    |  0x0078  | I2C Read                                                                         
I2C_WR                    |  0x0074  | I2C Write                                                                        
JTAG_CSR                  |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0                  |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1                  |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR                   |  0x0064  | JTAG write                                                                       
MEASURED_VALUE            |  0x0628  | Measured Value                                                                   
MEASURE_EVENTS_CONFIG     |  0x0638  | Event Control for the Measurements                                               
MEASURE_EVENTS_COUNT      |  0x063c  | Measure Event Counter                                                            
MEAS_BUF_POINTER          |  0x0630  | Measurement Buffer Pointer                                                       
PCL0_CONFIG               |  0x0790  | Configure the PCL with this bitwise setting (Debug Only)                         
PCL1_CONFIG               |  0x0794  | Configure the PCL with this bitwise setting (Debug Only)                         
PCL_ADC_CONFIG            |  0x0184  | Configures the Segment Wide Settings for the PCL ADC                             
PCL_ALARM                 |  0x0148  | Level Alarm Lines PCL 9..0                                                       
PCL_CONNECT               |  0x0788  | Control Connect Modes                                                            
PCL_INTERNAL              |  0x064c  | Internal use only                                                                
PCL_LEV_GAIN              |  0x0668  | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)                              
PCL_LEV_OFFSET            |  0x066c  | 0x7FFF = 9.8V, 0x8000 = -9.8V (Resolution = 0.3mV)                               
PCL_MEASURE_CONFIG        |  0x0780  | Control the Measurement Configuration                                            
PCL_Q2_GAIN               |  0x0650  | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)                              
PCL_Q2_OFFSET             |  0x0654  | 0x7FFF = +500mA,  0x8000 = -500mA                                                
PCL_Q4_HI_GAIN            |  0x0660  | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)                              
PCL_Q4_HI_OFFSET          |  0x0664  | 0x7FFF = +500mA,  0x8000 = -500mA                                                
PCL_Q4_LO_GAIN            |  0x0658  | Max(0xFFFF) = *2.0,  Min(0x0000) = *0 (Default=1.0)                              
PCL_Q4_LO_OFFSET          |  0x065c  | 0x7FFF = +500mA,  0x8000 = -500mA                                                
PCL_SETTLING_DELAY        |  0x0784  | ADC Settling Delay = Bit[7:0]*Sample Period                                      
PCL_SET_CURRENT           |  0x0640  | Current setting of the PCL                                                       
PCL_SET_LEVEL             |  0x0644  | Voltage Level of the PCL                                                         
PCL_STATUS                |  0x078c  | PCL Alarm and Connect States                                                     
PCL_VPROT_POS_GAIN        |  0x0670  | Max(0x8FFF) = *1.125,  Min(0x7000) = *0.875 (Default=1.0)                        
PCL_VPROT_POS_OFFSET      |  0x0674  | 0x7FFF = +164mV,  0x8000 = -164mV                                                
PORT_EXP1                 |  0x07c0  | Readback Port Expander bits 0 thru 31                                            
PORT_EXP2                 |  0x07c8  | Readback Port Expander bits 32 thru 63                                           
PVM_LOOP_DATA             |  0x0708  | This data is returned as measured data from the ADC                              
PVM_MEASURE_CONFIG        |  0x0700  | Configuration of the PVM Measurements                                            
PVM_SETTLING_DELAY        |  0x0704  | Settling delay of the PVM Measurements                                           
PWR_BLK0                  |  0x0300  | Total power of Block 0 in the FPGA                                               
PWR_BLK1                  |  0x0304  | Total power of Block 1 in the FPGA                                               
PWR_BLK2                  |  0x0308  | Total power of Block 2 in the FPGA                                               
PWR_BLK3                  |  0x030c  | Total power of Block 3 in the FPGA                                               
PWR_BLK4                  |  0x0310  | Total power of Block 4 in the FPGA                                               
PWR_CUR_FPGA              |  0x0314  | Total power of the Current FPGA                                                  
PWR_LIMIT                 |  0x0324  | Maximum Power that allowed (Resolution 0.1W)                                     
PWR_LIMIT_CODE            |  0x0320  | Code that must be written before the PWR_LIMIT can be adjusted                   
PWR_OTHER_FPGA            |  0x0318  | Total power of the Next FPGA                                                     
READ_HW_REGISTER          |  0x0570  | Bits[11:0] = Address to read out of the AD5560 chip                              
RESET_AD5560              |  0x0114  | Reset AD5560 Chips                                                               
RSRC_MSK                  |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P                |  0x00f4  | Resource Mask Hydrant pointer                                                    
SBUS_CTL                  |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR                 |  0x00e8  | Segbus LFSR test register                                                        
SBUS_LFSRU                |  0x00ec  | Segbus LFSR upper test register                                                  
SBUS_STAT                 |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG_DIAG                  |  0x0174  | None                                                                             
SEG_LFSR                  |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU                 |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL                 |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU                 |  0x000c  | Segment Status (upper 32-bits)                                                   
SOURCE_MEMORY_DATA        |  0x0210  | Data in/out of the Source DDR memory.                                            
SPI_CSR                   |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD                    |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA                |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR                    |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
START_MEASUREMENT         |  0x0620  | Start Measurement                                                                
STP_CSR                   |  0x0058  | StatusPoller control/status register                                             
STP_INSTR                 |  0x0050  | None                                                                             
STP_INSTR_P               |  0x0054  | None                                                                             
SWITCH_CONTROL            |  0x056c  | Controls the extra switches for the 24-Channel board.                            
TAGDELAY                  |  0x0004  | Tag and Delay Accum value                                                        
TEST_REG                  |  0x0170  | None                                                                             
TMU_LB_FREQ_CSR           |  0x0800  | Frequency measurement control                                                    
TMU_LB_FREQ_CTR           |  0x0808  | Frequency counter channel result                                                 
TMU_LB_FREQ_GATE          |  0x0804  | Frequency measurement gate                                                       
TMU_LB_GATE_DLY           |  0x080c  | Gate Delay to Channel                                                            
TOTAL_CALCULATED_POWER    |  0x031c  | Result of Ptotal (Resolution 0.1W)                                               
TSU_LB_ADDR               |  0x0818  | Time stamp memory address                                                        
TSU_LB_CAPT_ADDR          |  0x0820  | Current Address were samples are stored                                          
TSU_LB_CSR                |  0x0810  | Time Stamp control                                                               
TSU_LB_MEM                |  0x081c  | Time stamp results memory                                                        
TSU_LB_MODE               |  0x0828  | Time stamp channel mode                                                          
TSU_LB_REQ_SMPL           |  0x0824  | Defines number of samples to be stored                                           
TSU_LB_STMP               |  0x0814  | Time Stamp counter                                                               
WAVE_BUF_END              |  0x060c  | Wave Buffer Stop                                                                 
WAVE_BUF_POINTER          |  0x0604  | Wave Buffer Pointer                                                              
WAVE_BUF_START            |  0x0608  | Wave Buffer Start                                                                
WAVE_CONFIG               |  0x0600  | Control the WAVE functionality                                                   
WAVE_STATUS               |  0x0618  | Current Status of the Wave                                                       
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_VIS72/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
