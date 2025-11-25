#!/usr/bin/python3
# Mon Apr  3 13:18:51 2023
from libs.generic.registry import registry

#################################################################################
registry['help']['reg']['ADCBUS_SEL']='''

    0x0018:    ADCBUS_SEL - Channel selection control for ADC_MH and ADC_ML bus.

        ADC Bus Selection Control. This register provides individual control on the switches to connect the internal channel analog diagnostic bus
        (measure high (MH) and measure low (ML)) to the ADC_MH[x] and ADC_ML[x] busses. Multiple channels can be connected to the bus simultaneously.
        The resource based register CHAN_BUS selects which signals within the channel are connected. The unity gain buffers driving the pads are always
        enabled.

        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        15:08 | CH_ML | Connects channel ML bus to the appropriate ADC_ML bus. Odd channels connect to ADC_ML 
              |       | Control bits - 1                                                                      
              |       | and even channels connect to ADC_ML[0].                                               
              |       | Bit 7 - connect channel 7                                                             
              |       | ....                                                                                  
              |       | Bit 0 - connect channel 0                                                             
        ------+-------+---------------------------------------------------------------------------------------
        07:00 | CH_MH | Connects channel MH bus to the appropriate ADC_MH bus. Odd channels connect to ADC_MH 
              |       | Control bits - 1                                                                      
              |       | and even channels connect to ADC_MH[0].                                               
              |       | Bit 7 - connect channel 7                                                             
              |       | ....                                                                                  
              |       | Bit 0 - connect channel 0                                                             
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADCBUS_XCTRL']='''

    0x0014:    ADCBUS_XCTRL - ADC Bus Cross Connect Control

        ADC Bus Selection Control. This register provides individual control on the switches for cross connecting the ADC_MHX and ADC_MLX busses.

        ------+--------------+-------------------------------------------------------------------------------
          Bit | Name         | Description                                                                   
        ------+--------------+-------------------------------------------------------------------------------
           09 | CALML_ENA_WE |                                                                               
        ------+--------------+-------------------------------------------------------------------------------
           08 | CALML_ENA    | Connects CAL_ML bus to output pad. "0" sets output pad to HiZ. See Figure 18. 
        ------+--------------+-------------------------------------------------------------------------------
           07 | CALMH_ENA_WE |                                                                               
        ------+--------------+-------------------------------------------------------------------------------
           06 | CALMH_ENA    | Connects CAL_MH bus to output pad. "0" sets output pad to HiZ. See Figure 18. 
        ------+--------------+-------------------------------------------------------------------------------
           05 | MXH_ENA_WE   |                                                                               
        ------+--------------+-------------------------------------------------------------------------------
        04:03 | MXH_ENA      | Bit 1 - Enables connection of CAL_MH bus to ADC_MH[1] bus.  See Figure 18.    
              |              | Bit 0 - Enables connection of CAL_MH bus to ADC_MH[0] bus.  See Figure 18.    
        ------+--------------+-------------------------------------------------------------------------------
           02 | MXL_ENA_WE   |                                                                               
        ------+--------------+-------------------------------------------------------------------------------
        01:00 | MXL_ENA      | Bit 1 - Enables connection of CAL_ML bus to ADC_ML[1] bus.  See Figure 18.    
              |              | Bit 0 - Enables connection of CAL_ML bus to ADC_ML[0] bus.  See Figure 18.    
        ------+--------------+------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_CAL_MODE']='''

    0x0D50:    ADC_CAL_MODE - ADC calibration mode select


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
registry['help']['reg']['ADC_MEAS']='''

    0x0D10:    ADC_MEAS - ADC Raw Measure RAM

        ADC_MEAS_P register auto-increments upon every write or read to/from this register.

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        17:00 | DAT   | ADC RAW MEASURE RAM Data 
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_MEAS_P']='''

    0x0D14:    ADC_MEAS_P - ADC Raw Measure RAM Index

        This register contains the index for the 1kx18 Block RAM containing the ADC Raw measurement data.
        It auto-increments upon every write or read to/from the ADC_MEAS register.
        It resets to 0 upon start of a new measurement and collects the measurement data based on the total samples listed in PMU_ADC register.
        This is not a runtime pointer. You cannot use this pointer to read back how many samples were captured.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        09:00 | ADR   | Index to the ADC RAW MEASURE RAM 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['ADC_MEAS_STIME']='''

    0x0D1C:    ADC_MEAS_STIME - ADC Measure Settling Time

        Register provides for programmable delay of ADC Measure settling time. The delay specifies the settling time after switching the analog
        multiplexer, PMU Monitor setup and before starting the next ADC sample.
        The default value is 100uS.

        ------+-------+--------------------------------------------------------------------
          Bit | Name  | Description                                                        
        ------+-------+--------------------------------------------------------------------
        15:00 | DLY   | Programmable delay for ADC Measure settling time. Default is 100us 
        ------+-------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ANA_MISC']='''

    0x01BC:    ANA_MISC - Miscellaneous Analog Control Bits

        Spare analog control register.

        ------+--------------------+------------------------------------------------------------------------------------------------
          Bit | Name               | Description                                                                                    
        ------+--------------------+------------------------------------------------------------------------------------------------
           15 | PMU_GAIN_WE        |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        14:11 | PMU_GAIN           | Selects gm settings for PMU amplifiers                                                         
              |                    | bit[3] = Unused                                                                                
              |                    | bit [2] = selects higher output gm                                                             
              |                    | bit [1] = selects lower input gm                                                               
              |                    | bit [0] =  selects lower clamp gm                                                              
              |                    | Recommended settings:                                                                          
              |                    | 50mA Range use 0b0000                                                                          
              |                    | 2mA to 2uA range use 0b0100                                                                    
              |                    | Bit[2] higher output gm is needed for stability with 2uA and 20uA and improves settling time   
              |                    | significantly.  The power dissipation adder is acceptable for the lower current ranges but not 
              |                    | for 50mA range.                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           10 | LOW_LEAK_DRIVER_WE |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        09:08 | LOW_LEAK_DRIVER    | This bit enables a low leakage state for the driver.  When in this mode the                    
              |                    | driver has increased prop delay to HiZ.  This mode should be enabled for any PMU operation and 
              |                    | during pin disconnect.  It should be disabled during pattern mode.                             
              |                    | Bit[1] = unused                                                                                
              |                    | bit[0] = A "1" enables low leakage driver mode.                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           07 | CLK200DMUX_WE      |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        06:05 | CLK200DMUX         | Bit 1 =In Channel 0 a "1" enables CLK200 to DMUX0 pin (rail to rail, single ended).            
              |                    | In Channel 1 a "1" enables the COMPCLK outputs.                                                
              |                    | Unused in all other channels.                                                                  
              |                    | bit 0 = Unused.                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
           04 | RO_SRCSINK_WE      |                                                                                                
        ------+--------------------+------------------------------------------------------------------------------------------------
        03:00 | RO_SRCSINK         | These 2 bits are used to trim the poly resistor portion of the driver output                   
              |                    | resistance. Use in conjunction with the registers RO_SRC[3:0] and RO_SINK[3:0].                
              |                    | Bit[3] = Unused                                                                                
              |                    | bit[2] = Unused                                                                                
              |                    | bit[1] = RO_SRCSINK[1]                                                                         
              |                    | bit[0] = RO_SRCSINK[0]                                                                         
        ------+--------------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CALBUS_FRC']='''

    0x0010:    CALBUS_FRC - Cal Bus Force control

        Cal Bus Force Control. The FRC_SEL_X bits each control a switch to connect that channel to the internal CAL_FH bus. Multiple channels can be
        enabled together to make cross channel connections at the channel outputs.  The FRC_OUT_ENA bit controls a switch that connects the internal bus
        to the IC pad for external access. See Figure 18.

        ------+------------+--------------------------------------------------------------------
          Bit | Name       | Description                                                        
        ------+------------+--------------------------------------------------------------------
           10 | OUT_ENA_WE |                                                                    
        ------+------------+--------------------------------------------------------------------
           09 | OUT_ENA    | Connects CAL_FH bus to the output pad. "0" sets output pin to HiZ. 
        ------+------------+--------------------------------------------------------------------
           08 | SEL_WE     |                                                                    
        ------+------------+--------------------------------------------------------------------
        07:00 | SEL        | Bit 7 Connects Channel 7 to CAL_FH bus.                            
              |            | Bit 6 Connects Channel 6 to CAL_FH bus.                            
              |            | .....                                                              
              |            | Bit 0 Connects Channel 0 to CAL_FH bus.                            
        ------+------------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CAP_VERN']='''

    0x0024:    CAP_VERN - Vernier Offset for Capture waveform

        This register provides an offset for the waveform capture mode sample to allow a sweep across 10ns. The TMU capture mode vernier increment
        selection allows anti-aliasing in comparator sample mode.

        ------+---------+------------------------------------------------------------------------
          Bit | Name    | Description                                                            
        ------+---------+------------------------------------------------------------------------
           15 | TMUV_WE |                                                                        
        ------+---------+------------------------------------------------------------------------
        14:13 | TMUV    | For TMU Capture Mode                                                   
              |         | 0: Do not increment vernier                                            
              |         | 1: Increment vernier by 1 LSB                                          
              |         | 2: Increment vernier by 3 LSBs                                         
              |         | 3: Increment vernier by 5 LSBs                                         
        ------+---------+------------------------------------------------------------------------
           10 | WFCV_WE |                                                                        
        ------+---------+------------------------------------------------------------------------
        09:00 | WFCV    | Shifts the waveform cap strobe from BOC by this amount, 0-9.99ns range 
        ------+---------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CGEN_ARM_ADR']='''

    0x1014:    CGEN_ARM_ADR - Capture ARM Address

        This register contains the ARM vector address, and is only used in ARM-on-Vector mode. (See CGEN_INPUT_FILT_CSR )
        The value in this register is compared to the vector address.  When the two values match, the Capture triggering is ARMed.  Triggering will
        occur based on the Trigger Mode

        ------+-------+-------------------------
          Bit | Name  | Description             
        ------+-------+-------------------------
        29:00 | ADR   | ARM PVPG vector address 
        ------+-------+------------------------- 
'''

#################################################################################
registry['help']['reg']['CGEN_CSR']='''

    0x1000:    CGEN_CSR - Capture Data Generation Control/Status

        This register is the capture data generation control/status register.

        ------+-------------+--------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           17 | CDONE       | A '1' indicates that capture is done (i.e. last dirty CSC cache block has been flushed to        
              |             | capture memory).  The last CSC cache block is determined by:                                     
              |             | i) CSC_PTR = CGEN_LEN, or                                                                        
              |             | ii) capture memory full, or                                                                      
              |             | iii) vec_en from sequencer goes low                                                              
              |             | Cleared by SOFT_RST, HARD_RST and VGEN_CSR_INIT_SEQ                                              
        ------+-------------+--------------------------------------------------------------------------------------------------
           15 | SOFT_RST    | A write to "soft_reset" will initialize counters and CDONE. VGEN_CSR_INIT_SEQ also performs this 
              |             | init.                                                                                            
              |             | The following registers/bits are cleared / initialized on soft reset:                            
              |             | - CSC_PTR ()                                                                                     
              |             | - CGEN_CYC_CNT (number of capture cycles after ARM)                                              
              |             | - CGEN_CSR cdone bit (1 when last CSC cache block flushed to memory)                             
              |             | - CSC_CSR capt_ovf and csc_mem_wr bits                                                           
        ------+-------------+--------------------------------------------------------------------------------------------------
           04 | SRC_MODE_WE | WE [3:0]                                                                                         
        ------+-------------+--------------------------------------------------------------------------------------------------
        03:02 | CAPTURE_SRC | Source data selected by CGEN for data capture for all 64 pins                                    
              |             | 0: CHI                                                                                           
              |             | 1: CLO                                                                                           
              |             | 2: Fail                                                                                          
        ------+-------------+--------------------------------------------------------------------------------------------------
        01:00 | MODE        | 0: Data capture                                                                                  
              |             | 1: Waveform capture                                                                              
              |             | 2: Fail only                                                                                     
        ------+-------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CGEN_CYC_CNT']='''

    0x1004:    CGEN_CYC_CNT - Capture Cycle Count

        This register increments on every capture cycle when armed.  In delayed trigger mode, it is used to determine when CGEN_TRIG_CNT is reached and
        a trigger occurs. TCI is not used in this counter.
        The value in this register is One-based.  A value of zero (0x0) indicates no cycles.
        This register is reset by CGEN_CSR soft reset.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        31:00 | VAL   | Cycle count  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['CGEN_INPUT_FILT_CSR']='''

    0x1010:    CGEN_INPUT_FILT_CSR - Capture Input Filter CSR

        The Filter consists of 3-steps.
        1. ARM and Triggering - decides WHEN to start selecting data to store.
        2. Qualification - decides WHAT data to select for storing.
        3. Store - decides HOW much to store.
        See Table 18 for register programming information.

        ------+-------------+------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                    
        ------+-------------+------------------------------------------------------------------------------------------------
           26 | LEN_REACH   | STATUS "length-reached" indicates that capture stored all items allowed. (Includes             
              |             | the Dirty cache flush)                                                                         
        ------+-------------+------------------------------------------------------------------------------------------------
           25 | TRIG        | STATUS "triggered" indicates that a trigger has occurred.                                      
        ------+-------------+------------------------------------------------------------------------------------------------
           24 | ARM         | STATUS "armed" indicates that an ARM has occurred.                                             
        ------+-------------+------------------------------------------------------------------------------------------------
           15 | QUAL_WE     | WE [14:8]                                                                                      
        ------+-------------+------------------------------------------------------------------------------------------------
        09:08 | DC_QUAL_MD  | QUALIFY Modes for Data Capture                                                                 
              |             | 0: DC Disabled (default)                                                                       
              |             | 1: DC Always                                                                                   
              |             | 2: DC Range set by sequencer (uses DC bit in vector memory or by segment attribute DC_ON/OFF), 
              |             | only vectors in the marked ranges are qualified for storing into Capture DRAM.                 
              |             | 3: reserved                                                                                    
              |             | Note: Fail Capture and Data Capture are mutually exclusive. Only one has to be enabled for     
              |             | storage at any given time.                                                                     
        ------+-------------+------------------------------------------------------------------------------------------------
           07 | ARM_TRIG_WE | WE [6:0]                                                                                       
        ------+-------------+------------------------------------------------------------------------------------------------
        06:04 | TRIG_MD     | TRIGGER Mode                                                                                   
              |             | 0: TRIGGER Disabled (default)                                                                  
              |             | 1: TRIGGER Always  (ARM not required)                                                          
              |             | 2: TRIGGER Immediate (trigger on ARM)                                                          
              |             | 3: TRIGGER Delayed  (trigger after ARM - see CGEN_TRIGGER_COUNT)                               
              |             | 4:  TRIGGER on FCC_TSTCB == CGEN_TRIGGER_COUNT(ARM not required)                               
              |             | 5-7: reserved                                                                                  
        ------+-------------+------------------------------------------------------------------------------------------------
        02:00 | ARM_MD      | ARM Mode                                                                                       
              |             | 0: ARM Disabled (default)                                                                      
              |             | 1: ARM Always                                                                                  
              |             | 2: ARM on Vector Address (see CGEN_ARM_ADR)                                                    
              |             | 3-7: reserved                                                                                  
        ------+-------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CGEN_LEN']='''

    0x100C:    CGEN_LEN - Capture Length

        This register is used for limiting how much data is stored (see CGEN_INPUT_FILT_CSR).  It defines the expected value of CSC_PTR at the last
        location to be written plus 1.  When CSC_PTR and CGEN_LEN are equal, no more data will be stored in capture memory.
        The value programmed into CGEN_LEN depends on the mode selected in CGEN_CSR (data capture, fail only or waveform capture).
        For data capture and waveform capture modes:
        CGEN_LEN = CSC_PTR value + (# of capture samples) * (# of 32-bit words per capture sample)
        For example, to store 32 data capture samples starting from CSC_PTR = 16, CGEN_LEN = 16 + 32 * 2 = 80
        To store 40 waveform capture samples starting from CSC_PTR = 32, CGEN_LEN = 32 + 40 * 4  = 192
        For fail only mode:
        CGEN_LEN = CSC_PTR + ceiling ((# of fails * 2) / 63 data words per page) * 128 32-bit words per page
        *** (# of fails * 2) assumes the worst case fail distribution
        For example, to store 64 fails starting from CSC_PTR = 64, the worst case distribution requires 64 fail packets and 64 test count packets
        which results in 3 fail only "pages" (each page is 64 64-bit words) or CGEN_LEN = 64 + 3 * 128 = 448.  Note that this setting is for a
        minimum of 64 fails and may yield up to 128 failing cycles, the actual number being pattern dependent.

        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        27:00 | VAL   | Maximum required memory pointer value plus 1 
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CGEN_TRIG_CNT']='''

    0x1008:    CGEN_TRIG_CNT - Capture Trigger Count Value

        This register is used for Delayed Triggering (see CGEN_INPUT_FILTER_CSR)
        The value in this register is compared to the cycle_count (see CGEN_CYC_CNT) for delayed trigger mode and compared to the TSTCB input in test
        cycle count trigger mode.
        When the two values match, a "trigger" is activated on that cycle. TCI is not used in this counter.
        Data is then allowed to be "qualified" and then stored into the Capture DRAMs.

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        31:00 | VAL   | Trigger count value 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['CHAN_BUS']='''

    0x01A4:    CHAN_BUS - Per channel control for ADC_MH, ADC_ML and ADC_FH  analog cal

        This register controls the ADC_MH and ADC_ML analog mux connections within the Channel.

        ------+-----------+------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                              
        ------+-----------+------------------------------------------------------------------------------------------
           15 | MH_SEL_WE |                                                                                          
        ------+-----------+------------------------------------------------------------------------------------------
        14:13 | MH_SELGP  | Selects a subgroup of measure high signals.                                              
              |           | 0 = PMU                                                                                  
              |           | 1 = Driver                                                                               
              |           | 2 = Comparator                                                                           
              |           | 3 = Vernier                                                                              
        ------+-----------+------------------------------------------------------------------------------------------
        12:08 | MH_SEL    | Selects internal channel node within the selected subgroup for connection to the channel 
              |           | MH(measure high) bus.                                                                    
              |           | 0 = No connection                                                                        
              |           | 1 to 31 = See Table 7                                                                    
        ------+-----------+------------------------------------------------------------------------------------------
           07 | ML_SEL_WE |                                                                                          
        ------+-----------+------------------------------------------------------------------------------------------
        06:05 | ML_SELGP  | Selects a subgroup of measure low signals.                                               
              |           | 0 = PMU                                                                                  
              |           | 1 = Driver                                                                               
              |           | 2 = Comparator                                                                           
              |           | 3 = Vernier                                                                              
        ------+-----------+------------------------------------------------------------------------------------------
        04:00 | ML_SEL    | Selects internal channel node within the selected subgroup for connection to the channel 
              |           | ML(measure high) bus.                                                                    
              |           | 0 = No connection                                                                        
              |           | 1 to 31 = See Table 8                                                                    
        ------+-----------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['CLC_CSR']='''

    0x1020:    CLC_CSR - Capture Load Control/Status Register

        This register controls the capture load cache and its status. Capture refers to the loading of capture into the CPU memory.Sets the mode in
        which data read from CLC_DAT will be transferred to the CPU.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           28 | CL_OF      | Capture load overflow. This bit is set when CLC_DAT_P is incremented beyond the available        
              |            | vector memory and is reset only by a "clc_reset"                                                 
        ------+------------+--------------------------------------------------------------------------------------------------
        21:20 | CLCTL_SM   | For debug only; value of the capture-load-control state machine                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        19:18 | DIRTY      | "dirty" bits for 2 CLC blocks; a "1" means the cache block has been written with new data        
              |            | that has not yet been flushed to DRAM, a "0" means a flush of this cache block is not required.. 
        ------+------------+--------------------------------------------------------------------------------------------------
        17:16 | VALID      | "valid" bits for the 2 CLC blocks; a "1" means the cache block has valid data, a "0"             
              |            | means the block does not contain valid data.                                                     
        ------+------------+--------------------------------------------------------------------------------------------------
           15 | CLC_RST    | CLC reset; resets all control and status for CLC                                                 
        ------+------------+--------------------------------------------------------------------------------------------------
           08 | MODE_WE    |                                                                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
        07:06 | MODE       | 0: raw parallel data 64 bit word hydrant                                                         
              |            | 1: parallel according to CLC_MAP                                                                 
              |            | 2: serial according to CLC_PSERIAL                                                               
              |            | 3: Reserved                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | FLUSH_NOW  | Flush_now; writing a "1" forces a flush from the CLC to DRAM based on the current                
              |            | value of CLC_DAT_P                                                                               
        ------+------------+--------------------------------------------------------------------------------------------------
           03 | FETCH_NOW  | Fetch_now; writing a "1" forces a fetch of the CLC from DRAM based on the current                
              |            | value of CLC_DAT_P                                                                               
        ------+------------+--------------------------------------------------------------------------------------------------
           02 | AUTO_WE    | WE [1:0]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           01 | AUTO_FLUSH | Auto-flush, if "1" causes flush of "dirty" cache when required.  Default is enabled.             
        ------+------------+--------------------------------------------------------------------------------------------------
           00 | AUTO_FETCH | Auto-fetch, if "1" causes prefetch of next cache block before it is needed. Default              
              |            | is enabled.                                                                                      
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLC_DAT']='''

    0x1024:    CLC_DAT - Capture Load Cache Data

        This register is used in conjunction with CLC_CSR and CLC_DAT_P.
        It is used mainly for readback of captured data, but is writable for debug purposes.
        Prior to using this register, the capture load mode must be set in CLC_CSR.
        If the load mode is parallel, CLC_MAP/CLC_MAP_P must also be programmed.  Data is returned as a 32-bit, 64-bit or 128-bit word, depending on the
        CLC_MAP_P_WORDN value.
        If the load mode is serial, CLC_PSERIAL must be programmed.  Data is returned as a 32-bit, 64-bit or 128-bit word, depending on the
        CLC_PSERIAL_SZ value.  Unused bits are returned as zero.
        Capture memory is writable for debug purposes.  To write data to capture memory, the following sequence is recommended (ensure the auto_fetch
        and auto_flush bits in CLC_CSR are enabled):
        a) write CLC_PTR "start_address" (causes a fetch into cache)
        b) write CLC_DAT "raw_data"
        repeat c) until all data is loaded
        c) write CLC_CSR "flush_now" (forces a final flush)

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        31:00 | DATA  | Capture                               
              |       | Control bits - 31:0                   
              |       | Returned data depends on CLC_CSR_MODE 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLC_DAT_P']='''

    0x1028:    CLC_DAT_P - Capture Load Pointer

        This register is the capture load pointer, used to read/write the capture DRAMs in all modes (raw, debug, parallel, or serial).
        The value in this register is the current capture load/read address.
        A write to this register will clear all "valid" and "dirty" bits in the CLC_CSR and a fetch from DRAM of the necessary cache blocks will occur
        if  "auto_fetch" is enabled.

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        26:00 | ADR   | Capture Load Pointer            
              |       | The lsb refers to a 32 bit word 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLC_MAP']='''

    0x102C:    CLC_MAP - Capture Load data Map

        This map controls mapping of the pin channels to a user virtual word of 32, 64 or 128 bits in width. Used when accessing capture data from the
        DCM rams. This MAP is available only in Data Capture Load Mode.
        Each entry of CLC_MAP selects one of the (max) 128 bits of the user virtual data word and maps a pin channel to it, or ties the bit to 0
        (en=sel=0).    For example:BITN :  En,  Sel
        --------   ----- -------
        0    :    1,   pin 0
        1    :    1,   pin 1
        2    :    1,   pin 2
        ....
        63   :    1,   pin 63
        64   :    0,   0
        65   :    0,   0
        ....
        127 :    0,   0

        ------+-------+----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                            
        ------+-------+----------------------------------------------------------------------------------------
           07 | EN    | Enable data on this bit (BITN) otherwise return data = 0                               
        ------+-------+----------------------------------------------------------------------------------------
        05:00 | SEL   | Indicates the physical pin channel to be selected for this bit (BITN) of the user data 
              |       | field                                                                                  
        ------+-------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLC_MAP_P']='''

    0x1030:    CLC_MAP_P - Capture Load data Map pointer


        ------+----------+-------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                         
        ------+----------+-------------------------------------------------------------------------------------
           15 | WORDN_WE |                                                                                     
        ------+----------+-------------------------------------------------------------------------------------
        14:12 | WORDN    | Number of 32 bit words in map output                                                
              |          | 0: 1 word for 32 bit map                                                            
              |          | 1: 2 words for 64 bit map                                                           
              |          | 2: 3 words for 96 bit map (default bit map on reset)                                
              |          | 3: 4 words for 128 bit map                                                          
              |          | 4-7: reserved                                                                       
        ------+----------+-------------------------------------------------------------------------------------
           08 | BITN_WE  |                                                                                     
        ------+----------+-------------------------------------------------------------------------------------
        06:00 | BITN     | Indicates the virtual bit position in the returned word, to be allocated a channel. 
              |          | Automatically increments on every read or write to CLC_MAP.                         
        ------+----------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CLC_PSERIAL']='''

    0x1034:    CLC_PSERIAL - Capture Load Post capture Serial data mode

        This register is used to extract a single channel's data and format it into a 4 to 128 bit word for transfer to the cpu on read of CLC_DAT.  The
        serial bits are returned in CLC_DAT as a 32-bit, 64-bit or 128-bit word.  Unused bits are returned as zero.

        ------+--------+--------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                      
        ------+--------+--------------------------------------------------------------------------------------------------
           16 | MSB_WE |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
           15 | MSB    | The orientation of the serial data.                                                              
              |        | 0: the first data captured is the LSB bit 0                                                      
              |        | 1: the first data captured is the MSB bit SZ                                                     
        ------+--------+--------------------------------------------------------------------------------------------------
           14 | SZ_WE  |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
        13:07 | SZ     | The number of serial bits to include in the readback word (3-127)                                
              |        | SZ+1 is the number of bits in the word (i.e. for a 4 bit word, SZ=3, for a 128 bit word, SZ=127) 
        ------+--------+--------------------------------------------------------------------------------------------------
           06 | CHN_WE |                                                                                                  
        ------+--------+--------------------------------------------------------------------------------------------------
        05:00 | CHN    | Indicates the physical pin channel to be selected for readback                                   
        ------+--------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMPH']='''

    0x019C:    CMPH - Comparator High threshold level, 16 bit

        This register specifies the Comparator High Threshold level. The DAC offset setting can be used to shift the voltage range up and down. This
        register cannot be read back inverted.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        15:00 | VAL   | Comparator Threshold reference value 
              |       | FFFFh = -1.3V nominal                
              |       | 0000h = 6.2V nominal                 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMPH_TH_COR']='''

    0x0E2C:    CMPH_TH_COR - Compare High Threshold Voltage

        This register reads back the Comparator High Threshold Voltage Corrected level (after applying  lookup table ) as applied to the hardware.  It
        reflects the actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.CMPH register
        The MSB of this register will indicate if the user value is realized by the hardware .

        ------+---------+-------------------------------------------------------------------
          Bit | Name    | Description                                                       
        ------+---------+-------------------------------------------------------------------
           31 | DAC_ERR | This bit indicates the DAC cal cannot find the optimal DAC        
              |         | source selection                                                  
        ------+---------+-------------------------------------------------------------------
        15:00 | VAL     | Comparator Threshold Voltage corrected value. Bits have index     
              |         | Control bits - 15:10                                              
              |         | of matching current source, bits[9:0] have DAC_cal as per LVL_CAL 
              |         | equation.                                                         
              |         | 0x0000 = -1.4V, 0xffff = +6.0V                                    
        ------+---------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMPH_TH_REF']='''

    0x0E0C:    CMPH_TH_REF - Compare High Threshold Voltage

        This register specifies the Comparator Threshold level.  In order to establish the desired compare threshold voltage at the DUT pin, the
        reference level provided by this register is calibrated using data provided via the LVL_CAL coefficients. The result from the calibration
        process is then converted by the PE 16-bit DAC to the voltage presented at the PE's VOH input.   See CMP_TH_COR register for the corrected value
        realized by the hardware.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        15:00 | VAL   | Comparator Threshold reference value 
              |       | 0x0000 = -1.4V, 0xffff = +6.0V       
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMPL']='''

    0x01A0:    CMPL - Comparator low threshold level, 16 bit

        This register specifies the Comparator Low Threshold level. The DAC offset setting can be used to shift the voltage range up and down. This
        register cannot be read back inverted.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        15:00 | VAL   | Comparator Threshold reference value 
              |       | FFFFh = -1.3V nominal                
              |       | 0000h = 6.2V nominal                 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMPL_TH_COR']='''

    0x0E30:    CMPL_TH_COR - Compare Low Threshold Voltage

        This register reads back the Comparator High Threshold Voltage Corrected level (after applying lookup table ) as applied to the hardware.  It
        reflects the actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.CMPL register
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+---------+-------------------------------------------------------------------
          Bit | Name    | Description                                                       
        ------+---------+-------------------------------------------------------------------
           31 | DAC_ERR | This bit indicates the DAC cal cannot find the optimal DAC        
              |         | source selection                                                  
        ------+---------+-------------------------------------------------------------------
        15:00 | VAL     | Comparator Threshold Voltage corrected value. Bits have index     
              |         | Control bits - 15:10                                              
              |         | of matching current source, bits[9:0] have DAC_cal as per LVL_CAL 
              |         | equation.                                                         
              |         | 0x0000 = -1.4V, 0xffff = +6.0V                                    
        ------+---------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMPL_TH_REF']='''

    0x0E10:    CMPL_TH_REF - Compare Low Threshold Voltage

        This register specifies the Comparator Low Threshold level.  In order to establish the desired compare threshold voltage at the DUT pin, the
        reference level provided by this register is calibrated using data provided via the LVL_CAL coefficients. The result from the calibration
        process is then converted by the PE 16-bit DAC to the voltage presented at the PE's VOL input.   See CMPL_TH_COR register for the corrected
        value realized by the hardware.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        15:00 | VAL   | Comparator Threshold reference value 
              |       | 0x0000 = -1.4V, 0xffff = +6.0V       
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMP_CFG']='''

    0x01A8:    CMP_CFG - Comparator configuration and control

        Comparator configuration and control register.

        ------+------------------+-------------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                           
        ------+------------------+-------------------------------------------------------------------------------------------------------
           13 | RING_PULSE       | This bit generates a one shot pulse to initiate oscillations in the ring oscillator.                  
              |                  | Cleared automatically after pulse in generated.                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------
           12 | RLOAD_SRCSINK_WE |                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------
        11:07 | RLOAD_SRCSINK    | Driver common source and sink side RLOAD control for upper four (highest value)                       
              |                  | termination resistor values.                                                                          
              |                  | [4] = Unused                                                                                          
              |                  | [3] = RLOAD_SRCSINK[7]                                                                                
              |                  | [2] = RLOAD_SRCSINK[6]                                                                                
              |                  | [1] = RLOAD_SRCSINK[5]                                                                                
              |                  | [0] = RLOAD_SRCSINK[4]                                                                                
        ------+------------------+-------------------------------------------------------------------------------------------------------
           06 | RING_EN_WE       |                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------
           05 | RING_EN          | Writing a "1" enables vernier ring oscillator mode.                                                   
        ------+------------------+-------------------------------------------------------------------------------------------------------
           04 | FRC_CV_EN_WE     |                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------
           03 | FRC_CV_EN        | This bit forces the output value of the comparators to the values programmed into register            
              |                  | bits CVH_D and CVL_D.                                                                                 
              |                  | 0: Comparator outputs operate normally and respond to their input signal.                             
              |                  | 1: Comparator output states forced to the value store in registers CVH_D and CVL_D. When in this mode 
              |                  | this control overrides any signal seen at the input of the comparator..                               
        ------+------------------+-------------------------------------------------------------------------------------------------------
           02 | CVX_D_WE         |                                                                                                       
        ------+------------------+-------------------------------------------------------------------------------------------------------
           01 | CVH_D            | This bit is used to determine comparator high output value while FRC_CV_EN is high.                   
              |                  | 0: Force compare high comparator output to a logic low state.                                         
              |                  | 1: Force compare high comparator output to a logic high state.                                        
        ------+------------------+-------------------------------------------------------------------------------------------------------
           00 | CVL_D            | This bit is used to determine comparator low output value while FRC_CV_EN is high.                    
              |                  | 0: Force compare low comparator output to a logic low state.                                          
              |                  | 1: Force compare low comparator output to a logic high state.                                         
        ------+------------------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CMP_DIAG']='''

    0x01AC:    CMP_DIAG - Comparator diagnostic control

        Comparator and test loopback MUX diagnostics register.

        ------+------------+-----------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                             
        ------+------------+-----------------------------------------------------------------------------------------
           15 | COMPLO_MUX | This register reads the current output state of the test MUX following the compare low  
              |            | comparator..                                                                            
        ------+------------+-----------------------------------------------------------------------------------------
           14 | COMPHI_MUX | This register reads the current output state of the test MUX following the compare high 
              |            | comparator..                                                                            
        ------+------------+-----------------------------------------------------------------------------------------
           13 | STRBLO     | This register reads the current output state of the strobe low flip flop.               
        ------+------------+-----------------------------------------------------------------------------------------
           12 | STRBHI     | This register reads the current output state of the strobe high flip flop.              
        ------+------------+-----------------------------------------------------------------------------------------
           01 | CH         | State of the High comparator  data in SPEAR                                             
        ------+------------+-----------------------------------------------------------------------------------------
           00 | CL         | State of the Low comparator data in SPEAR                                               
        ------+------------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_BIST_CSR']='''

    0x1038:    CM_BIST_CSR - Capture Memory Built In Self Test Control and Status


        ------+-------------+------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                    
        ------+-------------+------------------------------------------------------------------------------------------------
           07 | EDAT_PTR_WE |                                                                                                
        ------+-------------+------------------------------------------------------------------------------------------------
        06:05 | EDAT_PTR    | Hydrant pointer for EDAT                                                                       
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
registry['help']['reg']['CM_BIST_DPTH']='''

    0x103C:    CM_BIST_DPTH - Capture Memory Built In Self Test Depth


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        29:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against,       
              |       | in number of bytes, starting from address zero. To test the entire memory, the value should 
              |       | be set to 0x3FFFFFFC.                                                                       
              |       | All SDRAM access is 4 bytes, therefore bits[1:0] are ignored and read back 0x0.             
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_BIST_EADR']='''

    0x1040:    CM_BIST_EADR - Capture Memory Built In Self Test Error Address


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        29:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid 
              |       | only when the error bit in CM_BIST_CSR is set.                                             
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_BIST_EDAT']='''

    0x1044:    CM_BIST_EDAT - Capture Memory Built In Self Test Error Bits

        Hydrant register for the 128 bits in the ram interface.

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        31:00 | BITS  | A value of one for any bit indicates a compare failure with the expected value. A value of       
              |       | zero indicates a good bit. This register is valid only when the error bit in CM_BIST_CSR is set. 
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CM_ERR']='''

    0x1048:    CM_ERR - Capture Memory Error Register


        ------+---------+-------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                         
        ------+---------+-------------------------------------------------------------------------------------
           04 | PLL_LCK | SDRAM controller PLL loss of lock error detect latch. A high indicates that the PLL 
              |         | lost lock some time after it was locked.                                            
        ------+---------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSC_CSR']='''

    0x101C:    CSC_CSR - Capture Store Control/Status Register

        This register controls the capture store cache and its status.

        ------+-------------+-------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                     
        ------+-------------+-------------------------------------------------------------------------------------------------
           26 | CSC_MEM_WR  | A '1' in this bit indicates that at least one memory location was written during the            
              |             | last capture.  This bit is reset by CGEN_CSR soft reset.  This bit can be used after capture    
              |             | completes to distinguish between CSC_PTR=0 meaning an empty memory or a full one.               
        ------+-------------+-------------------------------------------------------------------------------------------------
        25:24 | CSCTL_SM    | For debug only; value of the capture-store-control state machine                                
        ------+-------------+-------------------------------------------------------------------------------------------------
           23 | CAPT_OVF    | Capture Overflow. When high, this bit indicates that capture samples were received by           
              |             | the CSC after capture was completed.  Capture completes when CGEN_LEN entries are written to    
              |             | capture memory.  Any capture samples received after this point are not stored, and this flag is 
              |             | set to one.  The flag is cleared by writing the soft reset bit in CGEN_CSR.                     
        ------+-------------+-------------------------------------------------------------------------------------------------
           22 | CSC_MEM_END | Csc_mem_end is a bit that, when high, indicates capture wrote to the last location              
              |             | in memory.                                                                                      
              |             | Cleared on system reset and when the CSC_CSR is written.                                        
        ------+-------------+-------------------------------------------------------------------------------------------------
        21:20 | DIRTY       | "dirty" bits for the 2 CSC blocks; a "1" means the cache block has been written with new        
              |             | data that has not yet been flushed to DRAM, a "0" means a flush of this cache block is not      
              |             | required.                                                                                       
        ------+-------------+-------------------------------------------------------------------------------------------------
           10 | CSC_RST     | CSC reset; resets all control and status for CSC                                                
        ------+-------------+-------------------------------------------------------------------------------------------------
           02 | FLUSH_NOW   | Flush_now; writing a "1" forces a flush from the CSC to DRAM based on the current               
              |             | value of CSC_PTR                                                                                
        ------+-------------+-------------------------------------------------------------------------------------------------
           01 | AUTO_WE     | WE [0]                                                                                          
        ------+-------------+-------------------------------------------------------------------------------------------------
           00 | AUTO_FLUSH  | Auto-fetch, if "1" causes flush of "dirty" cache when required.                                 
        ------+-------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['CSC_PTR']='''

    0x1018:    CSC_PTR - Capture Store Pointer

        This register is the capture store pointer.
        The value in this register is the current capture address.
        This register works together with settings in CSC_CSR
        This register is reset to 0 on CGEN_CSR soft reset and VGEN_CSR_INIT_SEQ.  This means the first captured data in a pattern burst is stored at
        location 0.
        This register may be written with a new capture starting address. This may be done for multiple captures while the pattern burst is running,
        where the capture data is not immediately loaded into the cpu. However the address should be set to a 512 word (32bit) boundary to avoid
        overwriting any previously stored data. The CSC cache is not filled from the memory only flushed to the memory.
        The capture pointer is automatically incremented whenever capture data is valid at a given clock.
        A write to this register will clear all "dirty" bits in the CSC_CSR.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        26:00 | ADR   | Capture Store Pointer, location of a 32 bit word 
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC_CTRL']='''

    0x01B8:    DAC_CTRL - DAC configuration setting register

        DAC control registers.  These registers will be used for characterization, evaluation and diagnostic purposes.  The intention is to use the
        default values in production.

        ------+--------+-------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
        15:14 | OS_DVH | DAC offset control for DVH DAC.  Connected to the two MSB's of the DAC offset control.          
              |        | The two LSB's are tied to "00".                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        13:12 | OS_DVL | DAC offset control for DVL DAC.  Connected to the two MSB's of the DAC offset control.          
              |        | The two LSB's are tied to "00".                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        11:10 | OS_VTT | DAC offset control for VTT DAC.  Connected to the two MSB's of the DAC offset control.          
              |        | The two LSB's are tied to "00".                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        09:08 | OS_CH  | DAC offset control for CH DAC.  Connected to the two MSB's of the DAC offset control. The       
              |        | two LSB's are tied to "00".                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
        07:06 | OS_CL  | DAC offset control for CL DAC.  Connected to the two MSB's of the DAC offset control. The       
              |        | two LSB's are tied to "00".                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
        05:04 | OS_FI  | DAC offset control for FI DAC.  Connected to the two MSB's of the DAC offset control.           
              |        | The two LSB's are tied to "00".                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        03:02 | OS_FV  | DAC offset control for FV DAC.  Connected to the two MSB's of the DAC offset control. The       
              |        | two LSB's are tied to "00".                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
        01:00 | GAIN   | Common DAC gain control for all 16 bit DAC's (FV,FI,DVH,DVL,VTT,CH and CL).  NOTE: The          
              |        | gain control is not implemented in the analog amplifiers but is connected to the DAC core.  The 
              |        | analog amplifiers are designed for 1mA current range.  The ADC was not designed as expected so  
              |        | this setting must be changed from the default reset value of 2mA to 1mA.  Setting this value to 
              |        | a gain other than 1mA will result in either insufficient or excess range in all levels.         
              |        | 00 = 1mA                                                                                        
              |        | 01 = 2mA                                                                                        
              |        | 10 = 3mA                                                                                        
              |        | 11 = 4mA                                                                                        
        ------+--------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAC_PWRCTL']='''

    0x0104:    DAC_PWRCTL - DAC Power control setting register

        DAC enable control.  These power control bits are used for power dissipation optimization during power up and mode switching. This register
        should not be directly written by S/W! FPGA FW will control the bits in this register based on the SW PE mode selected.

        ------+------------+-----------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                             
        ------+------------+-----------------------------------------------------------------------------------------
           14 | FI_ENA_WE  |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           12 | FI_ENA     | Power up enable for FI level DAC. Controls "Enable DAC" pin on the FI DAC core.  The FI 
              |            | DAC "Enable Bias" pin is hardwired to a logic"1"                                        
        ------+------------+-----------------------------------------------------------------------------------------
           11 | FV_ENA_WE  |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           10 | FV_ENA     | Power up enable for FV level DAC. Controls "Enable DAC" pin on the FV DAC core.  The FV 
              |            | DAC "Enable Bias" pin is hardwired to a logic"1"                                        
        ------+------------+-----------------------------------------------------------------------------------------
           09 | CH_ENA_WE  |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           08 | CH_ENA     | Power up enable for the compare high level DAC. Controls "Enable DAC" pin on the CH DAC 
              |            | core.  The CH DAC "Enable Bias" pin is hardwired to a logic"1"                          
        ------+------------+-----------------------------------------------------------------------------------------
           07 | CL_ENA_WE  |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           06 | CL_ENA     | Power up enable for the compare low level DAC. Controls "Enable DAC" pin on the CL DAC  
              |            | core.  The CL DAC "Enable Bias" pin is hardwired to a logic"1"                          
        ------+------------+-----------------------------------------------------------------------------------------
           05 | DVH_ENA_WE |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           04 | DVH_ENA    | Power up enable for the DVH level DAC. Controls "Enable DAC" pin on the DVH DAC core.   
              |            | The DVH DAC "Enable Bias" pin is hardwired to a logic"1"                                
        ------+------------+-----------------------------------------------------------------------------------------
           03 | DVL_ENA_WE |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           02 | DVL_ENA    | Power up enable for the DVL level DAC. Controls "Enable DAC" pin on the DVL DAC core.   
              |            | The DVL DAC "Enable Bias" pin is hardwired to a logic"1"                                
        ------+------------+-----------------------------------------------------------------------------------------
           01 | VTT_ENA_WE |                                                                                         
        ------+------------+-----------------------------------------------------------------------------------------
           00 | VTT_ENA    | Power up enable for the VTT level DAC. Controls "Enable DAC" pin on the VTT DAC core.   
              |            | The VTT DAC "Enable Bias" pin is hardwired to a logic"1"                                
        ------+------------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DAT_SEL_CFG']='''

    0x0508:    DAT_SEL_CFG - Data Source Selection

        The low speed configuration maps DSP, RSP, MSP data generators to channels. These bits can then be selected under vector control by the PAT_SEL
        ram. This configuration is redundant, ignored if the PAT_SEL for the channel does not use DSPG/RSPG.

        ------+---------+-------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                         
        ------+---------+-------------------------------------------------------------------------------------
           17 | HOLD_WE |                                                                                     
        ------+---------+-------------------------------------------------------------------------------------
           16 | HOLD    | Enable HOLD in pattern select module. This recognizes Vector Data = 7 and holds the 
              |         | previous value of vector data.                                                      
        ------+---------+-------------------------------------------------------------------------------------
           15 | RSPC_WE | WE [13:8]                                                                           
        ------+---------+-------------------------------------------------------------------------------------
        13:11 | RSPG    | Selected RSP Generator Number                                                       
              |         | 0-7: configure this RSP generator for pattern select                                
        ------+---------+-------------------------------------------------------------------------------------
        10:08 | RSPC    | Selected RSP Channel Number from RSPG                                               
              |         | 0-7: configure this RSP channel for pattern select                                  
        ------+---------+-------------------------------------------------------------------------------------
           07 | DSPG_WE | WE [5:0]                                                                            
        ------+---------+-------------------------------------------------------------------------------------
        05:03 | DSPG    | Selected DSP Generator Number                                                       
              |         | 0-7: configure this DSP generator for pattern select                                
        ------+---------+-------------------------------------------------------------------------------------
        02:00 | DSPC    | Selected DSP Channel Number from DSPG                                               
              |         | 0-7: configure this DSP channel for pattern select                                  
        ------+---------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DCMP_CSR']='''

    0x05E0:    DCMP_CSR - Control and status bits for decompression


        ------+----------------+----------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                  
        ------+----------------+----------------------------------------------------------------------------------------------
           26 | LITE_WE        |                                                                                              
        ------+----------------+----------------------------------------------------------------------------------------------
           25 | LITE           | DCMP_DAT little endian                                                                       
              |                | 0:  defines bit31-24 as the first byte to be processed for DCMP_DAT                          
              |                | 1: will use bits 7:0 as first byte to be processed.                                          
        ------+----------------+----------------------------------------------------------------------------------------------
           24 | VMIF_FIFO_FULL | Vmif fifo went full                                                                          
        ------+----------------+----------------------------------------------------------------------------------------------
           23 | INST_ERR       | Illegal instruction received by vgen state machine                                           
        ------+----------------+----------------------------------------------------------------------------------------------
           22 | FRM_ERR        | Frame header not found                                                                       
        ------+----------------+----------------------------------------------------------------------------------------------
           21 | CRC8_ERR       | CRC-8 error found in last packet header                                                      
        ------+----------------+----------------------------------------------------------------------------------------------
           20 | CRC32_ERR      | CRC-32 error found in last packet                                                            
        ------+----------------+----------------------------------------------------------------------------------------------
        19:16 | VMIF_ST        | Vector memory interface state machine, for h/w debug only                                    
        ------+----------------+----------------------------------------------------------------------------------------------
        15:12 | VGEN_ST        | Vector generation state machine value, for h/w debug only                                    
        ------+----------------+----------------------------------------------------------------------------------------------
        11:08 | DCMP_ST        | Decompression state machine value, for h/w debug only                                        
        ------+----------------+----------------------------------------------------------------------------------------------
           07 | BUSY           | 1: Decompression module busy   0: Decompression done                                         
        ------+----------------+----------------------------------------------------------------------------------------------
           05 | FLUSH_PIPE_WE  |                                                                                              
        ------+----------------+----------------------------------------------------------------------------------------------
           04 | FLUSH_PIPE     | Write this bit at the end of the decompression data stream, to flush the pipeline and return 
              |                | the decompression state machine back to the idle state.                                      
        ------+----------------+----------------------------------------------------------------------------------------------
           03 | RST_WE         |                                                                                              
        ------+----------------+----------------------------------------------------------------------------------------------
           02 | RST            | Resets decompression state machines and FIFO pointers.                                       
        ------+----------------+----------------------------------------------------------------------------------------------
           01 | MODE_WE        |                                                                                              
        ------+----------------+----------------------------------------------------------------------------------------------
           00 | MODE           | 0: Parallel vector mode   1: Scan mode                                                       
        ------+----------------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DCMP_DAT']='''

    0x05E4:    DCMP_DAT - Compressed Pattern Data Port


        ------+-------+----------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                        
        ------+-------+----------------------------------------------------------------------------------------------------
        31:00 | CDAT  | Compressed Pattern Data Port. SW will use this per pin resource port to write the compressed data. 
              |       | FPGA is responsible to decompress the pattern data and store it in the external SODIMM memory.     
        ------+-------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSCSR']='''

    0x0300:    DDSCSR - DDS CSR

        Notes: This is the control register for the DDS chip on the Card. Reset to DDS Chip on the card is controlled from  RST field.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
           03 | BSYM  | 1- AD9912 is busy                                
        ------+-------+--------------------------------------------------
           02 | RST   | Write 1 to reset the external DDS, Self clearing 
              |       | Creates an ##ns pulse to drive fpga pin dds_rst  
        ------+-------+--------------------------------------------------
           01 | EN_WE |                                                  
        ------+-------+--------------------------------------------------
           00 | EN    | 0: Select CLKREF50 as LJC input to SPEAR         
              |       | 1: Select DDS clock as LJC input to SPEAR        
              |       | Directly drives fpga pin dds_ena                 
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSDAT0']='''

    0x0308:    DDSDAT0 - DDS Data0

        This is the LJC source AD9912 DDS Data 0 Register..

        ------+-------+------------------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                                
        ------+-------+------------------------------------------------------------------------------------------------------------
        31:00 | DAT   | DDS Data Bits (31 to 0)                                                                                    
              |       | DDS instructions and required data for the Main  DDS  are listed below ( See AD9912 registers for details) 
              |       | Inst. Data                                                                                                 
              |       | 0x10 0x0000,0000,0902,0099   Serial Config ( 6 bytes)                                                      
              |       | 0x11 0x0000,0000,0000,0090   Power/Reset (4 bytes)                                                         
              |       | 0x12 0x0000,0000,0004,0012   Clock ( 3 bytes) (def)                                                        
              |       | 0x13 0x0000,0000,0001,0000   CMOS divider (3 bytes) (def)                                                  
              |       | 0x14 0x0000,17D7,8400,0000  Freq Tuning Word, 50MHz (8 bytes)                                              
              |       | (Formula = 2^19 * FreqInHz)##                                                                              
              |       | 0x15 0x0000,0000,0000,0005  Doubler/Driver  (2 bytes) (def)                                                
              |       | 0x16 0x0000,0000,0000,01FF  DAC calibration  (2 bytes) (def)                                               
              |       | 0x17 0x0000,0000,0000,0000  Spur A  (5 bytes) (def)                                                        
              |       | 0x18 0x0000,0000,0000,0000  Spur B  (5 bytes) (def)                                                        
        ------+-------+------------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DDSDAT1']='''

    0x030C:    DDSDAT1 - DDS Data1

        This is the AD9912 DDS Data 1 Register..

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        31:00 | DAT   | DDS Data bits (63 to 32) 
              |       | See DDSDAT0 Register.    
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['DDSINST']='''

    0x0304:    DDSINST - DDS INST

        Notes: AD9912 DDS Select and Instruction.
        Writing to this register initiates a serial data transfer to the DDS on the card.  If the instruction represents a write transaction, data in
        the DDS data registers must be written first, followed by a write to this register.
        This control module uses the THC IP which supports 2 DDS chips hence the SEL bit in this register is present and should be written to 1.

        ------+---------+----------------------------------------------------------------------------
          Bit | Name    | Description                                                                
        ------+---------+----------------------------------------------------------------------------
           11 | SEL_WE  |                                                                            
        ------+---------+----------------------------------------------------------------------------
           09 | SEL     | DDS Select                                                                 
              |         | The SEL field is used to select 1 of 2 DDS's in the DDS controller module. 
              |         | SEL = 0      REFERENCE DDS (AD9956) NOT PRESENT                            
              |         | SEL = 1      MAIN DDS (AD9912) for LJC                                     
        ------+---------+----------------------------------------------------------------------------
           08 | INST_WE | WE [7:0]                                                                   
        ------+---------+----------------------------------------------------------------------------
           07 | RW      | 0 = perform a write transaction to DDS register                            
              |         | 1 = perform a read transaction from DDS register                           
        ------+---------+----------------------------------------------------------------------------
        06:00 | INST    | He following AD9912 Main DDS instructions are provided                     
              |         | (see AD9912 data sheet for details)                                        
              |         | Inst.   Description                                                        
              |         | 0x10 Serial Port Config 005-000  (6 bytes trans)                           
              |         | 0x11 Power Down and Reset 013-010 (4 bytes trans)                          
              |         | 0x12 System Clock Control 022-020  (3 bytes trans)                         
              |         | 0x13 CMOS Ouput Divider 106-104  (3 bytes trans)                           
              |         | 0x14 Frequency Tuning Word 1AD-1A6  (8 bytes trans)                        
              |         | 0x15 Doubler and Drivers 201-200  (2 bytes trans)                          
              |         | 0x16 DAC Calibration 40C-40B   (2 bytes trans)                             
              |         | 0x17 Spur A control 504-500  (5 bytes trans)                               
              |         | 0x18 Spur B control 504-500  (5 bytes trans)                               
        ------+---------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DEV_ID']='''

    0x000C:    DEV_ID - Manufacturers Device Identification

        This read only register stores the 12 bit manufacturers die identification number.

        ------+---------+---------------------------
          Bit | Name    | Description               
        ------+---------+---------------------------
        11:00 | CHIP_ID | Chip identification       
              |         | Elevate chip ID is 'EADh' 
        ------+---------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['DEV_REV']='''

    0x00FC:    DEV_REV - Device Revision

        This read only register stores the 12 bit revision code. This bit field is used by the software to determine compatibility with the hardware.

        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
        11:08 | MAJOR_REV | This bit field is incremented to indicate significant changes that require                       
              |           | modification of the software. First silicon starts at revision 0001.                             
        ------+-----------+--------------------------------------------------------------------------------------------------
        07:04 | MINOR_REV | This bit field is incremented to indicate minor changes that are 100% backwards                  
              |           | compatible with software for all previous versions of the chip. This could include adding of     
              |           | features or bug fixes that do not have any impact on software (i.e. stay disabled or don't       
              |           | impact previous behavior by default).  The functionality of the previous version is maintained   
              |           | without any changes to software. First silicon starts at revision 0001.                          
        ------+-----------+--------------------------------------------------------------------------------------------------
        03:00 | BUILD_REV | This bit field is incremented to indicate a modification that has no impact on                   
              |           | functionality or behavior.  These changes might include those for yield enhancement, reliability 
              |           | improvement or parametric shifts. Changes are 100% compatible with all previous versions of      
              |           | software. First silicon starts at revision 0001.                                                 
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DIAG']='''

    0x00F8:    DIAG - Diagnostic data

        This register is for Diagnostic purposes only and does not provide any other functionality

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
registry['help']['reg']['DMUX0']='''

    0x0028:    DMUX0 - Digital mux output 0

        DMUX0 signal and channel selection.

        ------+---------+--------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                  
        ------+---------+--------------------------------------------------------------------------------------------------------------
           14 | ENA_WE  |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
           13 | ENA     | Selects channel for per channel signals.                                                                     
              |         | 1 = Enable DMUX0 output.                                                                                     
        ------+---------+--------------------------------------------------------------------------------------------------------------
           12 | CHAN_WE |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
        11:09 | CHAN    | Selects channel for per channel signals.                                                                     
              |         | 000: Selects channel 0.                                                                                      
              |         | 111: Selects channel 7.                                                                                      
        ------+---------+--------------------------------------------------------------------------------------------------------------
           08 | GLBL_WE |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
           07 | GLBL    | Selects between channel or global signal groups defined by bits.                                             
              |         | Control bits - 5:0                                                                                           
              |         | 0: Selects per channel signal sources.                                                                       
              |         | 1: Selects global signal sources.                                                                            
        ------+---------+--------------------------------------------------------------------------------------------------------------
           06 | SEL_WE  |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
        05:00 | SEL     | Selects which internal digital signals are passed through DMUX0.  There are two groups of signals available, 
              |         | per channel signals and global signals.                                                                      
              |         | Per Channel  Global                                                                                          
              |         | 0 bcl_esff   t3_tsa[0]  bcl_esff configured by TGMODE_TST                                                    
              |         | 1 t3_dat                                           t3_tsa[1]                                                 
              |         | 2  t3_ioe                                           t3_tsa[2]                                                
              |         | 3 t6_dr                                             t3_tsa[3]                                                
              |         | 4                 t6_io                                             t3_tsa[4]                                
              |         | 5                 t6_stb                                            t3_tsa[5]                                
              |         | 6                 ch_a_dlo_qt                                  t5_bocd                                       
              |         | 7                 ch_a_dhi_qt                                  t6_bocs                                       
              |         | 8                 ch_a_doff_qt  unused                                                                       
              |         | 9                 ch_a_don_qt  unused                                                                        
              |         | 10               ch_a_stbla_qt  unused                                                                       
              |         | 11               ch_a_stblb_qt  unused                                                                       
              |         | 12               ch_a_stbha_qt  unused                                                                       
              |         | 13               ch_a_stblb_qt  unused                                                                       
              |         | 2-32 unused   unused                                                                                         
        ------+---------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DMUX1']='''

    0x002C:    DMUX1 - Digital mux output 1

        DMUX1 signal and channel selection.

        ------+---------+--------------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                                  
        ------+---------+--------------------------------------------------------------------------------------------------------------
           14 | ENA_WE  |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
           13 | ENA     | Selects channel for per channel signals.                                                                     
              |         | 1 = Enable DMUX1 output.                                                                                     
        ------+---------+--------------------------------------------------------------------------------------------------------------
           12 | CHAN_WE |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
        11:09 | CHAN    | Selects channel for per channel signals.                                                                     
              |         | 000: Selects channel 0.                                                                                      
              |         | 111: Selects channel 7.                                                                                      
        ------+---------+--------------------------------------------------------------------------------------------------------------
           08 | GLBL_WE |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
           07 | GLBL    | Selects between channel or global signal groups defined by bits.                                             
              |         | Control bits - 5:0                                                                                           
              |         | 0: Selects per channel signal sources.                                                                       
              |         | 1: Selects global signal sources.                                                                            
        ------+---------+--------------------------------------------------------------------------------------------------------------
           06 | SEL_WE  |                                                                                                              
        ------+---------+--------------------------------------------------------------------------------------------------------------
        05:00 | SEL     | Selects which internal digital signals are passed through DMUX1.  There are two groups of signals available, 
              |         | per channel signals and global signals.                                                                      
              |         | Per Channel  Global                                                                                          
              |         | 0 ach_esff   t3_tsa[0]  ach_esff configured by TGMODE_TST                                                    
              |         | 1 t3_dat                                           t3_tsa[1]                                                 
              |         | 2 t3_ioe                                           t3_tsa[2]                                                 
              |         | 3 t6_dr                                             t3_tsa[3]                                                
              |         | 4                 t6_io                                             t3_tsa[4]                                
              |         | 5                 t6_stb                                            t3_tsa[5]                                
              |         | 6                 ch_a_dlo_qt                                  t5_bocd                                       
              |         | 7                 ch_a_dhi_qt                                  t6_bocs                                       
              |         | 8                 ch_a_doff_qt                                                                               
              |         | 9                 ch_a_don_qt                                                                                
              |         | 10               ch_a_stbla_qt                                                                               
              |         | 11               ch_a_stblb_qt                                                                               
              |         | 12               ch_a_stbha_qt                                                                               
              |         | 13               ch_a_stblb_qt                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DRH_COR']='''

    0x0E20:    DRH_COR - Drive High Voltage Corrected value

        This register reads back the Drive High Voltage Corrected level (after applying lookup table ) as applied to the hardware.  It reflects the
        actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.DRVH register
        The MSB of this register will indicate if the user value is realized by the hardware.

        ------+---------+--------------------------------------------------------------------------
          Bit | Name    | Description                                                              
        ------+---------+--------------------------------------------------------------------------
           31 | DAC_ERR | This bit indicates the DAC cal cannot find the optimal DAC               
              |         | source selection                                                         
        ------+---------+--------------------------------------------------------------------------
        15:00 | VAL     | Drive High Voltage corrected value. Bits have index of                   
              |         | Control bits - 15:10                                                     
              |         | matching current source, bits[9:0] have DAC_cal as per LVL_CAL equation. 
              |         | 0x0000 = -1.4V, 0xffff = +6.0V                                           
        ------+---------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DRH_REF']='''

    0x0E00:    DRH_REF - Drive High Voltage reference value

        This register specifies the user Drive High Voltage level.  In order to establish the desired drive voltage at the DUT pin, the reference level
        provided by this register is calibrated using data provided via the LVL_CAL coefficients. The result from the calibration process is then
        converted by the PE 16-bit DAC to the voltage presented at the PE's VIH input.  See DRH_COR register for the corrected value realized by the
        hardware.

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        15:00 | VAL   | Drive High reference value     
              |       | 0x0000 = -1.4V, 0xffff = +6.0V 
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['DRL_COR']='''

    0x0E24:    DRL_COR - Drive Low Voltage Corrected value

        This register reads back the Drive Low Voltage Corrected level (after applying lookup table ) as applied to the hardware.  It reflects the
        actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.DRVL register
        The MSB of this register will indicate if the user value is realized by the hardware .

        ------+---------+--------------------------------------------------------------------------
          Bit | Name    | Description                                                              
        ------+---------+--------------------------------------------------------------------------
           31 | DAC_ERR | This bit indicates the DAC cal cannot find the optimal DAC               
              |         | source selection                                                         
        ------+---------+--------------------------------------------------------------------------
        15:00 | VAL     | Drive Low Voltage corrected value. Bits have index of                    
              |         | Control bits - 15:10                                                     
              |         | matching current source, bits[9:0] have DAC_cal as per LVL_CAL equation. 
              |         | 0x0000 = -1.4V, 0xffff = +6.0V                                           
        ------+---------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DRL_REF']='''

    0x0E04:    DRL_REF - Drive Low Voltage reference value

        This register specifies the user Drive Low Voltage level.  In order to establish the desired drive voltage at the DUT pin, the reference level
        provided by this register is calibrated using data provided via the LVL_CAL coefficients. The result from the calibration process is then
        converted by the PE 16-bit DAC to the voltage presented at the PE's VIL input.  See DRL_COR register for the corrected value realized by the
        hardware.

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        15:00 | VAL   | Drive Low reference value      
              |       | 0x0000 = -1.4V, 0xffff = +6.0V 
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['DRVH']='''

    0x0190:    DRVH - Drive high voltage Level, 16 bit

        This register specifies the Drive High Voltage level. The DAC offset setting can be used to shift the voltage range up and down. This register
        cannot be read back inverted.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        15:00 | VAL   | Drive High Voltage reference value. 
              |       | FFFFh = -1.1V nominal               
              |       | 0000h = 6.4V nominal                
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DRVL']='''

    0x0194:    DRVL - Drive low voltage level, 16 bit

        This register specifies the Drive Low Voltage level. The DAC offset setting can be used to shift the voltage range up and down. This register
        cannot be read back inverted.

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        15:00 | VAL   | Drive Low Voltage reference value. 
              |       | FFFFh = -1.1V nominal              
              |       | 0000h = 6.4V nominal               
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DRVR_MODE']='''

    0x0E48:    DRVR_MODE - Driver HV/HS and Slew Mode

        DRVR_MODE is the new method of choosing the driver mode.  Previously this function was provided in the HS_MODE register.  The HS_MODE register
        allowed the selection of either high speed or low speed/high voltage mode.  The DRVR_MODE register allows one of eight modes to be selected,
        including, but not limited to: high speed (HS), high voltage (HV), high voltage with slew control, or super speed (SS).  Super speed mode is
        intended for engineering use only.
        When this register is written, it does not affect levels calibration.  The contents of the COR registers are not affected until the next
        update of a DRH, DRL or VTERM REF register.  The LVL_CAL table will then use either its high or low speed values, depending on the value of
        DRVR_MODE_LEV.
        When this register is written, it does cause an immediate update of RLOAD and ROUT values, depending on whether high speed or high voltage
        mode is selected.
        Writing DRVR_MODE will also update the Spear chip PWRCTL register SLEW and BIAS fields according to the contents of DRVR_PWRCTL.  The bits in
        DRVR_PWRCTRL which are used to update Spear are selected based on the SLEW and LEV selections in this register.
        |SLEW      |LEV    |User Mode             |Selected mode for LVL_CAL, ROUT_CAL and      |DRVR_PWRCTL PTR        |DRVR_PWRCTL bits used for     |
        |          |       |                      |RLOAD_CAL registers                          |                       |Spear SLEW/BIAS update        |
        |0         |00     |High Voltage          |Low speed / High Voltage                     |0                      |[3:0]                         |
        |          |       |Slew Control          |                                             |                       |                              |
        |1         |00     |High Voltage          |Low speed / High Voltage                     |1                      |[7:4]                         |
        |1         |01     |High Speed            |High Speed                                   |3                      |[15:12]                       |
        |1         |11     |Super Speed           |High Speed                                   |7                      |[31:28]                       |

        ------+---------------+------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                    
        ------+---------------+------------------------------------------------------------------------------------------------
           06 | SS_CAL_ENA_WE |                                                                                                
        ------+---------------+------------------------------------------------------------------------------------------------
           05 | SS_CAL_ENA    | Enable the use of the LVL_CAL tables for super speed (if SS mode is set in DRVR_MODE register) 
        ------+---------------+------------------------------------------------------------------------------------------------
           04 | SLEW_WE       |                                                                                                
        ------+---------------+------------------------------------------------------------------------------------------------
           03 | SLEW          | 0: low slew rate                                                                               
              |               | 1: high slew rate                                                                              
        ------+---------------+------------------------------------------------------------------------------------------------
           02 | LEV_WE        |                                                                                                
        ------+---------------+------------------------------------------------------------------------------------------------
        01:00 | LEV           | 0:: HV use LVL_CAL tables for low speed                                                        
              |               | 1:: HS use LVL_CAL tables for high speed                                                       
              |               | 2: RSVD use LVL_CAL tables for low speed                                                       
              |               | 3: SS use LVL_CAL tables for high speed                                                        
        ------+---------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DRVR_PWRCTL']='''

    0x0E4C:    DRVR_PWRCTL - Driver Mode Spear PWR Control table

        When DRVR_MODE fields are written a write is generated to the SPEAR PWRCTL register SLEW and BIAS fields. The data selected from this register
        is selected by the combination of the DRVR_MODE fields such that
        PTR = SLEW*1 + LEV*2.

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        31:30 | SLEW7 | PWRCTL SLEW field setting for PTR = 7                            
        ------+-------+------------------------------------------------------------------
        29:28 | BIAS7 | PWRCTL BIAS field setting for PTR = 7          SS                
        ------+-------+------------------------------------------------------------------
        27:26 | SLEW6 | PWRCTL SLEW field setting for PTR = 6                            
        ------+-------+------------------------------------------------------------------
        25:24 | BIAS6 | PWRCTL BIAS field setting for PTR = 6                            
        ------+-------+------------------------------------------------------------------
        23:22 | SLEW5 | PWRCTL SLEW field setting for PTR = 5                            
        ------+-------+------------------------------------------------------------------
        21:20 | BIAS5 | PWRCTL BIAS field setting for PTR = 5                            
        ------+-------+------------------------------------------------------------------
        19:18 | SLEW4 | PWRCTL SLEW field setting for PTR = 4                            
        ------+-------+------------------------------------------------------------------
        17:16 | BIAS4 | PWRCTL BIAS field setting for PTR = 4                            
        ------+-------+------------------------------------------------------------------
        15:14 | SLEW3 | PWRCTL SLEW field setting for PTR = 3                            
        ------+-------+------------------------------------------------------------------
        13:12 | BIAS3 | PWRCTL BIAS field setting for PTR = 3           HS               
        ------+-------+------------------------------------------------------------------
        11:10 | SLEW2 | PWRCTL SLEW field setting for PTR = 2                            
        ------+-------+------------------------------------------------------------------
        09:08 | BIAS2 | PWRCTL BIAS field setting for PTR = 2                            
        ------+-------+------------------------------------------------------------------
        07:06 | SLEW1 | PWRCTL SLEW field setting for PTR = 1                            
        ------+-------+------------------------------------------------------------------
        05:04 | BIAS1 | PWRCTL BIAS field setting for PTR = 1           HV               
        ------+-------+------------------------------------------------------------------
        03:02 | SLEW0 | PWRCTL SLEW field setting for PTR = 0                            
        ------+-------+------------------------------------------------------------------
        01:00 | BIAS0 | PWRCTL BIAS field setting for PTR = 0            HV SLEW LIMITED 
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DRV_ROUT']='''

    0x018C:    DRV_ROUT - Adjust Driver output impedance

        Driver output resistance control register.  These 8 bits are used to trim the transistor portion of the driver output resistance. Use in
        conjunction with the register ANA_MISC_RO_SRCSNK[1:0] which has additional trimming of the series poly resistor.

        ------+------------+------------------------------------------
          Bit | Name       | Description                              
        ------+------------+------------------------------------------
           09 | RO_SRC_WE  |                                          
        ------+------------+------------------------------------------
        08:05 | RO_SRC     | These bits adjust driver output sourcing 
              |            | resistance. Nominal is 50?.              
              |            | 0111 = +3.5 ?                            
              |            | 0000 = 0%                                
              |            | 1000 = - 4 ?                             
        ------+------------+------------------------------------------
           04 | RO_SINK_WE |                                          
        ------+------------+------------------------------------------
        03:00 | RO_SINK    | These bits adjust driver output sinking  
              |            | resistance. Nominal is 50?.              
              |            | 0111 = +3.5 ?                            
              |            | 0000 = 0%                                
              |            | 1000 = - 4 ?                             
        ------+------------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DRV_TGMSK']='''

    0x0128:    DRV_TGMSK - Mask memory for TGDRV marker

        Timing Mask data for DRV. This register probably has no value to SW. Mainly used for debug and diagnostics.

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | DAT   | This is the mask data for the DRV TG memory entries 
              |       | Mask Address: (LSBs of TGPTR)                       
              |       | 00: associated with TGDRV addresses 0-15            
              |       | 01: associated with TGDRV addresses 16-31           
              |       | 10: associated with TGDRV addresses 32-47           
              |       | 11: associated with TGDRV addresses 48-63           
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPSOT_LEN']='''

    0x0410:    DSPSOT_LEN - SDRAM DSP Segment order table length

        Digital Send Pattern Segment Order Table length. Length in terms entries (4 x 32 bit words)

        ------+---------+-------------------------------------------------------------------
          Bit | Name    | Description                                                       
        ------+---------+-------------------------------------------------------------------
           17 | EN_WE   |                                                                   
        ------+---------+-------------------------------------------------------------------
           16 | EN      | Enable Prime function                                             
              |         | 0: segment table is not primed, table must be loaded by DSPSOC    
              |         | 1: enable Prime to fetch LGTH entries from VMEM_DAT at DSPSOT_PTR 
        ------+---------+-------------------------------------------------------------------
           15 | LGTH_WE |                                                                   
        ------+---------+-------------------------------------------------------------------
        10:00 | LGTH    | Segment table entries to be retrieved 1-1024                      
        ------+---------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSPSOT_PTR']='''

    0x040C:    DSPSOT_PTR - SDRAM DSP Segment order table start address

        Digital Send Pattern Segment Order Table Pointer contains the address (vector based) where the table is to be loaded from by the Prime function.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        29:00 | ADR   | Runtime Start address of the segment order table in SDRAM, vector address, load on a vector 
              |       | boundary.                                                                                   
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_CEN_CFG']='''

    0x0510:    DSP_CEN_CFG - DSP central configuration

        The low speed configuration configures the master DSPG module to the vector memory. These values are overridden by the DSP_SOC NCH/DSPG/C field
        when the pattern is executed. Only the MSPEN is preserved. The DAT_SEL_CFG register needs to use only the available channels.

        ------+----------+-------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                     
        ------+----------+-------------------------------------------------------------------------------------------------
           11 | MSPEN_WE |                                                                                                 
        ------+----------+-------------------------------------------------------------------------------------------------
           10 | MSPEN    | MSPG Control Enable                                                                             
              |          | 0: do not allow independent DSPG control, slave to DSPG instance 0                              
              |          | 1: enable control path for LOAD/NEXT from MSPG generator                                        
        ------+----------+-------------------------------------------------------------------------------------------------
           07 | DSPG_WE  | WE [6:0]                                                                                        
        ------+----------+-------------------------------------------------------------------------------------------------
        05:02 | DSPG     | DSP Generator Count                                                                             
              |          | 0: Disables DSP                                                                                 
              |          | 1-8: Number of DSP Generators enabled. Generator modules are enabled in order 0 through 7       
        ------+----------+-------------------------------------------------------------------------------------------------
        01:00 | DSPC     | DSP Channel Count mode                                                                          
              |          | This field sets the channel configuration for the 8 DSPG modules. This allows for (DSPG * DSPC) 
              |          | DSP channels where DSPG is 0..8, DSPC is 1,2,4,8                                                
              |          | Valid combinations use the highest value of DSPG.                                               
              |          | 0: 1 channel 0                                                                                  
              |          | 1: 2 channels 0, 4                                                                              
              |          | 2: 4 channels 0, 2, 4, 6                                                                        
              |          | 3: 8 channels 0,1,2,3,4,5,6,7                                                                   
        ------+----------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_CHN_CFG']='''

    0x0514:    DSP_CHN_CFG - DSP channel configuration


        ------+---------+--------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                
        ------+---------+--------------------------------------------------------------------------------------------
           03 | MSPG_WE |                                                                                            
        ------+---------+--------------------------------------------------------------------------------------------
        02:00 | MSPG    | Selects the MSPG to provide load and next control to the DSPG when running MSP vectors and 
              |         | MSPEN is true                                                                              
        ------+---------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_IPTR']='''

    0x0498:    DSP_IPTR - DSP current vector address

        The current pointer value

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        30:00 | ADR   | Current VMEM_DAT address in the DSP module 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_ISEG']='''

    0x049C:    DSP_ISEG - DSP current segment

        The current DSP segment table pointer value. This register can be written while executing a CPU loop to move to a new segment table entry. This
        may be done while executing from an existing entry. This write will mark any existing new segment cache dirty and cause a fetch from the DRAM.
        The fetch takes less than 1us and can be monitored in VGEN_CSR

        ------+--------+-----------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                   
        ------+--------+-----------------------------------------------------------------------------------------------
           08 | FETCH  | Initiate Fetch of vector from the pattern memory based on new segment pointer value. This bit 
              |        | resets to 0 on write.                                                                         
        ------+--------+-----------------------------------------------------------------------------------------------
           07 | ADR_WE |                                                                                               
        ------+--------+-----------------------------------------------------------------------------------------------
        06:00 | ADR    | Current segment                                                                               
        ------+--------+----------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_MEM']='''

    0x0580:    DSP_MEM - DSP vector memory

        This register provides the read write access to DSP vector cache memory which is organized as 128 words by 8 bits. Provided for diagnostic
        access, available only when pattern is not busy or in KAP.

        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        15:00 | DAT   | Vector data for 8 channels 2 bits per vector 
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_MEM_P']='''

    0x0584:    DSP_MEM_P - DSP vector memory pointer

        Pointer register incremented by access to KAP_MEM

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        11:00 | ADR   | The DSP_MEM address 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_SOC']='''

    0x0590:    DSP_SOC - DSP Segment order cache

        .The Digital Send Pattern Segment Order Cache, provides access to the cache which is normally loaded by the prime function. The cache has 128
        entries which are accessed sequentially starting at 0, by the pattern controllers. This cache provides the start address in the SODImm memory to
        access the DSP pattern data. The opcode Select will allow a new pointer value to be loaded during pattern execution. This cache is normally
        loaded in the Prime state of pattern execution, but this can be inhibited for debug.
        The entry TYPE and NCH/DSPG/DSPC impact the manner in which the DSP pattern must be stored in the main memory
        Configuration for SCAN patterns:
        DSPG   :  1   2   3   4   5   6   7   8 : DSP Channels available
        DSPC 1 :NCH=1 2   3   4   5   6   7   8 : 0
        2 :  -   -   -   -  10  12  14  16 : 0,4
        4 :  -   -   -   -  20  24  28  32 : 0,2,4,6
        8 :  -   -   -   -  40  48  56  64 : 0-7
        DSP - (DSPG number should match number of sites - when using MSPG)
        DSPG   :  1   2   3   4   5   6   7   8 : DSP Channels available
        DSPC 0 :NCH=1 2   3   4   5   6   7   8 : x1: 0
        1 :  2   4   6   8  10  12  14  16 : x2: 0,4
        2 :  4   8  12  16  20  24  28  32 : x4: 0,2,4,6
        3 :  8  16  24  32  40  48  56  64 : x8: 0-7

        ------+-------+------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                    
        ------+-------+------------------------------------------------------------------------------------------------
        31:00 | DAT   | Segment order entry, with data defined by the ADR field of DSP_SOC_P                           
              |       | Control bits - 1:0                                                                             
              |       | 0:[31:0] Start Adress                                                                          
              |       | Pattern vector start address in SODIMM                                                         
              |       | 1:[31:24] Type,                                                                                
              |       | 5: SCAN, 2 bits per channel                                                                    
              |       | 2: DSP 1 bit per channel                                                                       
              |       | 3: MDSP : 1 bit per channel, unique pattern per site                                           
              |       | if SCAN Type:                                                                                  
              |       | 1: [6:0]  Nchannels                                                                            
              |       | Number of channels in the segment. This is used to dynamically .modify the DSPG/DSPC           
              |       | configuration                                                                                  
              |       | if DSP Type                                                                                    
              |       | 1: [2:0] DSPC:                                                                                 
              |       | Number of channels per site, maps to                                                           
              |       | 0: x1, 1: x2, 2: x4, 3: x8 mode                                                                
              |       | in the DSPG and pattern configuration                                                          
              |       | 1:[6:3] DSPG valid 1 through 8                                                                 
              |       | Number of DSPG to run the pattern.                                                             
              |       | 2:[31:0]  LoopCount                                                                            
              |       | If SCAN this should be 1, else this is the number of times to execute the Loop Length, where 1 
              |       | executes once, 2 executes 2 times etc 0xFFFFFFFF is an infinite loop                           
              |       | 3:[31:0] I LoopLength                                                                          
              |       | If SCAN this is the total length of the scan chains, else this is the Loop Length              
        ------+-------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['DSP_SOC_P']='''

    0x0594:    DSP_SOC_P - DSP Segment order cache pointer

        Pointer register incremented by access to DSPSOC.

        ------+-------+--------------------
          Bit | Name  | Description        
        ------+-------+--------------------
        08:00 | ADR   | The DSPSOC address 
        ------+-------+-------------------- 
'''

#################################################################################
registry['help']['reg']['DSP_STPC']='''

    0x04A0:    DSP_STPC - DSP Test Counter

        The current next counter value

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        31:00 | DAT   | Current next count  in the DSP module 
        ------+-------+--------------------------------------- 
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

    0x0D68:    DUT_CONNECT - PE DCL/PMU  connection to DUT

        This register is used to connect/disconnect DCL/PMU to DUT.

        ------+-------------+----------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                  
        ------+-------------+----------------------------------------------------------------------------------------------
           31 | DBG_MODE_WE |                                                                                              
        ------+-------------+----------------------------------------------------------------------------------------------
           30 | DBG_MODE    | Debug mode to override FPGA State machines to setup PE connections to DUT.                   
              |             | A "1" in this bit field will override the connect/disconnect state machine logic in FPGA and 
              |             | give access to all PE registers.                                                             
              |             | A "0" in this bit field will allow FPGA to setup the PE registers based on the PMUI_CON and  
              |             | DCL_CON bit fields.                                                                          
              |             | Note: This DBG_MODE is intended to be used only by Diagnostics group and not by Software.    
        ------+-------------+----------------------------------------------------------------------------------------------
           05 | SAFE_EN_WE  |                                                                                              
        ------+-------------+----------------------------------------------------------------------------------------------
           04 | SAFE_EN     | If set, this bit is used to put the DUT pin in Safe mode if the DUT pin is disconnected      
              |             | from both the DCL and PMU.                                                                   
        ------+-------------+----------------------------------------------------------------------------------------------
           03 | PMU_CON_WE  |                                                                                              
        ------+-------------+----------------------------------------------------------------------------------------------
           02 | PMU_CON     | This field is used to connect/disconnect PMU to DUT.                                         
              |             | 0: Disconnect PMU from DUT.                                                                  
              |             | 1: Connect PMU to DUT.                                                                       
        ------+-------------+----------------------------------------------------------------------------------------------
           01 | DCL_CON_WE  |                                                                                              
        ------+-------------+----------------------------------------------------------------------------------------------
           00 | DCL_CON     | This field is used to connect/disconnect DCL to DUT.                                         
              |             | 0: Disconnect PE DCL from DUT.                                                               
              |             | 1:  Connect PE DCL to DUT.                                                                   
        ------+-------------+---------------------------------------------------------------------------------------------- 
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
registry['help']['reg']['EXTPLL_CSR']='''

    0x031C:    EXTPLL_CSR - PLL Control and Status

        This register is associated with the external PLL that is used to generate clocks for SPEAR. The default state is set to enable especially to
        avoid disturbing the 400MHz to the Spear chip and the divider in that chip creating the 200MHz clock use as the timing reference for marker
        generation and the stgpat-spear high speed tgen interface. If master clkref50 is removed for any reason, the ENA should be written to 0, then 1
        and a SYNC pulse generated after 500us delay to allow the part to power up correctly.

        ------+--------+------------------------------------------------------------
          Bit | Name   | Description                                                
        ------+--------+------------------------------------------------------------
           04 | SYNC   | Write 1 to generate an active low pulse based on clkref_50 
        ------+--------+------------------------------------------------------------
           03 | ENA_WE |                                                            
        ------+--------+------------------------------------------------------------
           02 | ENA    | Signal to pll                                              
        ------+--------+------------------------------------------------------------
           01 | UNLOCK | 1: unlocked since last cleared:                            
        ------+--------+------------------------------------------------------------
           00 | LOCK   | 1: locked since last cleared                               
        ------+--------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['EXT_TREF_CSR']='''

    0x0320:    EXT_TREF_CSR - Instrument TREF Control and Status

        The instrument TREF signal for calibration is controlled byt this register. It is only connected in segment 1 of the instrument. Note the period
        and offset are using the 50MHz reference clock and to be phase coherent to pattern start the moon period must be an integer number of 20ns
        cycles..

        ------+--------+---------------------------------------------------------------------
          Bit | Name   | Description                                                         
        ------+--------+---------------------------------------------------------------------
           24 | DLY_WE |                                                                     
        ------+--------+---------------------------------------------------------------------
        23:16 | DLY    | TREF delay after Pattern Start LSB is 20ns                          
        ------+--------+---------------------------------------------------------------------
           12 | PER_WE |                                                                     
        ------+--------+---------------------------------------------------------------------
        11:04 | PER    | TREF Period LSB 40ns, default is 200ns. Writing 0 will act as if 1. 
        ------+--------+---------------------------------------------------------------------
           01 | BYP_WE |                                                                     
        ------+--------+---------------------------------------------------------------------
           00 | BYP    | 0: TREF is the clocked version of the TREF_GATE signal              
              |        | 1: TREF is simply the board clkref_50 signal                        
        ------+--------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FCC_CSR']='''

    0x0464:    FCC_CSR - FCC Control Register

        Fails and Counters Control register

        ------+-------------+--------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                      
        ------+-------------+--------------------------------------------------------------------------------------------------
           19 | SM_WE       |                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
           18 | SM          | Stop mask, masks TCI so when set 1 the stop on count is TSTCA otherwise TSTCB                    
        ------+-------------+--------------------------------------------------------------------------------------------------
           17 | STPERR_WE   |                                                                                                  
        ------+-------------+--------------------------------------------------------------------------------------------------
           16 | STPERR      | Stop on PS_ERR pattern system error bit in STATUS register. The PS_ERR flag is pushed            
              |             | into the opcode HALTF decoder, causing the pattern to stop within 1 cycle of the error           
              |             | condition. Useful for debug.                                                                     
        ------+-------------+--------------------------------------------------------------------------------------------------
           14 | ST_HALT_FL  | A "1" in this bit indicates pattern was stopped due to an instructional fail,                    
              |             | "HALT-FAIL" opcode instruction. This bit will be self-cleared on Launch of a pattern. SW has     
              |             | access to clear this bit.                                                                        
        ------+-------------+--------------------------------------------------------------------------------------------------
           12 | ST_HALT     | A "1" in this bit indicates the pattern was stopped due to an "HALT" opcode                      
              |             | instruction. This bit will be self-cleared on Launch of a pattern. SW has access to clear this   
              |             | bit.                                                                                             
        ------+-------------+--------------------------------------------------------------------------------------------------
           11 | TRIG_WE     | WE [10:8]                                                                                        
        ------+-------------+--------------------------------------------------------------------------------------------------
           10 | TRIG_RSVD2  | Trigger Mode Reserved                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------------
           09 | TRIG_ON_CNT | Trigger mode on count, issues a trigger on its trigger signal in the cycle count                 
              |             | Control bits - 1                                                                                 
              |             | specified by FCC_TRC.                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------------
           08 | TRIG_RSVD1  | Trigger Mode Reserved                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------------
           07 | IF_WE       | WE [6:4]                                                                                         
        ------+-------------+--------------------------------------------------------------------------------------------------
           06 | IF_RSVD2    | Ignore Fail Reserved                                                                             
        ------+-------------+--------------------------------------------------------------------------------------------------
           05 | IF_ON_CNT   | Ignore Fail on count, sets Ignore Fail true until the number of cycles specified by              
              |             | FCC_IFC have been executed. Note that fails are prevented from being sent to the event switch by 
              |             | Ignore Fail unless the TCI/MATCH flag is set in VGEN_STAT                                        
        ------+-------------+--------------------------------------------------------------------------------------------------
           04 | IF_RSVD1    | Ignore Fail Reserved                                                                             
        ------+-------------+--------------------------------------------------------------------------------------------------
           03 | ST_WE       | WE [2:0]                                                                                         
        ------+-------------+--------------------------------------------------------------------------------------------------
           02 | ST_FL       | Stop Fail Mode, causes the Sequencer to EXIT when a global fail is received, gated by the        
              |             | ignore fail state.                                                                               
              |             | Note that the instrument fail data bandwidth is higher than the system global fail. This means   
              |             | that TSTCA in this mode may read back 1 count higher than the actual fail cycle number.          
        ------+-------------+--------------------------------------------------------------------------------------------------
           01 | ST_ON_CNT   | Stop on count mode, execute FCC_SOC tester cycles.                                               
        ------+-------------+--------------------------------------------------------------------------------------------------
           00 | ST_RSVD1    | Stop Mode Reserved                                                                               
        ------+-------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FCC_IFC']='''

    0x046C:    FCC_IFC - Ignore Fail Cycle Count

        Ignore Fail will be set for CNT[31:0] sequencer cycles from the start of the pattern run. This is combined with IFAIL opcode instructions, where
        this signal is OR'ed with the IFAIL generated by opcodes. It basically overrides the opcode when set.
        No IFAIL is generated unless enabled by Ignore Fail on Count mode in FCC_CSR.

        ------+-------+-------------------
          Bit | Name  | Description       
        ------+-------+-------------------
        31:00 | CNT   | IFAIL cycle count 
        ------+-------+------------------- 
'''

#################################################################################
registry['help']['reg']['FCC_SOC']='''

    0x0468:    FCC_SOC - Stop on Count value

        Stop on Count value enabled by SOC mode in FCC_CSR. This is the number of tester cycles to be executed. This overrides the Segment Order Table
        stop address if this count is met before the stop address is reached. Normally this matches TSTCB unless FCC_CSR_SM is set.

        ------+-------+------------------
          Bit | Name  | Description      
        ------+-------+------------------
        31:00 | CNT   | Stop cycle count 
        ------+-------+------------------ 
'''

#################################################################################
registry['help']['reg']['FCC_TRC']='''

    0x0470:    FCC_TRC - Trigger Cycle Count

        Trigger [1] will be set in sequencer cycle CNT[31:0] from the start of the pattern run.
        For example, a value of 1 will cause a trigger on the first cycle executed by the Sequencer
        No Trigger is generated unless enabled by Trigger on Count mode in FCC_CSR

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        31:00 | CNT   | Trigger cycle count 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['FCC_TSTCA']='''

    0x0474:    FCC_TSTCA - Test Cycle Counter A

        This is a counter which counts on seq_advance. It is counting sequencer cycles and not user vector cycles.
        This counter stops on first fail that is not masked by ignore fail, when Stop Fail Mode is set in FCC_CSR.
        This counter is NOT inhibited by Match Mode/test counter inhibit from opcode.
        This counter is implemented at pipe stage where the global fail return is valid. It is reset by csr_init.

        ------+-------+---------------
          Bit | Name  | Description   
        ------+-------+---------------
        31:00 | CNT   | Cycle count A 
        ------+-------+--------------- 
'''

#################################################################################
registry['help']['reg']['FCC_TSTCB']='''

    0x0478:    FCC_TSTCB - Test Cycle Counter B

        This is a counter which counts on seq_advance. It is counting sequencer cycles and not user vector cycles.
        This counter stops on first fail that is not masked by ignore fail, when Stop Fail Mode is set in FCC_CSR.
        This counter is inhibited by TCI (test count inhibit) from opcode.
        This counter is implemented at pipe stage where the global fail return is valid. It is reset by csr_init.

        ------+-------+---------------
          Bit | Name  | Description   
        ------+-------+---------------
        31:00 | CNT   | Cycle count B 
        ------+-------+--------------- 
'''

#################################################################################
registry['help']['reg']['FEATURE']='''

    0x0108:    FEATURE - Optional Feature present

        Feature list register for STGPAT. Available from 1.4.119 and 2.1.2. The default part in the database file is the 1.x.y series and the reset
        state identified in the table applies to the default part.

        ------+---------+-------------------------------------------------------
          Bit | Name    | Description                                           
        ------+---------+-------------------------------------------------------
           02 | SSC     | Source Synchronous Clock module is present            
        ------+---------+-------------------------------------------------------
           01 | MSPG    | Micro-sequencer Pattern Generator modules are present 
        ------+---------+-------------------------------------------------------
           00 | DEFAULT | 0: the default fpga version NOT loaded                
              |         | 1: the default fpga version IS loaded                 
        ------+---------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['FI']='''

    0x017C:    FI - PMU force Current level, 16 bit

        This register specifies the PMU Force Current Reference level.  The PMU FI loop uses the same DAC voltage range as is used for FV (-1.1V to
        +6.4V nominal).  The MI amplifier has a nominal output range of 0 to 2.5V with 1.25V corresponding to 0mA, so FI uses only 1/3 of the available
        DAC range over Spears specified current range.  Use care when programming the FI DAC to avoid forcing excess current as there is not a hardware
        current limit other than the range resistor in FI mode. The DAC offset setting can be used to shift the current range up and down.   This
        register cannot be read back inverted.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        15:00 | VAL   | The PMU Force Current value.          
              |       | FFFFh   much less than -50mA          
              |       | 7AE1h = -50mA, -2mA,- 200uA (nominal) 
              |       | 5037h = 0mA (nominal)                 
              |       | 258C  =  50mA, 2mA, 200uA (nominal)   
              |       | 0000h  much higher than 50mA          
        ------+-------+--------------------------------------- 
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
registry['help']['reg']['FV']='''

    0x0178:    FV - PMU force voltage level, 16 bit

        This register specifies the PMU Force Voltage level. The DAC offset setting can be used to shift the voltage range up and down.  This register
        cannot be read back inverted.

        ------+-------+------------------------------
          Bit | Name  | Description                  
        ------+-------+------------------------------
        15:00 | VAL   | The PMU Force Voltage value. 
              |       | FFFFh = -1.1V nominal        
              |       | 0000h = 6.4V nominal         
        ------+-------+------------------------------ 
'''

#################################################################################
registry['help']['reg']['GFC_FAIL_CNT']='''

    0x048C:    GFC_FAIL_CNT - Global Pin Fail Counter

        This counter is incremented when a fail is detected on any pin channel.
        The Ignore Fail commands will inhibit the counter from incrementing.
        The counter is reset by vgen_csr.init_seq

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
           31 | WRAP  | A "1" indicates the counter has wrapped. 
        ------+-------+------------------------------------------
        30:00 | VAL   | Global Pin fail count                    
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['GLBL_CTRL']='''

    0x0004:    GLBL_CTRL - Top Control Register


        ------+------------------+--------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                      
        ------+------------------+--------------------------------------------------------------------------------------------------
           15 | RB_INVERT_WE     |                                                                                                  
        ------+------------------+--------------------------------------------------------------------------------------------------
           14 | RB_INVERT        | Invert the read back data. Used to test Channel based Memories simultaneously. Only              
              |                  | inverts Channel based TG memories and registers, except channel registers documented as not      
              |                  | invertible.                                                                                      
        ------+------------------+--------------------------------------------------------------------------------------------------
           13 | CLK200_INVERT_WE |                                                                                                  
        ------+------------------+--------------------------------------------------------------------------------------------------
           12 | CLK200_INVERT    | Invert the divided CML 200MHz clock                                                              
        ------+------------------+--------------------------------------------------------------------------------------------------
           11 | LJC_FRC_WE       |                                                                                                  
        ------+------------------+--------------------------------------------------------------------------------------------------
        10:07 | LJC_FRC          | Force LJC clock divider on (normally controlled using TGDAT)                                     
              |                  | Bit 3 = controls channel pair 7/6 divider.                                                       
              |                  | Bit 2 = controls channel pair 5/4 divider.                                                       
              |                  | Bit 1 = controls channel pair 3/2 divider.                                                       
              |                  | Bit 0 = controls channel pair 1/0 divider.                                                       
        ------+------------------+--------------------------------------------------------------------------------------------------
           03 | RESET            | Writing this bit performs a full reset of the chip state machine. It does not reset the          
              |                  | SPIO registers.  The hardware reset must be used to reset the SPI registers to their default     
              |                  | values.                                                                                          
              |                  | NOTE:  Bits 2 and 3 actually perform the same function.                                          
        ------+------------------+--------------------------------------------------------------------------------------------------
           02 | PIPERST          | Pipeline reset, should be issued prior to pattern execution. At this time all pipeline           
              |                  | inputs BOCD, BOCS, TG_ST, TG_DR, TG_IO must be held at 0 by the device driving Spear. This reset 
              |                  | is applied to the period vernier accumulator, all pipeline fifo pointers, and strobe A/B toggle  
              |                  | flop.                                                                                            
              |                  | NOTE:  Bits 2 and 3 actually perform the same function.                                          
        ------+------------------+--------------------------------------------------------------------------------------------------
           01 | VERN_OVR_WE      |                                                                                                  
        ------+------------------+--------------------------------------------------------------------------------------------------
           00 | VERN_OVR         | 0:  Normal - Use TG path as the source of vernier data                                           
              |                  | 1:  Override - Use manual override registers TGOVR_DAT, TGOVR_IOE, TGOVR_STB0 and TGOVR_STB1 as  
              |                  | the source of vernier delay data.                                                                
        ------+------------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['GLBL_STAT']='''

    0x0000:    GLBL_STAT - Top Status Register

        This register contains all the global status.

        ------+-----------+------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                        
        ------+-----------+------------------------------------------------------------------------------------
           15 | LFSR_ERR  | LFSR register detected an error                                                    
        ------+-----------+------------------------------------------------------------------------------------
           14 | SPI_ERR   | SPI state machine detected an error. CS went away before enough clocks occurred to 
              |           | complete the bus transaction.                                                      
        ------+-----------+------------------------------------------------------------------------------------
           13 | SPI_CKERR | SPI interface received extra sck under CS. Extra clocks are ignored by SPI         
              |           | controller.                                                                        
        ------+-----------+------------------------------------------------------------------------------------ 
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
registry['help']['reg']['GWID_DAT']='''

    0x05F0:    GWID_DAT - Data for Parallel GWID table

        The GWID table used for parallel pattern decompression, provides 4kx3 lookup. Note that this Ram is actually the Cache rams for PVPG, so this
        is not available unless the pattern is in kAP or IDLE. This ram does not respond correctly to multiple resource selection or all_resource
        selection. After a write operation the pointer must be written prior to a read operation to ensure correct data is read. During decompression
        operations one of 64 GWID tables is selected based on SIG_ID.in the vector stream.

        ------+-------+-----------------------------------------------------------
          Bit | Name  | Description                                               
        ------+-------+-----------------------------------------------------------
        31:00 | DAT   | GWID table data                                           
              |       | if DCMP_CSR.MODE == 0, data is 8 x 3 bit parallel vectors 
              |       | 2:0: is the vector for GWID_P.PTR[8:0]*8 +0               
              |       | 6:4: is the vector for GWID_P.PTR[8:0]*8 +1               
              |       | ...                                                       
              |       | 30:28: is the vector for GWID_P.PTR[8:0]*8+7              
              |       | if DCMP_CSR.MODE== 1, data is 16 x 2 bit scan vectors     
              |       | 1:0: is the vector for GWID_P.PTR[11:3]+0                 
              |       | 3:2: is the vector for GWID_P.PTR[11:3]+1                 
              |       | ...                                                       
              |       | 31:30: is the vector for GWID_P.PTR[11:3]+15              
        ------+-------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['GWID_P']='''

    0x05EC:    GWID_P - Pointer to GWID table


        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        08:00 | PTR   | GWID table address for GWID tables.  Used to program the GWID table per channel in parallel mode 
              |       | only.  Auto-increments on access to GWID_DAT.                                                    
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['GWID_SCAN_DAT']='''

    0x05F4:    GWID_SCAN_DAT - Data for Scan GWID table

        This register contains the GWID lookup used for scan pattern decompression for each channel.

        ------+-------+---------------------------------------------------
          Bit | Name  | Description                                       
        ------+-------+---------------------------------------------------
        07:00 | DAT   | Scan GWID table values                            
              |       | Bits [1:0] contain 2-bit value for GWID address 0 
              |       | Bits [3:2] contain 2-bit value for GWID address 1 
              |       | Bits [5:4] contain 2-bit value for GWID address 2 
              |       | Bits [7:6] contain 2-bit value for GWID address 3 
        ------+-------+--------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_ARM_CTR']='''

    0x0788:    HIST_ARM_CTR - History Ram ARM counter


        ------+-------+----------------------------------------------------
          Bit | Name  | Description                                        
        ------+-------+----------------------------------------------------
        31:00 | DAT   | When the TSTCA matches this value logging is ARMed 
        ------+-------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_CHI_CLO']='''

    0x07A0:    HIST_CHI_CLO - History Ram high and low comparator state

        History Ram high and low comparator state as it sampled by the strobe

        ------+-------+----------------------------------------------------------
          Bit | Name  | Description                                              
        ------+-------+----------------------------------------------------------
        31:00 | DAT   | ADR[1:0]                                                 
              |       | 0:      Dat[31:0] - high comparator state for pins 31:0  
              |       | 1:      Dat[31:0] - high comparator state for pins 63:32 
              |       | 2:      Dat[31:0] - low comparator state for pins 31:0   
              |       | 3:      Dat[31:0] - low comparator state for pins 63:32  
        ------+-------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_CHI_CLO_P']='''

    0x079C:    HIST_CHI_CLO_P - History Ram high and low comparator pointer

        HIST_CHI_CLO is accessed as 1024 words x 128bits

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        11:00 | ADR   | History Ram high and low comparator state hydrant pointer. It has 1024 entries and 4 words 
              |       | per entry                                                                                  
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_CSR']='''

    0x0780:    HIST_CSR - Control of History Ram

        .The History ram log modes are controlled by this register. The ARM function prevents logging for the ARM cycle count while the Trigger function
        determines the end of the write stream.

        ------+-------------+----------------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                              
        ------+-------------+----------------------------------------------------------------------------------------------------------
           13 | MAX_FAIL_WE |                                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------------
           12 | MAX_FAIL    | Limits the number of writes to history ram caused by a single channel. Any single channel can            
              |             | only cause 16-18 writes to the ram. This prevents a single site from swamping the ram. Pin fail counters 
              |             | are no affected, reporting the full count of fails per pin.                                              
        ------+-------------+----------------------------------------------------------------------------------------------------------
           11 | KAP_WE      |                                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------------
           10 | KAP         | Enable the log to continue capturing entries during KAP pattern execution state. Normally logging is     
              |             | terminated on entering KAP.                                                                              
        ------+-------------+----------------------------------------------------------------------------------------------------------
           09 | TRIG_WE     |                                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------------
        08:07 | TRIG        | Wait for ARMed state then upon Triggering only 512 more locations are to be written if WRAP=0            
              |             | 0: Trigger off, logging is not stopped by the trigger                                                    
              |             | 1: Trigger on fail.                                                                                      
        ------+-------------+----------------------------------------------------------------------------------------------------------
           06 | ARM_WE      |                                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------------
        05:04 | ARM         | 0: ARM immediately                                                                                       
              |             | 1: ARM on count A. Do not write to log until HIST_ARM_CTR matches TSTCA                                  
              |             | 2: ARM on count B. Do not write to log until HIST_ARM_CTR matches TSTCB                                  
        ------+-------------+----------------------------------------------------------------------------------------------------------
           03 | WRAP_WE     |                                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------------
           02 | WRAP        | 0: stop logging at max address                                                                           
              |             | 1: wrap write address ptr at max value                                                                   
        ------+-------------+----------------------------------------------------------------------------------------------------------
           01 | ALL_WE      |                                                                                                          
        ------+-------------+----------------------------------------------------------------------------------------------------------
           00 | ALL         | 0: log only Failing cycles                                                                               
              |             | 1: log all cycles                                                                                        
        ------+-------------+---------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_DSPGCNT']='''

    0x07C8:    HIST_DSPGCNT - History Ram DSPG current Counter

        History Ram DSPG current count. This represents the number of dspg Next instructions, which move the dspg pattern one serial vector step at a
        time, in the current segment. The count starts from 1. Note that the count increment is 1 regardless of type scan or dsp in the segment table
        entry. There are 8 DSPG modules.

        ------+-------+---------------------------------------------------------------------------
          Bit | Name  | Description                                                               
        ------+-------+---------------------------------------------------------------------------
        23:00 | DAT   | DSPGn current count  ( n = 0..7 is DSPG module number for  each resource) 
        ------+-------+--------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_DSPGCNT_P']='''

    0x07C4:    HIST_DSPGCNT_P - History Ram DSPG Counter Pointer

        HIST_DSPGCNT is accessed as 1024 words x 30bits

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram DSPG current count hydrant pointer. It has 1024 entries and 1 words per entry 
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_DSPG_RSPG_ADR']='''

    0x07C0:    HIST_DSPG_RSPG_ADR - History Ram DSPG and RSPG current address

        History Ram DSPG current segment table address and RSPG current address.
        There are 8 DSPG and RSPG modules.

        ------+-------+----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                      
        ------+-------+----------------------------------------------------------------------------------
        06:00 | DSPG  | DSPGn current segment index ( n = 0..7 is DSPG module number for  each resource) 
        ------+-------+----------------------------------------------------------------------------------
        16:07 | RSPG  | RSPGn current address ( n = 0..7 is RSPG module number for  each resource)       
        ------+-------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_DSPG_RSPG_ADR_P']='''

    0x07BC:    HIST_DSPG_RSPG_ADR_P - History Ram DSPG and RSPG address pointer

        HIST_DSPG_RSPG_ADR is accessed as 1024 words x 17bits

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram DSPG, RSPG current address hydrant pointer. It has 1024 entries and 1 words per 
              |       | entry                                                                                       
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_FAILDAT']='''

    0x0798:    HIST_FAILDAT - History Ram Fail data

        History Ram fail data as it processed by the fail generation logic

        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        31:00 | DAT   | ADR[0]                                       
              |       | 0:      Dat[31:0] -fail data for pins 31:0   
              |       | 1:      Dat[31:0] - fail data for pins 63:32 
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_FAILDAT_P']='''

    0x0794:    HIST_FAILDAT_P - History Ram Fail data pointer

        HIST_FAILDAT is accessed as 1024 words x 64bits

        ------+-------+----------------------------------------------------------------------------------
          Bit | Name  | Description                                                                      
        ------+-------+----------------------------------------------------------------------------------
        10:00 | ADR   | History Ram fail data hydrant pointer. It has 1024 entries and 2 words per entry 
        ------+-------+---------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_FAILS']='''

    0x07D0:    HIST_FAILS - History Ram Fail flags state and fail count enable

        History Ram fail flags state  and fail count enable state for each MSPGn.
        There is 8 MSPG module and  n = 0..7 is MSPG module number for  each resource

        ------+-------------+-----------------------------------------
          Bit | Name        | Description                             
        ------+-------------+-----------------------------------------
        03:02 | FAIL_CNT_EN | Current state of fail count enable A, B 
        ------+-------------+-----------------------------------------
           01 | FAIL_IGF    | Current state of ignore fail flag       
        ------+-------------+-----------------------------------------
           00 | FAIL_GLB    | Global fail  sticky flag                
        ------+-------------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_FAILS_P']='''

    0x07CC:    HIST_FAILS_P - History Ram Fail flags state and fail count enable pointer

        HIST_FAILS is accessed as 1024 words x 4

        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram fail flags state and fail count enable state hydrant pointer. It has 1024 
              |       | entries and 1 words per entry                                                         
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_MSPGADR']='''

    0x07B8:    HIST_MSPGADR - History Ram MSPG current address

        History Ram MSPG current address. There are 8 MSPG modules.

        ------+-------+----------------------------------------------------------------------------
          Bit | Name  | Description                                                                
        ------+-------+----------------------------------------------------------------------------
        09:00 | DAT   | MSPGn current address ( n = 0..7 is MSPG module number for  each resource) 
        ------+-------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_MSPGADR_P']='''

    0x07B4:    HIST_MSPGADR_P - History Ram MSPG address pointer

        HIST_MSPGADR is accessed as 1024 words x 10bits

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram MSPG current address hydrant pointer. It has 1024 entries and 1 words per entry 
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_PATDAT']='''

    0x0790:    HIST_PATDAT - History Ram Final pattern data

        History Ram final pattern data as it shipped from TG to PE. There are three bits of pattern data (C,B,A) per pin per vector.

        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        31:00 | DAT   | ADR[2:0]                                     
              |       | 0:  A Dat[31:0] - patern data for pins 31:0  
              |       | 1:  A Dat[31:0] - patern data for pins 63:32 
              |       | 2:  B Dat[31:0] - patern data for pins 31:0  
              |       | 3:  B Dat[31:0] - patern data for pins 63:32 
              |       | 4:  C Dat[31:0] - patern data for pins 31:0  
              |       | 5:  C Dat[31:0] - patern data for pins 63:32 
              |       | 6:  Dat[31:0] - not used                     
              |       | 7:  Dat[31:0] - not used                     
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_PATDAT_P']='''

    0x078C:    HIST_PATDAT_P - History Ram Pattern data pointer

        HIST_PATDAT is accessed as 1024 words x 256bits

        ------+-------+-------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                         
        ------+-------+-------------------------------------------------------------------------------------
        12:00 | ADR   | History Ram pattern data hydrant pointer. It has 1024 entries and 8 words per entry 
        ------+-------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_PVPGADR']='''

    0x07A8:    HIST_PVPGADR - History Ram PVPG address  and DC state

        History Ram parallel pattern vector generator address and DC state

        ------+----------+--------------------------------------------------
          Bit | Name     | Description                                      
        ------+----------+--------------------------------------------------
           30 | DC_STATE | Indicates if this cycle is being captured by DCm 
        ------+----------+--------------------------------------------------
        29:00 | PVPGADR  | Parallel pattern vector generator address        
        ------+----------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_PVPGADR_P']='''

    0x07A4:    HIST_PVPGADR_P - History Ram PVPG address and DC state pointer

        HIST_PVPGADR is accessed as 1024 words x 32bits

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram parallel pattern vector generator address hydrant pointer. It has 1024 entries 
              |       | and 1 words per entry                                                                      
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_TCI_MSP']='''

    0x07D8:    HIST_TCI_MSP - History Ram TCI  and  MSP enable  states

        History Ram current state of test count inhibit and current master pattern generator enable

        ------+--------+-----------------------------------------
          Bit | Name   | Description                             
        ------+--------+-----------------------------------------
           01 | MSP_EN | Current Master pattern generator enable 
        ------+--------+-----------------------------------------
           00 | TCI    | Current state of test count inhibit     
        ------+--------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_TCI_MSP_P']='''

    0x07D4:    HIST_TCI_MSP_P - History Ram TCI  and  MSP enable  pointer

        HIST_TCI_MSP is accessed as 1024 words x 32bits

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram test count inhibit and  master pattern generator enable hydrant pointer. It has 
              |       | 1024 entries and 1 words per entry                                                          
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_TSADR']='''

    0x07E0:    HIST_TSADR - History Ram Time Set Address

        History Ram for current Time Set address. There are 8 MSPG modules, each can supply TSA to its 8 pin channel group. Resource 0 is used to supply
        the period address. This value is the modified result of the Time set hold function controlled by PAT_SEL_CFG.HLD_TSA.

        ------+-------+-------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                         
        ------+-------+-------------------------------------------------------------------------------------
        07:00 | DAT   | MSPGn current Time Set address ( n = 0..7 is MSPG module number for  each resource) 
        ------+-------+------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_TSADR_P']='''

    0x07DC:    HIST_TSADR_P - History Ram TSA  pointer

        HIST_TSADR is accessed as 1024 words x 8bits

        ------+-------+-----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                             
        ------+-------+-----------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram Time Set address hydrant pointer. It has 1024 entries and 1 words per entry 
        ------+-------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_TSTC']='''

    0x07B0:    HIST_TSTC - History Ram Test cycle counter

        History Ram test cycle counter

        ------+-------+--------------------
          Bit | Name  | Description        
        ------+-------+--------------------
        31:00 | TSTC  | Test cycle counter 
        ------+-------+-------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_TSTC_P']='''

    0x07AC:    HIST_TSTC_P - History Ram Test cycle counter pointer

        HIST_TSTC is accessed as 1024 words x 32bits

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        09:00 | ADR   | History Ram test cycle counter hydrant pointer. It has 1024 entries and 1 words per entry 
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HIST_WADR']='''

    0x0784:    HIST_WADR - Current Write Address of History Ram

        ..This is the write address pointer which is reset by init_seq.

        ------+-------+---------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                       
        ------+-------+---------------------------------------------------------------------------------------------------
           11 | WRTN  | 1: indicates the history ram has been written woth valid entries                                  
              |       | 0: no entries written since cleared by VGEN_CSR_INIT_SEQ                                          
        ------+-------+---------------------------------------------------------------------------------------------------
           10 | WRAP  | Indicates that the write pointer has wrapped during the test run                                  
        ------+-------+---------------------------------------------------------------------------------------------------
        09:00 | ADR   | Current value of the write address pointer, represents the last location to be written with data. 
        ------+-------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['HS_MODE']='''

    0x0E34:    HS_MODE - High Speed Mode Level calibration

        High Speed Mode for level calibration table selection. Changes to this register will not modify the contents of any COR registers. The next
        update of a DRH, DRL or VTERM REF register will use this value when selecting from LVL_CAL.
        Use of this register is deprecated. The DRVR_MODE register should be used. This is retained for backward compatibility. The DRVR_MODE_LEV field
        is ored with this bit.

        ------+---------+--------------------------------------
          Bit | Name    | Description                          
        ------+---------+--------------------------------------
           00 | HS_MODE | 0: use LVL_CAL tables for low speed  
              |         | 1: use LVL_CAL tables for high speed 
        ------+---------+-------------------------------------- 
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
registry['help']['reg']['IOE_TGMSK']='''

    0x012C:    IOE_TGMSK - Mask memory for the TGIOE marker

        Timing Mask data for IOE. This register probably has no value to SW. Mainly used for debug and diagnostics.

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | DAT   | This is the mask data for the IOE TG memory entries 
              |       | Mask Address: (LSBs of TGPTR)                       
              |       | 00: associated with TGIOE addresses 0- 15           
              |       | 01: associated with TGIOE addresses 16-31           
              |       | 10: associated with TGIOE addresses 32-47           
              |       | 11: associated with TGIOE addresses 48-63           
        ------+-------+----------------------------------------------------- 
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
registry['help']['reg']['KAPVEC_LEN']='''

    0x0430:    KAPVEC_LEN - SDRAM KAP pattern length

        Keep Alive Pattern Vector  length. Length in terms entries (4 x 32 bit words)

        ------+---------+-------------------------------------------------------------------
          Bit | Name    | Description                                                       
        ------+---------+-------------------------------------------------------------------
           17 | EN_WE   |                                                                   
        ------+---------+-------------------------------------------------------------------
           16 | EN      | Enable Prime function                                             
              |         | 0: segment table is not primed, table must be loaded by KAPVEC    
              |         | 1: enable Prime to fetch LGTH entries from VMEM_DAT at KAPVEC_PTR 
        ------+---------+-------------------------------------------------------------------
           15 | LGTH_WE |                                                                   
        ------+---------+-------------------------------------------------------------------
        08:00 | LGTH    | Number of entries to be retrieved, an entry is a user vector      
        ------+---------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['KAPVEC_PTR']='''

    0x042C:    KAPVEC_PTR - SDRAM KAP pattern start address

        Keep Alove Pattern Vector pattern Pointer contains  the address (vector address) where the cache KAPMEM is to be loaded from by the Prime
        function.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        29:00 | ADR   | Start address of the vector table in SDRAM, vector address load on 8 vector boundary. The 3 
              |       | lsb are ignored by the memory access module and set to 0.                                   
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['KAP_IPTR']='''

    0x04B4:    KAP_IPTR - KAP current vector address

        The current pointer value

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        09:00 | ADR   | Current address in the KAP module 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['KAP_MEM']='''

    0x0578:    KAP_MEM - KAP vector memory

        This register provides the read write access to KAP vector data memory which is organized as 256 words by 256 bits. Access, available only when
        pattern is not busy.

        ------+-------+-----------------------------------------
          Bit | Name  | Description                             
        ------+-------+-----------------------------------------
        31:00 | DAT   | A vector consists of 8 32 bit words     
              |       | 0-1: per channel vector data bit A      
              |       | 2-3: per channel vector data bit B      
              |       | 4-5: per channel vector data bit C      
              |       | 6-7: OPcode, operand and control fields 
        ------+-------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['KAP_MEM_P']='''

    0x057C:    KAP_MEM_P - KAP vector memory pointer

        Pointer register incremented by access to KAP_MEM

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        10:00 | ADR   | The KAP_MEM address 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['LFSR']='''

    0x00F4:    LFSR - Diagnostic LFSR

        This register is for diagnostic purposes only to determine the BER of the host interface

        ------+-------+--------------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                      
        ------+-------+--------------------------------------------------------------------------------------------------
        15:00 | SEED  | Current value for the 16-bit Fibonacci LFSR represented by the polynomial 2**(16) +              
              |       | 2**(15) + 2**(13) + 2**(4) + 1. Bit 0 is the LSB. Reading: this register causes it to advance to 
              |       | the next number in the sequence. Writing to this register updates the SEED and generates an      
              |       | error if the write value does not equal the next value in the sequence. See GLBL_STAT for the    
              |       | latched error bit. This register is meant to be used to validate the host bus integrity (BER)    
              |       | over a large number or writes or reads.                                                          
        ------+-------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LST_XFER']='''

    0x00EC:    LST_XFER - Last Host Transaction

        Last Host transfer

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
           15 | CMD   | Last Host transfer Read (0) or Write (1) Command 
        ------+-------+--------------------------------------------------
        11:08 | RSRC  | Last Host transfer Resource field                
        ------+-------+--------------------------------------------------
        06:00 | ADDR  | Last Host transfer Address                       
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LVL_CAL']='''

    0x0E18:    LVL_CAL - Levels Calibration Ram

        This register contains the 17-bit  current source and the 11-bit gain. Each current source represents level with DAC=0. The DAC span is 1024
        so the 64 sources are stored with each gain.
        DAC :  The MSB is sign bit and it's 1 if the DAC value is less than -1.4V. The 64 values in this field provide voltage level measurements
        corresponding to a DAC value of 0.
        LSB = 112.9e-6 (same as LSB of DRH_REF , DRL_REF, VTERM_REF, CMPH_TH_REF, CMPL_TH_REF )
        DAC_cal = (((reference - optimal DAC) x gain )  and gt; and gt;10) + (((reference - optimal DAC) x gain )  and gt; and gt;9)  and amp; 0x1
        COR value = DAC_cal | (optimal DAC index  and lt; and lt; 10)

        ------+-------+------------------------------------------------
          Bit | Name  | Description                                    
        ------+-------+------------------------------------------------
        27:17 | GAIN  | Calibration DAC : 0x400 = gain 1               
              |       | Lsb = (1/(2^10)) = 0.00098 = 0.1%              
              |       | The initial gain is 0x400                      
        ------+-------+------------------------------------------------
        16:00 | DAC   | Calibration DAC                                
              |       | 0-63 : apply for DRH in High Voltage mode      
              |       | 64-127 : apply for DRL in High Voltage mode    
              |       | 128-191 : apply for VTERM in High Voltage mode 
              |       | 192-255 : apply for DRH in High Speed mode     
              |       | 256-319 : apply for DRL in High speed mode     
              |       | 320-383 : apply for VTERM in High speed mode   
              |       | 384-447 : apply for CMPH                       
              |       | 448-511 : apply for CML                        
              |       | The initial value is as follows,               
              |       | 0x400 * LVL_CAL_P[5:0]                         
        ------+-------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['LVL_CAL_P']='''

    0x0E1C:    LVL_CAL_P - Levels Calibration Pointer

        This register contains the ram pointer for LVL_CAL

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        08:00 | ADR   | Pointer to LVL_CAL Ram 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['LVL_CAL_SS']='''

    0x0E50:    LVL_CAL_SS - Levels Calibration Ram (Super Speed

        This register contains the 17-bit  current source and the 11-bit gain. Each current source represents level with DAC=0. The DAC span is 1024
        so the 64 sources are stored with each gain.
        DAC :  The MSB is sign bit and it's 1 if the DAC value is less than -1.4V. The 64 values in this field provide voltage level measurements
        corresponding to a DAC value of 0.
        LSB = 112.9e-6 (same as LSB of DRH_REF , DRL_REF, VTERM_REF, CMPH_TH_REF, CMPL_TH_REF )
        DAC_cal = (((reference - optimal DAC) x gain )  and gt; and gt;10) + (((reference - optimal DAC) x gain )  and gt; and gt;9)  and amp; 0x1
        COR value = DAC_cal | (optimal DAC index  and lt; and lt; 10)

        ------+-------+-----------------------------------------------
          Bit | Name  | Description                                   
        ------+-------+-----------------------------------------------
        27:17 | GAIN  | Calibration DAC : 0x400 = gain 1              
              |       | Lsb = (1/(2^10)) = 0.00098 = 0.1%             
              |       | The initial gain is 0x400                     
        ------+-------+-----------------------------------------------
        16:00 | DAC   | Calibration DAC                               
              |       | 0-63 : apply for DRH in  Super Speed mode     
              |       | 64-127 : apply for DRL in Super Speed mode    
              |       | 128-191 : apply for VTERM in Super Speed mode 
              |       | The initial value is as follows,              
              |       | 0x400 * LVL_CAL_SS_P[5:0]                     
        ------+-------+----------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['LVL_CAL_SS_P']='''

    0x0E54:    LVL_CAL_SS_P - Levels Calibration Pointer

        This register contains the ram pointer for LVL_CAL_SS

        ------+-------+---------------------------
          Bit | Name  | Description               
        ------+-------+---------------------------
        07:00 | ADR   | Pointer to LVL_CAL_SS Ram 
        ------+-------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['LVL_STATUS']='''

    0x0D58:    LVL_STATUS - ADC/DAC/PE Busy status

        This register provides general Level status information for ADC/DAC/PE Interface.

        ------+----------+--------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                      
        ------+----------+--------------------------------------------------------------------------------------------------
           04 | PE_BERR  | ( pe bus error when pe register r/w is executed during adc measurement ) Note : when pe          
              |          | register is read during adc measurement it's not acceptable because the adc meas sequencer is    
              |          | accessing to pe so the read back data is 0xdeadbad5.                                             
        ------+----------+--------------------------------------------------------------------------------------------------
           03 | CAL_ERR  | No longer supported by the STGPAT FPGA. 1.4.106, reads back 0                                    
        ------+----------+--------------------------------------------------------------------------------------------------
           02 | PE_BUSY  | The Busy condition of the serial communication between the STGPAT FPGA and the PE device.        
              |          | 0 =  Communications not busy                                                                     
              |          | 1 =  Communications busy                                                                         
        ------+----------+--------------------------------------------------------------------------------------------------
           01 | ADC_BUSY | This field indicates the ADC measurement process is active.                                      
              |          | 0: ADC measurement process not active                                                            
              |          | 1: ADC measurement process active                                                                
        ------+----------+--------------------------------------------------------------------------------------------------
           00 | DAC_BUSY | This field indicates whether DAC levels are presently being updated.  The levels generation      
              |          | logic inside the FPGA only requires a few hundred nanoseconds to calculate the value that must   
              |          | be transmitted to the associated DAC.  However, the serial transmission link to the PE and the   
              |          | DAC's internal updating process are both slow.  This field is provided to determine when the new 
              |          | level is actually reflected at the DAC output.                                                   
              |          | 0: DAC level(s) update not active                                                                
              |          | 1: DAC level(s) update active (busy)                                                             
        ------+----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MOON_REF50_CNT']='''

    0x05B0:    MOON_REF50_CNT - REF50 Moon Count

        Timing Generator Moon Count. This time value is based on the period of the clkref_50 master clock. It represents a time interval where
        instruments with differing clock rates match precisely. The MSYNC signal loads this value into the Moon Counter. A Moon occurs in when the Moon
        counter is zero,

        ------+-------------+------------------------------------------------------------------------
          Bit | Name        | Description                                                            
        ------+-------------+------------------------------------------------------------------------
           31 | MSYNC_EN_WE |                                                                        
        ------+-------------+------------------------------------------------------------------------
           30 | MSYNC_EN    | Enable the incoming MSYNC pulse to reset all of the moon               
              |             | counters on the reference and variable clocks.. This bit is cleared by 
              |             | MSYNC.                                                                 
        ------+-------------+------------------------------------------------------------------------
           16 | CVAL_WE     |                                                                        
        ------+-------------+------------------------------------------------------------------------
        15:00 | CVAL        | Moon Ref50 period count,                                               
        ------+-------------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MSPVEC_LEN']='''

    0x0428:    MSPVEC_LEN - SDRAM MSP pattern length

        Mulit Site Pattern Vector  length. Length in terms entries (4 x 32 bit words)

        ------+---------+-------------------------------------------------------------------
          Bit | Name    | Description                                                       
        ------+---------+-------------------------------------------------------------------
           17 | EN_WE   |                                                                   
        ------+---------+-------------------------------------------------------------------
           16 | EN      | Enable Prime function                                             
              |         | 0: segment table is not primed, table must be loaded by MSPVEC    
              |         | 1: enable Prime to fetch LGTH entries from VMEM_DAT at MSPVEC_PTR 
        ------+---------+-------------------------------------------------------------------
           15 | LGTH_WE |                                                                   
        ------+---------+-------------------------------------------------------------------
        10:00 | LGTH    | Number of entries to be retrieved, an entry is a user vector      
        ------+---------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MSPVEC_PTR']='''

    0x0424:    MSPVEC_PTR - SDRAM MSP pattern start address

        Multi Site Pattern Vector pattern Pointer contains the address (vector address) where the cache RSPMEM is to be loaded from by the Prime
        function.

        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        29:00 | ADR   | Runtime Start address of the vector table in SDRAM, vector address, load on 8 vector 
              |       | boundary. The 3 lsb are ignored by the memory access module and set to 0.            
        ------+-------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MSP_CHN_CFG']='''

    0x0520:    MSP_CHN_CFG - MSP channel configuration

        The low speed configuration sets the channel count for the 8 independent MSPG modules.

        ------+----------+----------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                  
        ------+----------+----------------------------------------------------------------------------------------------
           31 | MSPGBSY  | Indicates this MSPG busy flag is set.                                                        
        ------+----------+----------------------------------------------------------------------------------------------
           11 | MSPID_WE |                                                                                              
        ------+----------+----------------------------------------------------------------------------------------------
        10:08 | MSPID    | MSPG ID number for sharing a Fail flag with other MSPG units. This allows multiple MSPG      
              |          | to be linked for higher pin count match patterns.There are up to 8 SF flags within the FPGA. 
              |          | 0-7: This MSPG contributes to fails and monitors fails on this ID number                     
        ------+----------+----------------------------------------------------------------------------------------------
           06 | PVG_WE   |                                                                                              
        ------+----------+----------------------------------------------------------------------------------------------
           05 | PVG      | Parallel vector group for prime function.                                                    
              |          | Redundant                                                                                    
        ------+----------+----------------------------------------------------------------------------------------------
           04 | CHN_WE   |                                                                                              
        ------+----------+----------------------------------------------------------------------------------------------
        03:00 | CHN      | MSP Channel Count                                                                            
              |          | 0: Disables MSP, the MPSG still executes the pattern but the seqf flag is masked and so it   
              |          | cannot contribute to the shared fail flag and dead_dut is inhibited.                         
              |          | 1-8: channels of data generated by the MSP                                                   
              |          | The MSP channel count is always 8 if this field is non-zero                                  
        ------+----------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MSP_FRAME']='''

    0x04C0:    MSP_FRAME - MSP Subroutine Frame Length

        MSP subroutine Frame length. When LGTH is set to a non-zero value it specifies the number of cycles such that the MSPG will return only when
        N*LGTH cycles have been executed. The CTR field reads back the current rame counter state. The CTR is loaded with LGTH when JSRM is executed.
        The CTR counts down to 1 and rolls over to LGTH until the RETurn is executed. The RET vector is held until the CTR is 1.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:16 | CTR   | Minimum length of a Frame loop, 5ns lsb. A loop is defined by the spacing between Set_Flag 
              |       | Frame 1 commands The lsb of the field is 5ns.                                              
        ------+-------+--------------------------------------------------------------------------------------------
        15:00 | LGTH  | Length of a Frame loop, where the MSPG exits after N*LGTH cycles                           
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MSP_IPTR']='''

    0x04B0:    MSP_IPTR - MSP current vector address

        The current pointer value

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        09:00 | ADR   | Current address in the MSP module 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['MSP_MEM']='''

    0x0570:    MSP_MEM - MSP vector memory

        This register provides the read write access to MSP vector data memory which is organized as 1024 words by 128 bits. Access available only when
        pattern is not busy or in KAP

        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        31:00 | DAT   | A vector consists of 4 32 bit words identified by the 2 lsb of the ADR 
              |       | 0: per channel vector data bit B[31:16], A [15:0]                      
              |       | 1: per channel vector data bit C[15:0]                                 
              |       | 2: Control fields                                                      
              |       | 3: OPcode, operand and control fields                                  
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['MSP_MEM_P']='''

    0x0574:    MSP_MEM_P - MSP vector memory pointer

        Pointer register incremented by access to KAP_MEM

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        11:00 | ADR   | The KAP_MEM address 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['MSP_STAT']='''

    0x04BC:    MSP_STAT - MSP Pattern Flag Status

        This staus register per MSPG reflects the flag and fail activity in the MSP sequencer. The EVAl opcode can inspect bit 10 MBSY only.

        ------+-----------+-----------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                             
        ------+-----------+-----------------------------------------------------------------------------------------
           30 | TRUE_FAIL | Latch to indicate synchronous fail occurred outside match loop.                         
        ------+-----------+-----------------------------------------------------------------------------------------
        25:22 | LP_TO     | LoopN Timeout                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------
           21 | RPT_TO    | Repeat Timeout                                                                          
        ------+-----------+-----------------------------------------------------------------------------------------
           20 | MTCH_TO   | Match Timeout                                                                           
        ------+-----------+-----------------------------------------------------------------------------------------
           11 | DDUT      | Dead DUT flag, used by the opcode SetFlag to record the state of the SEQF flag into the 
              |           | PFC_DEAD_DUT register                                                                   
        ------+-----------+-----------------------------------------------------------------------------------------
           10 | MBSY      | MSPG Busy flag set by JSRM and cleared in the MSPG executing RET                        
        ------+-----------+-----------------------------------------------------------------------------------------
           09 | FRM       | Frame Flag, indicating the vector sequencer is within a User Frame loop, Can be         
              |           | manipulated by opcode.                                                                  
        ------+-----------+-----------------------------------------------------------------------------------------
           08 | SEQF      | Sequencer Fail flag utilized in match mode.and selected by conditional opcode. Can be   
              |           | manipulated by opcode.                                                                  
        ------+-----------+-----------------------------------------------------------------------------------------
        07:00 | SEQ_FLG   | Flags, controlled by vector opcodes.                                                    
              |           | The flags in bits [7:4] can NOT be controlled by the CPU.                               
              |           | commands.                                                                               
              |           | 0000_0001 : Reserved                                                                    
              |           | 0000_0010 : Reserved                                                                    
              |           | 0000_0100 : Match active flag                                                           
              |           | 0000_1000 : IFAIL                                                                       
              |           | 0001_0000 : Reserved.                                                                   
              |           | 0010_0000 : General purpose flag F1                                                     
              |           | 0100_0000 : General purpose flag F2                                                     
              |           | 1000_0000 : General purpose flag F3                                                     
        ------+-----------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['MSYNC_DLY']='''

    0x05C4:    MSYNC_DLY - Moon Delay of lclMsync

        This register determines the number of clk_ref100 cycles to delay Msync for use with the moon and pattern start logic.  Most instruments will
        use the default value. The value of this register must be less than a moon period otherwise pattern start will not always synchronize to the
        same moon across instruments.
        Note: use of this register will affect the readings of the PAT_ST_MOON_CNT and PAT_ST_CLK_CNT registers. The result of this offset will need to
        be applied to pattern start alignment calculations for correct adjustment.

        ------+-------+----------------------------------------
          Bit | Name  | Description                            
        ------+-------+----------------------------------------
        15:00 | DLY   | Msync delay count in clk_ref100 cycles 
        ------+-------+---------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_RST']='''

    0x0104:    PAT_RST - Local Reset control

        Reset register for STGPAT.

        ------+---------------+--------------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                            
        ------+---------------+--------------------------------------------------------------------------------------------------------
           31 | ULCK50        | Indicates the clkref50 pll has gone unlocked since the last time the bit was cleared. This bit is      
              |               | reset by the stgpat input pin lcl_rst.                                                                 
        ------+---------------+--------------------------------------------------------------------------------------------------------
           17 | TGPEIF_TRI_WE |                                                                                                        
        ------+---------------+--------------------------------------------------------------------------------------------------------
           16 | TGPEIF_TRI    | Tristate the stgpat tgen interface outputs to spear. Useful for diagnostic purposes only               
        ------+---------------+--------------------------------------------------------------------------------------------------------
           10 | MAINT_ZQS_WE  |                                                                                                        
        ------+---------------+--------------------------------------------------------------------------------------------------------
           09 | MAINT_ZQS     | 0: no action                                                                                           
              |               | 1: enable ZQS semi automatic maintenance. Send ZQS command to the memory controllers on pattern prime, 
              |               | VGEN_CSR_INIT_SEQ                                                                                      
        ------+---------------+--------------------------------------------------------------------------------------------------------
           08 | DO_ZQS        | Write to 1 to send a ZQS command to the memory controllers for the vector sodimm and the dcm ram       
        ------+---------------+--------------------------------------------------------------------------------------------------------
           07 | TGPEPF_RST    | Reset the PE RX IN_FIFO and Post_Fifo. Use after phaser alignment and prior to RXT measurement         
        ------+---------------+--------------------------------------------------------------------------------------------------------
           06 | TGPEPH_RST    | Reset the phaser_out divviders module in the TG_PE high speed interface                                
        ------+---------------+--------------------------------------------------------------------------------------------------------
           05 | TGPEIF_RST    | Reset the phy blocks and registers associated with the TG-PE high speed interface                      
        ------+---------------+--------------------------------------------------------------------------------------------------------
           04 | MEMC_RST      | Reset the memory controllers. These are normally only reset by fpga load. This will cause the          
              |               | memory controller to recalibrate the interface and cause portions of the SODIMM and capture ram to be  
              |               | overwritten.                                                                                           
        ------+---------------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_SEL']='''

    0x0500:    PAT_SEL - Pattern Select Ram

        This memory contains the on the fly pattern selection control for each channel

        ------+--------+-------------------------------
          Bit | Name   | Description                   
        ------+--------+-------------------------------
           31 | PS7_WE |                               
        ------+--------+-------------------------------
        30:28 | PS7    | Pattern Select vector 7       
        ------+--------+-------------------------------
           27 | PS6_WE |                               
        ------+--------+-------------------------------
        26:24 | PS6    | Pattern Select vector 6       
        ------+--------+-------------------------------
           23 | PS5_WE |                               
        ------+--------+-------------------------------
        22:20 | PS5    | Pattern Select vector 5       
        ------+--------+-------------------------------
           19 | PS4_WE |                               
        ------+--------+-------------------------------
        18:16 | PS4    | Pattern Select vector 4       
        ------+--------+-------------------------------
           15 | PS3_WE |                               
        ------+--------+-------------------------------
        14:12 | PS3    | Pattern Select vector 3       
        ------+--------+-------------------------------
           11 | PS2_WE |                               
        ------+--------+-------------------------------
        10:08 | PS2    | Pattern Select vector 2       
        ------+--------+-------------------------------
           07 | PS1_WE |                               
        ------+--------+-------------------------------
        06:04 | PS1    | Pattern Select vector 1       
        ------+--------+-------------------------------
           03 | PS0_WE |                               
        ------+--------+-------------------------------
        02:00 | PS0    | Pattern Select vector 0       
              |        | 0: A,B,C from PVPG            
              |        | 1: A from DSPG, B,C from PVPG 
              |        | 2: A from RSPG, B,C from PVPG 
              |        | 3: A,B from DSPG, C from PVPG 
              |        | 4-7: same as 0                
        ------+--------+------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_SEL_CFG']='''

    0x05D8:    PAT_SEL_CFG - Pattern Select Control


        ------+------------+----------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                            
        ------+------------+----------------------------------------------------------------------------------------
           01 | HLD_TSA_WE |                                                                                        
        ------+------------+----------------------------------------------------------------------------------------
           00 | HLD_TSA    | Enable HOLD in pattern select module. This recognizes TSA = 255 and holds the previous 
              |            | value of TSA to the TGEN.                                                              
        ------+------------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_SEL_P']='''

    0x0504:    PAT_SEL_P - Pattern Select Ram pointer

        Pointer for PAT_SEL.

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        04:00 | ADR   | Address into PAT_SEL                                                                      
              |       | bits 2:0 are ignored at PAT_SEL ram, because the word contains 8 locations. This register 
              |       | increments by 8 on access to PAT_SEL                                                      
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_START_CLK_CNT']='''

    0x05C8:    PAT_START_CLK_CNT - Clk Count from Moon to pattern start

        This diagnostic measurement register latches the number of clock cycles since the last moon and prior to the pattern start pre-moon counter
        expiration via a pattern start from the EVSW. This is used for pattern start trigger alignment via the PAT_START_PM register.

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
        19:00 | VAL   | Number of REF100 clock cycles that have expired at the time the Pattern start trigger was 
              |       | received by the destination FPGA. This value is reset and enabled on Moon.                
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_START_CSR']='''

    0x05BC:    PAT_START_CSR - Pattern Start Control

        This register provides control and status of the Pattern Start event.

        ------+---------+-------------------------------------------------------------------
          Bit | Name    | Description                                                       
        ------+---------+-------------------------------------------------------------------
        07:04 | PSCTR   | A counter that increments each time pattern start go is generated 
        ------+---------+-------------------------------------------------------------------
           01 | MOON_WE |                                                                   
        ------+---------+-------------------------------------------------------------------
           00 | MOON    | 1: Select the Pattern start aligned to the moon event.            
              |         | 0: Select the Pattern start from the pre moon delay path.         
        ------+---------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_START_INST_T0']='''

    0x05C0:    PAT_START_INST_T0 - Instrument Coarse Offset

        Instrument T0 coarse timing offset from pattern start event. The pattern start event may be post moon counter alignment, PAT_START_CSR. The
        value of DAT must be the same across all GX1 instruments while the value SLT may vary. Note that SLT is added internally to the value of the DLY
        field in RES_LATENCY_CNT, to compensate for changing this field after resume event alignment has been performed.

        ------+--------+----------------------------------------------------
          Bit | Name   | Description                                        
        ------+--------+----------------------------------------------------
           24 | SLT_WE |                                                    
        ------+--------+----------------------------------------------------
        23:20 | SLT    | T0 coarse offset for GX1 to GX1 variation, 5ns lsb 
        ------+--------+----------------------------------------------------
           16 | DAT_WE |                                                    
        ------+--------+----------------------------------------------------
        15:00 | DAT    | T0 coarse offset for GX1 Instruments, 5ns lsb      
        ------+--------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_START_MOON_CNT']='''

    0x05B8:    PAT_START_MOON_CNT - Pattern start moon count status

        This register latches the number of moon cycles that have expired at the time the Pattern Start trigger was received from EVSW by the
        destination FPGA. This is used for debug purposes to verify all the instruments received the start trigger at the same moon cycle.

        ------+-------------+--------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                
        ------+-------------+--------------------------------------------------------------------------------------------
           31 | MSYNC_EN_WE |                                                                                            
        ------+-------------+--------------------------------------------------------------------------------------------
           30 | MSYNC_EN    | Enable the incoming MSYNC pulse to reset this counter. This bit is cleared by MSYNC        
        ------+-------------+--------------------------------------------------------------------------------------------
        19:00 | VAL         | Number of moon cycles that have expired at the time the Pattern start trigger was received 
              |             | by the destination FPGA. This value is reset and enabled on MSYNC.                         
        ------+-------------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_START_PM']='''

    0x05B4:    PAT_START_PM - Pre Moon delay register for Pattern start

        This register determines the pre moon delay of the pattern start trigger in terms of REF50 clock domain. It is used to align the Pattern start
        from EVSW, to be received by the destination FPGA(STGPAT for Stinger) at the same time across all instruments.

        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
        15:00 | DLY   | Pre moon delay of pattern start trigger in terms of REF50 clock domain. It is used to 
              |       | align, receiving of the pattern start signal, across all digital instruments.         
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PAT_TRG_DLY']='''

    0x04CC:    PAT_TRG_DLY - Pattern Trigger Delay alignment

        This sets the delay for the Pattern Trigger user events before sending them to the CPI. This is used to align Pattern Triggers generated by
        pattern opcode in the vector, with a pin trigger generated in the same vector at user time of 0ns. This is only the programmable part of the
        full delay requirement

        ------+--------+---------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                           
        ------+--------+---------------------------------------------------------------------------------------
           04 | DLY_WE |                                                                                       
        ------+--------+---------------------------------------------------------------------------------------
        03:00 | DLY    | A programmable delay for Pattern Trigger events generated in the vector. LSB is 10ns. 
        ------+--------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_C2_INVERT']='''

    0x08D8:    PE_C2_INVERT - PE clk200 Invert Enable

        PE clkref200 phase invert register. Writing this register will generate a write to the Spear CTRL register to invert the phase of the 200MHz
        clock using the PE_C2_TRAIN_CSR.INV_SPR bit as data..

        ------+----------+---------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                           
        ------+----------+---------------------------------------------------------------------------------------
           31 | DBG_WNR  | Debug bit to indicate RX post fifo was read while the write signal was low. (normally 
              |          | 0, but 1 justifies the use of the post fifo)                                          
        ------+----------+---------------------------------------------------------------------------------------
        30:28 | DBG_RDLY | Debug RX post fifo read enable delay counter state. (normally 3)                      
        ------+----------+---------------------------------------------------------------------------------------
           00 | GO       | Write to Spear                                                                        
        ------+----------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_C2_RSLT']='''

    0x08D4:    PE_C2_RSLT - PE Channel Group result

        PE clkref200 phase training results register. The result returned by the Spear is used to align channel 0 and channel 4. . The value in this
        register should match between channel 0 and channel 4 for each Spear. Changing the msb in PE_TX_BIT_SHIFT brings the two into alignment.

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        23:20 | NOK   | Quality of P results                                  
              |       | 0: indicates instability                              
              |       | 1: all 100 samples match                              
        ------+-------+-------------------------------------------------------
        19:18 | N3    | Result at offset 3, for negative clock sample (RX3:2) 
        ------+-------+-------------------------------------------------------
        17:16 | N2    | Result at offset 2, for negative clock sample (RX3:2) 
        ------+-------+-------------------------------------------------------
        15:14 | N1    | Result at offset 1, for negative clock sample (RX3:2) 
        ------+-------+-------------------------------------------------------
        13:12 | N0    | Result at offset 0, for negative clock sample (RX3:2) 
        ------+-------+-------------------------------------------------------
        11:08 | POK   | Quality of P results                                  
              |       | 0: indicates instability                              
              |       | 1: all 100 samples match                              
        ------+-------+-------------------------------------------------------
        07:06 | P3    | Result at offset 3 for positive clock sample (RX1:0)  
        ------+-------+-------------------------------------------------------
        05:04 | P2    | Result at offset 2, for positive clock sample (RX1:0) 
        ------+-------+-------------------------------------------------------
        03:02 | P1    | Result at offset 1, for positive clock sample (RX1:0) 
        ------+-------+-------------------------------------------------------
        01:00 | P0    | Result at offset 0, for positive clock sample (RX1:0) 
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_C2_TRAIN_CSR']='''

    0x08D0:    PE_C2_TRAIN_CSR - PE  Channel Group Training

        This register is used to kick off the training of the TX ST signal in the Spear device. Each resource controls one of two channel groups in a
        Spear device. For each of four offset values of 0ns, 5ns, 10ns, 15ns with respect clkref50, a serial data pattern 0001 (ST for channel 0) is
        transmitted to the Spear. The result returned by the Spear is used to align channel 0 and channel 4. . This provides alignment monitoring of the
        Stgpat TX interface as received in the Spear versus the clkref50, and is used to ensure matching the two channel groups' data in the Spear.
        The CLK200 invert detection circuitry is currently not used.
        Prior to writing GO the Spear device must be set to the appropriate loopback mode.
        This state machine also performs a loop back measurement of the TX-SPEAR-RX path that is returned in the RXRT field.
        This state machine also performs the measurement of the TX output path that is returned in PE_LPBK_RSLT.
        This register is only reset by TGPEIF_RST

        ------+---------------+------------------------------------------------------------------------------------------------
          Bit | Name          | Description                                                                                    
        ------+---------------+------------------------------------------------------------------------------------------------
           23 | PHS_MEAS_WE   |                                                                                                
        ------+---------------+------------------------------------------------------------------------------------------------
           22 | PHS_MEAS      | Constrain the state machine to run only the RXRT measure function, and not the Invert          
              |               | or TX output path measurement                                                                  
        ------+---------------+------------------------------------------------------------------------------------------------
        21:20 | PHS_RX        | Recorded value of the transmit data clkref50 phase at which the RXRT was detected              
        ------+---------------+------------------------------------------------------------------------------------------------
        18:12 | RXRT          | RX data round trip delay from TX data generation. This value indicates 5ns ticks in the        
              |               | data path. The alignment algorithm for RX_BIT_SHIFT WS field checks this value and moves WS to 
              |               | meet the target of ##                                                                          
              |               | This field holds at 0x20 to indicate no RX data found..                                        
        ------+---------------+------------------------------------------------------------------------------------------------
        09:08 | PHS_DET       | Recorded value of the spear clk200 phase.                                                      
        ------+---------------+------------------------------------------------------------------------------------------------
           06 | PHS_TARGET_WE |                                                                                                
        ------+---------------+------------------------------------------------------------------------------------------------
        05:04 | PHS_TARGET    | The standard value is 0x3                                                                      
        ------+---------------+------------------------------------------------------------------------------------------------
           03 | INV_SPR       | This is the result, indicating a required invert in the Spear clk200 to return it to           
              |               | the standard Phase, required. This bit is supplied to the PE interface to invert the phase of  
              |               | the clock in Spear when writing PE_C2_INVERT.INV                                               
        ------+---------------+------------------------------------------------------------------------------------------------
           02 | TERR          | Training error detected - occurs with unexpected results                                       
        ------+---------------+------------------------------------------------------------------------------------------------
           01 | BUSY          | Training busy bits corresponding to the 1 bit below                                            
        ------+---------------+------------------------------------------------------------------------------------------------
           00 | GO            | Start training and record the value of the spear clk200 feedback                               
        ------+---------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_LPBK_PHASE']='''

    0x08E4:    PE_LPBK_PHASE - PE transmit loop back phase

        FPGA PE Transmit loopback IDELAY adjustment. Nominal 78.125ps LSB. To calibrate the eye use PE_TX_TRAIN_CSR with PE_TRAIN_EN TXLP field set.
        Note this will produce results here, and in PE_TX_SWP_VAL_L, PE_TX_SWP_VAL_U, PE_TX_SWP_LTCH_L, PE_TX_SWP_LTCH_U, PE_TX_PHASE_MEAS while the TX
        phase delay will be preserved in PE_TX_PHASE

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        04:00 | VAL   | Direct access TX Loopback input delay value. The read of this register will return the   
              |       | calculated TX phase value, after the training is complete to find the center of the eye. 
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_LPBK_RSLT']='''

    0x08DC:    PE_LPBK_RSLT - PE transmit loop back delay

        This records the transmit delay on the tgdat signal for each spear 4-channel group. The output signal is looped back through an idelay element
        and ddr receiver to a detector which stops a counter. The counter is started by data sent to the transmit word shift module. This value is
        modified by word shift value and the delay in the write and read ports of the out_fifo, and the phaser clock delay setting. This is provided to
        allow alignment consistency post reset. This value is updated by the PE_C2_TRAIN_CSR state machine..

        ------+-------+-------------------------------
          Bit | Name  | Description                   
        ------+-------+-------------------------------
        07:00 | DLY   | Result with 1.25ns resolution 
        ------+-------+------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_BIT_SHIFT']='''

    0x08CC:    PE_RX_BIT_SHIFT - PE RX UI Bit shift value

        FPGA PE Receive UI bit shift adjustment control register. All adjustments are in UI steps.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
           07 | WS_WE |                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
        06:04 | WS    | Word shift for alignment to target value for RTDFF                                         
              |       | 0-6 are valid values, delays the received data in 5ns steps                                
        ------+-------+--------------------------------------------------------------------------------------------
           02 | BS_WE |                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
        01:00 | BS    | Bit shift value. Used after data eye is centered to correctly position the bits in channel 
              |       | 3-0 order across the interface.                                                            
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_PHASE']='''

    0x08C8:    PE_RX_PHASE - PE RX calculated phase value

        FPGA PE Receive PHY phaser adjustment control register. All PHY phaser adjustments are in 1/64th UI increments.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        05:00 | VAL   | Direct access RX Phase value. The read of this register will return the calculated RX phase 
              |       | value, after training is complete.                                                          
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_PHASE_MEAS']='''

    0x08C4:    PE_RX_PHASE_MEAS - PE RX phase measure results

        FPGA PE Receive PHY phaser measurement results. All PHY phaser values are in 1/64th UI increments.

        ------+--------+---------------------------
          Bit | Name   | Description               
        ------+--------+---------------------------
        31:24 | M1_VAL | Margin for high value     
        ------+--------+---------------------------
        23:16 | M0_VAL | Margin for low value      
        ------+--------+---------------------------
        15:08 | E1_VAL | Selected phase for Edge 1 
        ------+--------+---------------------------
        07:00 | E0_VAL | Selected phase for Edge 0 
        ------+--------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_RB']='''

    0x0888:    PE_RX_RB - PE Receive Read Back Data

        PE Receive data read back register, It contains 4 UI's data for diagnostic use.

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        27:24 | CH1   | PE receive data bits 
              |       | Control bits - 3:0   
        ------+-------+----------------------
        19:16 | CL1   | PE receive data bits 
              |       | Control bits - 3:0   
        ------+-------+----------------------
        11:08 | CH0   | PE receive data bits 
              |       | Control bits - 3:0   
        ------+-------+----------------------
        03:00 | CL0   | PE receive data bits 
              |       | Control bits - 3:0   
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_SWP_LTCH_L']='''

    0x08BC:    PE_RX_SWP_LTCH_L - PE RX Sweep Latch lower bits

        This register contains the metastable region of phaser taps across 1UI. It indicates a "1" in the region where metastable exists.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        31:00 | VAL   | Receive Training sweep latch bits 
              |       | Control bits - 31:0               
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_SWP_LTCH_U']='''

    0x08C0:    PE_RX_SWP_LTCH_U - PE RX Sweep Latch upper bits

        It contains the upper 32 bits of RX sweep latch results.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        31:00 | VAL   | Receive Training sweep latch bits 
              |       | Control bits - 63:32              
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_SWP_VAL_L']='''

    0x08B4:    PE_RX_SWP_VAL_L - PE RX Sweep Value lower bits

        This register contains the phaser sweep value results across 1UI. It indicates the region of known good 0's state, followed by metastable region
        and region of known good 1's state.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        31:00 | VAL   | Receive Training sweep value bits 
              |       | Control bits - 31:0               
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_SWP_VAL_U']='''

    0x08B8:    PE_RX_SWP_VAL_U - PE RX Sweep Value upper bits


        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        31:00 | VAL   | Receive Training sweep value bits 
              |       | Control bits - 63:32              
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_RX_TRAIN_CSR']='''

    0x08B0:    PE_RX_TRAIN_CSR - PE RX Training Control and

        PE training control and status register. This register is used to kick off the training on the PE interface. Each resource will control a group
        of RX pins, as these are trained in PE Phaser groups.

        ------+-------+---------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                           
        ------+-------+---------------------------------------------------------------------------------------
           03 | MERR  | Margin error detected - occurs when calculated phase select was set within 25% of the 
              |       | detected edge (less than or equal to 50% eye)                                         
        ------+-------+---------------------------------------------------------------------------------------
           02 | TERR  | Training error detected - occurs with unexpected calculated results such as no edge   
              |       | detected in UI window or a closed eye.                                                
        ------+-------+---------------------------------------------------------------------------------------
           01 | BUSY  | Training busy bits corresponding to the 1 bit below                                   
        ------+-------+---------------------------------------------------------------------------------------
           00 | RX    | Receive training sweep sequence start                                                 
        ------+-------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_TRAIN_EN']='''

    0x088C:    PE_TRAIN_EN - PE Training Compare Enable

        PE training compare enable, used to assist in training on the PE interface.
        Note: Some of the resources don't have a physical connection between the FPGA and PE, and on those bits, the compare enable is tied to "0" and
        SW will not have access to enable it.

        ------+----------+------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                        
        ------+----------+------------------------------------------------------------------------------------
           17 | VAL_LP1  | Compare enable for the TX DAT1 loopback. Do not set with bit VAL_CH1 or lower, for 
              |          | loopback measure only                                                              
        ------+----------+------------------------------------------------------------------------------------
           16 | VAL_LP0  | Compare enable for the TX DAT0 loopback. Do not set with bit VAL_CH1 or lower, for 
              |          | loopback measure only                                                              
        ------+----------+------------------------------------------------------------------------------------
           15 | VAL_CH1  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           14 | VAL_CL1  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           13 | VAL_CH0  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           12 | VAL_CL0  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           11 | VAL_BOC  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           10 | VAL_ST1  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           09 | VAL_IO1  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           08 | VAL_DR1  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           07 | VAL_IOE1 | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           06 | VAL_DAT1 | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           05 | VAL_TSA  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           04 | VAL_ST0  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           03 | VAL_IO0  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           02 | VAL_DR0  | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           01 | VAL_IOE0 | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------
           00 | VAL_DAT0 | Compare enable, a high will include the bit in training compare                    
        ------+----------+------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_TX_BIT_SHIFT']='''

    0x08AC:    PE_TX_BIT_SHIFT - PE TX UI Bit shift value

        FPGA PE Transmit UI bit shift adjustment control register. All adjustments are in UI steps.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
           07 | WS_WE |                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
        06:04 | WS    | Word shift for alignment to clkref50                                                       
              |       | 0-6 are valid values, delays the transmit data in 5ns steps                                
        ------+-------+--------------------------------------------------------------------------------------------
           02 | BS_WE |                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
        01:00 | BS    | Bit shift value. Used after data eye is centered to correctly position the bits in channel 
              |       | 3-0 order across the interface.                                                            
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_TX_FRC']='''

    0x0880:    PE_TX_FRC - PE Transmit Force Data

        PE transmit force data, used for diagnostics and training. Interface absorbs eight bits per sequencer clock, and there for the selections are
        various patterns used in training.

        ------+---------+-------------------------
          Bit | Name    | Description             
        ------+---------+-------------------------
        11:10 | DAT_TSA | Diagnostic pattern data 
        ------+---------+-------------------------
        09:08 | DAT_ST  | Diagnostic pattern data 
        ------+---------+-------------------------
        07:06 | DAT_IO  | Diagnostic pattern data 
        ------+---------+-------------------------
        05:04 | DAT_DR  | Diagnostic pattern data 
        ------+---------+-------------------------
        03:02 | DAT_IOE | Diagnostic pattern data 
        ------+---------+-------------------------
        01:00 | DAT_DAT | Diagnostic pattern data 
              |         | 0:0x00 (Low),           
              |         | 1:0xff (High),          
              |         | 2:0x55 (CLK),           
              |         | 3: LFSR8                
        ------+---------+------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_TX_FRC_MODE']='''

    0x0884:    PE_TX_FRC_MODE - PE Transmit Force Data Mode

        PE transmit/enable force data, used for diagnostics and training. Normal mode is pattern data driven by the sequencer.

        ------+--------+--------------------------------------------------------------------------
          Bit | Name   | Description                                                              
        ------+--------+--------------------------------------------------------------------------
           28 | EXP_WE |                                                                          
        ------+--------+--------------------------------------------------------------------------
        23:20 | EXP    | Data pattern to expect for passing condition                             
        ------+--------+--------------------------------------------------------------------------
           16 | DAT_WE |                                                                          
        ------+--------+--------------------------------------------------------------------------
        11:08 | DAT    | Data pattern to force                                                    
        ------+--------+--------------------------------------------------------------------------
           01 | SEL_WE |                                                                          
        ------+--------+--------------------------------------------------------------------------
           00 | SEL    | 0: Select Sequencer pattern data to drive the Tx and TxEn (Normal mode), 
              |        | 1: Select Diagnostic pattern data to drive the Tx and TxEn               
        ------+--------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_TX_PHASE']='''

    0x08A8:    PE_TX_PHASE - PE TX calculated phase value

        FPGA PE Transmit PHY phaser adjustment control register. All PHY phaser adjustments are in 1/64th UI increments.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        05:00 | VAL   | Direct access TX Phase value. The read of this register will return the calculated TX phase 
              |       | value, after the training is complete.                                                      
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_TX_PHASE_MEAS']='''

    0x08A4:    PE_TX_PHASE_MEAS - PE TX phase measure results

        FPGA PE Transmit PHY phaser measurement results. All PHY phaser values are in 1/64th UI increments.

        ------+--------+---------------------------
          Bit | Name   | Description               
        ------+--------+---------------------------
        31:24 | M1_VAL | Margin for high value     
        ------+--------+---------------------------
        23:16 | M0_VAL | Margin for low value      
        ------+--------+---------------------------
        15:08 | E1_VAL | Selected phase for Edge 1 
        ------+--------+---------------------------
        07:00 | E0_VAL | Selected phase for Edge 0 
        ------+--------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['PE_TX_SWP_LTCH_L']='''

    0x089C:    PE_TX_SWP_LTCH_L - PE TX Sweep Latch lower bits

        This register contains the metastable region of phaser taps across 1UI. It indicates a "1" in the region where metastable exists.

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        31:00 | VAL   | Transmit Training sweep latch bits 
              |       | Control bits - 31:0                
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_TX_SWP_LTCH_U']='''

    0x08A0:    PE_TX_SWP_LTCH_U - PE TX Sweep Latch upper bits

        It contains the upper 32 bits of TX sweep latch results.

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        31:00 | VAL   | Transmit Training sweep latch bits 
              |       | Control bits - 63:32               
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_TX_SWP_VAL_L']='''

    0x0894:    PE_TX_SWP_VAL_L - PE TX Sweep Value lower bits

        This register contains the phaser sweep value results across 1UI. It indicates the region of known good 0's state, followed by metastable region
        and region of known good 1's state.

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        31:00 | VAL   | Transmit Training sweep value bits 
              |       | Control bits - 31:0                
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_TX_SWP_VAL_U']='''

    0x0898:    PE_TX_SWP_VAL_U - PE TX Sweep Value upper bits

        This register contains the upper 32 bits of the sweep value.

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        31:00 | VAL   | Transmit Training sweep value bits 
              |       | Control bits - 63:32               
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PE_TX_TRAIN_CSR']='''

    0x0890:    PE_TX_TRAIN_CSR - PE TX Training Control and

        PE training control and status register. This register is used to kick off the training on the PE interface. Each resource will control a group
        of TX pins, as these are trained in PE Phaser groups.

        ------+----------+------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                    
        ------+----------+------------------------------------------------------------------------------------------------
           12 | MXPHS_WE |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
        11:06 | MXPHS    | Maximum allowed phase value in the search. This may be used to account for the actual          
              |          | range of the phaser or the idelay in the loop back path                                        
        ------+----------+------------------------------------------------------------------------------------------------
           05 | LVL_WE   |                                                                                                
        ------+----------+------------------------------------------------------------------------------------------------
           04 | LVL      | 1: expect a steady level matched on all 4 bits of the serial data. This iused in               
              |          | conjunction with Spear loopback mode whichsends the same data on all 4 bits to avoid unaligned 
              |          | RX problems.                                                                                   
              |          | 0: expect matching 4 bit pattern on the 4 bits of the serial data. This is used after the RX   
              |          | alignment is complete                                                                          
        ------+----------+------------------------------------------------------------------------------------------------
           03 | MERR     | Margin error detected - occurs when calculated phase select was set within 25% of the          
              |          | detected edge ( less than or equal to 50% eye)                                                 
        ------+----------+------------------------------------------------------------------------------------------------
           02 | TERR     | Training error detected - occurs with unexpected calculated results such as no edge            
              |          | detected in UI window or a closed eye.                                                         
        ------+----------+------------------------------------------------------------------------------------------------
           01 | BUSY     | Training busy bits corresponding to the 1 bit below                                            
        ------+----------+------------------------------------------------------------------------------------------------
           00 | TX       | Transmit training sweep sequence start                                                         
        ------+----------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PFC_DEAD_DUT']='''

    0x0488:    PFC_DEAD_DUT - MSPG Dead Dut

        This register is loaded by the SetFlag DeadDut instruction. The optimum time to do this is after a match loop that has timed out. The SEQF flag
        for the MSPG is loaded into this register. When a bit in this register is loaded with a 1 the SFAIL into the corresponding MSPG is forced to
        0.This register is reset by VGEN_CSR.init_seq.

        ------+-------+--------------------------------------------------------------------
          Bit | Name  | Description                                                        
        ------+-------+--------------------------------------------------------------------
        15:08 | SEQF  | Each bit represents the current state of the SEQF flag in the MSPG 
        ------+-------+--------------------------------------------------------------------
        07:00 | DEAD  | Each bit represents one of the 8 MSPG modules, inhibits fails      
        ------+-------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PFC_FAIL']='''

    0x047C:    PFC_FAIL - Pin Fail

        This register provides 1 bit per channel indicating the channel Failed. Fails are not recorded for vectors where IFAIL is true.The register is
        reset by vgen_csr.init_seq

        ------+-------+-----------------------------
          Bit | Name  | Description                 
        ------+-------+-----------------------------
        31:00 | FAIL  | [0] == 1 channel 0 failed   
              |       | [1] == 1 channel 1 failed   
              |       | ...                         
              |       | [31] == 1 channel 31 failed 
        ------+-------+----------------------------- 
'''

#################################################################################
registry['help']['reg']['PFC_FAIL_CNTA']='''

    0x0480:    PFC_FAIL_CNTA - Pin Fail Counter A

        This counter is incremented by the channel fail input, when enabled by the FCA field of the vector.
        The Ignore Fail commands will inhibit the counter from incrementing. The counter is reset by vgen_csr.init_seq. The FCA control is preset to
        enable by init_seq.

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
           31 | WRAP  | A "1" indicates the counter has wrapped. 
        ------+-------+------------------------------------------
        30:00 | VAL   | Pin fail count                           
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PFC_FAIL_CNTB']='''

    0x0484:    PFC_FAIL_CNTB - Pin Fail Counter B

        This counter is incremented by the channel fail input, when enabled by the FCB field of the vector.
        The Ignore Fail commands will inhibit the counter from incrementing. The counter is reset by vgen_csr.init_seq. The FCB control is preset to
        enable by init_seq.

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
           31 | WRAP  | A "1" indicates the counter has wrapped. 
        ------+-------+------------------------------------------
        30:00 | VAL   | Pin fail count                           
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PMU_ADC']='''

    0x0D04:    PMU_ADC - PMU ADC readback

        This register is used to read PMU voltages/currents measured by the PE. The ADC is 18 bits with 10V reference and bipolar measurement.

        ------+-------------+---------------------------------------------------------------
          Bit | Name        | Description                                                   
        ------+-------------+---------------------------------------------------------------
           19 | TRIGGERED   | A "1" in this field indicates the requested                   
              |             | measurement was collected and stored in the ADC Read field. A 
              |             | Write to this bit field will clear the bit.                   
        ------+-------------+---------------------------------------------------------------
           18 | ADC_READ_WE | WE [17:0]                                                     
        ------+-------------+---------------------------------------------------------------
        17:00 | ADC         | 2's complement representation of measured voltage             
              |             | (averaged result)                                             
        ------+-------------+--------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_ADC_CAL']='''

    0x0D08:    PMU_ADC_CAL - PMU ADC Calibration value

        This memory contains the 18-bit coefficients  used for calibrating the PMU_ADC MEASURED value.  It is used to guarantee the encoding of PMU_ADC
        MEASURED when measuring a voltage or when measuring a current without regard to errors introduced by the common mode performance of the PMU.
        If ADC_CAL_INH=1 in ADC_CAL_MODE register, the correction to the measured value will be bypassed.
        PMU_ADC_CAL_CM register is used for setting common mode correction when measuring current.
        If ADC_CAL_CM_INH = 0 in ADC_CAL_MODE register, the Common Mode corrections are applied to the   PMU_ADC_MEASURED value.
        The difference between the 0 V encodings, of the ADC and PMU_ADC MEASURED ranges is corrected in the FPGA as part of the pre-scaling, before the
        GAIN and OFFSET corrections are applied.

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        17:00 | CN    | C0-3 coefficients for calibration of the raw ADC data 
              |       | 0-3  MV Voltage mode                                  
              |       | 4-7: MI I0 range                                      
              |       | 8-11: MI I1 range                                     
              |       | 12-15: MI I2 range                                    
              |       | 16-19: MI I3 range                                    
              |       | 20-23: MI I4 range                                    
              |       | The LSB column shows C0 only, for others:             
              |       | C1: 1/(2**17)                                         
              |       | C2: 1/((2**34) *C0_LSB)                               
              |       | C3: 1/((2**51)*C0_LSB**2)                             
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_ADC_CAL_P']='''

    0x0D0C:    PMU_ADC_CAL_P - PMU ADC Calibration pointer

        During ADC Current Measurement mode, Software will handle the voltage to current conversion based on the current range resistor. To support
        this, the current lsb values are multiplied by 8.

        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        07:00 | ADR   | Pointer to PMU_ADC_CAL Ram 
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_ADC_CSR']='''

    0x0D00:    PMU_ADC_CSR - PMU ADC control

        This register is used to control the averaging of ADC data samples. To measure a group of pins the RSRC is recorded when the GO bit is set and a
        state machine cycles through pins 0,2,4,6 and through pins 1,3,5,7 in each 8 pin Spear. The channels selected are indicated by the Resource
        field used to access this register. A single resource will cause only that resource to be measured whereas a multiple resource write of this
        register using the RSRC_MSK will measure all resources where the resource mask it is enabled. The state machine accesses the ADCBUS_SEL register
        in Spear to connect each channel before pausing for ADC_MEAS_STIME.DLY then recording measurements.

        ------+---------+---------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                 
        ------+---------+---------------------------------------------------------------------------------------------
           12 | ABORT   | Abort the current measurement, move to a non-busy state ready for another GO                
        ------+---------+---------------------------------------------------------------------------------------------
           11 | GO      | Start collecting ADC samples and computing averages. Clears current data accumulators.      
              |         | Walks through channels indicated by resource field. See LVL_STATUS.ADC_BUSY which indicates 
              |         | requested samples have been collected (11us *SMPL*AVG)                                      
        ------+---------+---------------------------------------------------------------------------------------------
           10 | SMPL_WE |                                                                                             
        ------+---------+---------------------------------------------------------------------------------------------
        09:00 | SMPL    | Number of samples to collect.and average over, before presenting a result                   
        ------+---------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_CAL']='''

    0x0D34:    PMU_CAL - PMU Levels Calibration co-efficient Ram

        This register contains the 17-bit  current source and the 11-bit gain. Each current source represents level with DAC=0. The DAC span is 1024
        so the 64 sources are stored with each gain.
        For PMU_FV
        ISRC field:  The MSB is sign bit and it's 1 if the DAC value is less than -1.4V. The 64 values in this field provide voltage level
        measurements corresponding to a DAC value of 0.
        LSB = 112.9e-6 (same as LSB of PMU_FV )
        DAC_cal = (((reference - optimal DAC) x gain )  and gt; and gt;11) + (((reference - optimal DAC) x gain )  and gt; and gt;10)  and amp; 0x1
        For PMU_FI
        ISRC field:  The MSB is sign bit and it's 1 if the DAC value is less than -204.8uA(I3), -2.048mA(I4), -51.2mA(I5). The 64 values in this field
        provide current level measurements corresponding to a DAC value of 0.
        Range:   I2 - LSB : 6.25e-9 (range -204.8uA to 204.8uA)
        I3 - LSB : 62.5e-9 (range -2.048mA to 2.048mA)
        I4 - LSB : 1.563e-6 (range -51.2mA to 51.2mA)
        reference = {!reference[15], reference[14:0]} // change 2's-comp tp straight binary
        DAC_cal = (((reference - optimal DAC) x gain )  and gt; and gt;10) + (((reference - optimal DAC) x gain )  and gt; and gt;9)  and amp; 0x1
        COR value = DAC_cal | (optimal DAC index  and lt; and lt; 10)
        For VCH, VCL calibration, the traditional gain/offset methods is used. The corrected result corresponding to 0V for VCH is 0 and for VCL is 85.
        DAC_cal = ((reference * gain)  and gt; and gt; 11) + ((reference * gain)  and gt; and gt; 10  and amp; 0x1) + offset (for VCH)
        DAC_cal = ((reference * gain)  and gt; and gt; 11) + ((reference * gain)  and gt; and gt; 10  and amp; 0x1) + offset + 85 (for VCL)

        ------+-------+---------------------------------------------------------
          Bit | Name  | Description                                             
        ------+-------+---------------------------------------------------------
        27:17 | GAIN  | Calibration DAC : 0x400 = gain 1                        
              |       | Lsb = (1/(2^10)) = 0.00098 = 0.1%                       
              |       | The initial gain is 0x400                               
        ------+-------+---------------------------------------------------------
        16:00 | ISRC  | Calibration ISRC                                        
              |       | 0-63: apply to FV                                       
              |       | 64-127: apply to FI I2                                  
              |       | 128-191: apply to FI I3                                 
              |       | 192-255: apply to FI I4                                 
              |       | 256: apply to VCH (bit[8:0] is used as 2's-comp offset) 
              |       | 257: apply to VCL (bit[8:0] is used as 2's-comp offset) 
              |       | The initial value is as follows,                        
              |       | For 0-255, 0x400 * PMU_CAL_P[5:0], and for 256-257, 0   
        ------+-------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_CAL_P']='''

    0x0D38:    PMU_CAL_P - PMU Levels Calibration co-efficient Ram Pointer

        This register contains the ram pointer for PMU_CAL

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        08:00 | ADR   | Pointer to PMU_CAL Ram 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['PMU_CFG']='''

    0x016C:    PMU_CFG - PMU Configuration and Control

        PMU mode register

        ------+------------------+---------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                       
        ------+------------------+---------------------------------------------------------------------------------------------------
           14 | DISC_COMP_OUT_WE |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           13 | DISC_COMP_OUT    | None                                                                                              
        ------+------------------+---------------------------------------------------------------------------------------------------
           12 | CON_COMP_RSEN_WE |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
        11:10 | CON_COMP_RSEN    | This bit is used to connect compensation capacitors across Rsense.  The                           
              |                  | recommended setting is to have this register bit set to 0b11 for all pmu configurations.          
        ------+------------------+---------------------------------------------------------------------------------------------------
           09 | REMOTE_WE        |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           08 | REMOTE           | This bit enables PMU remote sense  mode.  This bit needs to be set on the channel that is         
              |                  | being used as the force.  The channel that is being used as sense must be configured through      
              |                  | register settings  such that the PMU is disconnected and the driver is tri-stated.  Hi-Z of sense 
              |                  | channel is not automated within the hardware.                                                     
              |                  | 0: Normal PMU operation                                                                           
              |                  | 1: Remote sense is connected to adjacent channel DUT pin. Adjacent odd/even channel pairs can be  
              |                  | used together to force voltage and sense voltage at the DUT.  LOOP must also be set to "1". See   
              |                  | Figure 3.                                                                                         
        ------+------------------+---------------------------------------------------------------------------------------------------
           07 | FB_WE            |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           06 | FB               | This bit selects the PMU feedback mode                                                            
              |                  | 0: Output stage feedback from amplifier output (internal side of sense resistor).                 
              |                  | 1:  Output stage internal feedback from DUT output.  This is the recommended setting.  When       
              |                  | PMU_CFG_FB=0b1 the pmu connect switch (PMU_CFG_CONNECT) is in the feedback path.  Therefore when  
              |                  | the pmu connect switch is opened the FB bit should be set back to 0b0.  It is suggested to have   
              |                  | the PMU_CFG_FB bit follow the state of the PMU_CFG_CONNECT bit.                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           05 | LOOP_WE          |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           04 | LOOP             | This bit selects between tight loop operation and normal operation on the PMU. Tight loop         
              |                  | is used for setting a stable default condition and when forcing voltage while PMU is being used   
              |                  | as a resistive load. See Figure 3.                                                                
              |                  | 0: Default, tight loop enabled                                                                    
              |                  | 1: Normal PMU operation                                                                           
        ------+------------------+---------------------------------------------------------------------------------------------------
           03 | FI_FV_WE         |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           02 | FI_FV            | This bit selects between FI or FV mode.                                                           
              |                  | 0: FV                                                                                             
              |                  | 1: FI                                                                                             
        ------+------------------+---------------------------------------------------------------------------------------------------
           01 | CONNECT_WE       |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           00 | CONNECT          | This bit enables PMU output.                                                                      
              |                  | 0: PMU output is tri-stated                                                                       
              |                  | 1: PMU is active                                                                                  
        ------+------------------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_CFGN']='''

    0x0D54:    PMU_CFGN - PMU Configuration

        PMU Configuration register.
        This register is used in FPGA Levels module, to select the correct calibration values for ADC measurements.
        .

        ------+----------+-----------------------------------------
          Bit | Name     | Description                             
        ------+----------+-----------------------------------------
           01 | MI_MV_WE |                                         
        ------+----------+-----------------------------------------
           00 | MI_MV    | This bit selects between MI or MV mode. 
              |          | 0: MV                                   
              |          | 1: MI                                   
        ------+----------+----------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FI_COR']='''

    0x0D40:    PMU_FI_COR - PMU Force Current Corrected value

        This register reads back the PMU Force Current Corrected level (after applying gain and offset) as applied to the hardware.  It reflects the
        actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.FI register
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------
          Bit | Name     | Description                                        
        ------+----------+----------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is       
              |          | realized by the hardware.                          
              |          | 0 = user value is realized by hardware.            
              |          | 1 = user value is not realized by hardware.        
        ------+----------+----------------------------------------------------
        15:00 | VAL      | The PMU Force Current Corrected value.             
              |          | Bits[15:10] have index of matching current source, 
              |          | bits[9:0] have DAC_cal as per PMU_CAL equation.    
              |          | The ranges:                                        
              |          | I2 is -204.8uA(0x0000) to 204.8uA (0xFFFF),        
              |          | I3 is -2.048mA(0x0000) to 2.048mA(0xFFFF),         
              |          | I4 is -51.2mA(0x8000) to 51.2mA(0xFFFF)            
        ------+----------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FI_REF']='''

    0x0D24:    PMU_FI_REF - PMU Force Current reference value

        This register specifies the PMU Force Crurrent Reference level.  In order to obtain the desired voltage at the DUT pin, the reference level
        provided by this register is calibrated using data provided via the PMU_CAL table.  The result from the calibration process is then sent to DAC
        in the PE Chip (PE_FI). See PMU_FI_COR register for the corrected value realized by the hardware. The value written to PE Chip register field
        PMU_IRNG_RNG determines which LSB is used. The LSB are named to match the same current ranges of the PE_FI register.

        ------+-------+----------------------------------------------------------
          Bit | Name  | Description                                              
        ------+-------+----------------------------------------------------------
        15:00 | VAL   | The PMU Force Current value                              
              |       | The range of I2 is -204.8uA(0x8000) to 204.8uA (0x7FFF), 
              |       | I3 is -2.048mA(0x8000) to 2.048mA(0x7FFF),               
              |       | I4 is -51.2mA(0x8000) to 51.2mA(0x7FFF)                  
        ------+-------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FI_VCH']='''

    0x0180:    PMU_FI_VCH - PMU Voltage Clamp high and low levels, 7 bit plus disable.

        This register specifies the PMU Force Current Voltage Clamp high level. When in FI mode, if the output voltage exceeds this voltage then the
        current will be limited to maintain the voltage at this level.  When voltage drops down below the clamp voltage then the PMU current will revert
        back to the programmed level.
        The actual implementation is a 7 bit DAC.  LTX-C only uses the 6 MSBs; the LSB will always be set to 0.
        System Spec:
        . System Range:  0 to +5.6V
        . System Resolution = 97.2mV (nominal)
        Programming values
        . Code 0000000 (0x00) corresponds to -0.200V (nominal)
        . Code 1111111 (0x7f) corresponds to +6.02V (nominal)
        Legal programming
        . Only codes 0x04 to 0x76 will be used
        . This equals 0.0V to +5.6V
        . Bit[7] and Bit[0] should always be set to zero when clamp is in use.
        . Set clamp to 0x7F to disengage clamps across specified pmu voltage range.

        ------+--------------+----------------------------------------------------------------------
          Bit | Name         | Description                                                          
        ------+--------------+----------------------------------------------------------------------
           15 | RLOAD_SRC_WE |                                                                      
        ------+--------------+----------------------------------------------------------------------
        14:11 | RLOAD_SRC    | Secondary control setting for RO_SRC bits for RLOAD driver           
              |              | term mode.  When TERM_RLOAD is high these bits are used in place of  
              |              | RO_SRC for setting the source side driver output resistance (lower 4 
              |              | bits).                                                               
        ------+--------------+----------------------------------------------------------------------
           10 | CLH_DIS_WE   |                                                                      
        ------+--------------+----------------------------------------------------------------------
           09 | CLH_DIS      | Set to "1" to disable the low voltage clamp. This bit also           
              |              | disables the current sourcing clamp in FV as both clamp circuits use 
              |              | the same amplifier.                                                  
        ------+--------------+----------------------------------------------------------------------
           08 | CLH_WE       |                                                                      
        ------+--------------+----------------------------------------------------------------------
        07:00 | CLH          | The PMU High Voltage Clamp value                                     
              |              | Programming values                                                   
              |              | Code 0000000 (0x00) corresponds to -0.200V (nominal)                 
              |              | Code 1111111 (0x7F) corresponds to +6.02V (nominal)                  
              |              | Legal programming                                                    
              |              | Only codes 0x04 to 0x76 will be used                                 
              |              | This equals 0.0V to +5.6V                                            
              |              | Bit[7] Unused.                                                       
              |              | Bit[0] should always be set to zero.                                 
        ------+--------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FI_VCL']='''

    0x0184:    PMU_FI_VCL - PMU Voltage Clamp high and low levels, 7 bit plus disable.

        This register specifies the PMU Force Current  Low Voltage Clamp low level. When in FI mode, if the output voltage drops below this voltage then
        the current will be limited to maintain the voltage at this level.  When voltage rises back above the clamp voltage then the PMU will rise back
        to the programmed level.
        The actual implementation is a 7 bit DAC.  LTX-C only uses the 6 MSBs; the LSB will always be set to 0.
        System Spec:
        . System Range:  -1.6 to +4V
        . System Resolution = 91.4mV (nominal)
        Hardware Programming values
        . Code 0000000 (0x00) corresponds to -1.8V (nominal)
        . Code 1111111 (0x7f) corresponds to +4.02(nominal)
        Legal programming
        . Only codes 0x04 to 0x7E will be used.
        . This equals -1.6V to +4.0V nominal
        . Bit[7] and Bit[0] should always be set to zero when clamp is in use.
        . Set clamp to 0x00 to disengage clamps across specified pmu voltage range.

        ------+---------------+----------------------------------------------------------------------
          Bit | Name          | Description                                                          
        ------+---------------+----------------------------------------------------------------------
           15 | RLOAD_SINK_WE |                                                                      
        ------+---------------+----------------------------------------------------------------------
        14:11 | RLOAD_SINK    | Secondary control setting for RO_SINK values for RLOAD               
              |               | driver term mode.  When TERM_RLOAD is high these bits are used in    
              |               | place of  RO_SINK for setting the sink side driver output resistance 
              |               | (lower 4 bits).                                                      
        ------+---------------+----------------------------------------------------------------------
           10 | CLL_DIS_WE    |                                                                      
        ------+---------------+----------------------------------------------------------------------
           09 | CLL_DIS       | Set to "1" to disable the low voltage clamp.  This bit also          
              |               | disables the current sinking clamp in FV as both clamp circuits use  
              |               | the same amplifier.                                                  
        ------+---------------+----------------------------------------------------------------------
           08 | CLL_WE        |                                                                      
        ------+---------------+----------------------------------------------------------------------
        07:00 | CLL           | The PMU Low Voltage Clamp value                                      
              |               | Programming values                                                   
              |               | Code 0000000 (0x00) corresponds to -1.79V (nominal)                  
              |               | Code 1111111 (0x7F) corresponds to +4.02V (nominal)                  
              |               | Legal programming                                                    
              |               | Only codes 0x04 to 0x7E will be used.                                
              |               | This equals -1.6V to +4.0V nominal                                   
              |               | Bit[7] Unused.                                                       
              |               | Bit[0] should always be set to zero.                                 
        ------+---------------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FV_COR']='''

    0x0D3C:    PMU_FV_COR - PMU Force Voltage Corrected value

        This register reads back the PMU Force Voltage Corrected level (after applying gain and offset) as applied to the hardware.  It reflects the
        actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.FV register
        The MSB of this register will indicate if the user value is realized by the hardware

        ------+----------+------------------------------------------------------------------------
          Bit | Name     | Description                                                            
        ------+----------+------------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by the hardware. 
              |          | 0 = user value is realized by hardware.                                
              |          | 1 = user value is not realized by hardware.                            
        ------+----------+------------------------------------------------------------------------
        15:00 | VAL      | The PMU Force Voltage corrected value. Bits have index of matching     
              |          | Control bits - 15:10                                                   
              |          | current source, bits[9:0] have DAC_cal as per PMU_CAL equation.        
              |          | 0x0000 = -1.4V, 0xffff = +6.0V                                         
        ------+----------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PMU_FV_ICLMP']='''

    0x0188:    PMU_FV_ICLMP - PMU Current Clamp Level, 8 bit plus disable

        This register specifies the PMU Current Clamp level.  The current clamps have disable control that is shared with the voltage clamps.  See
        descriptions for PMU_FI_VCH and PMU_FI_VCL for more information.

        ------+-----------------+--------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                      
        ------+-----------------+--------------------------------------------------------------------------------------------------
           15 | PMU_TESTMODE_WE |                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------
        14:11 | PMU_TESTMODE    | Test control bits to select  internal DAC voltages to be connected to the PMU output             
              |                 | for production test. Must also select option 2 under PMU in ADC mux control shown in Table 7 and 
              |                 | Table 8.                                                                                         
              |                 | 0 = FV DAC                                                                                       
              |                 | 1 = VCL DAC                                                                                      
              |                 | 2 = VCH DAC                                                                                      
              |                 | 3 = FI DAC                                                                                       
              |                 | 4 = COMPL DAC                                                                                    
              |                 | 5 =  COMPH DAC                                                                                   
              |                 | 6-15 = Unused                                                                                    
        ------+-----------------+--------------------------------------------------------------------------------------------------
           10 | ICL_METHOD_WE   |                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------
           09 | ICL_METHOD      | This bit selects current clamp sense point                                                       
        ------+-----------------+--------------------------------------------------------------------------------------------------
           08 | ICL_HYST_WE     |                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------
        07:05 | ICL_HYST        | These bits control current clamp hysteresis                                                      
        ------+-----------------+--------------------------------------------------------------------------------------------------
           04 | ICL_WE          |                                                                                                  
        ------+-----------------+--------------------------------------------------------------------------------------------------
        03:00 | ICL             | Calibration of current clamp. Clamp level is symmetric, i.e. sets clamp at same + and - current  
              |                 | level.                                                                                           
              |                 | bit 3 = unused                                                                                   
              |                 | bit 2 = MSB                                                                                      
              |                 | bit 1 = inverted                                                                                 
              |                 | bit 0 - LSB                                                                                      
              |                 | 010 = min                                                                                        
              |                 | 011                                                                                              
              |                 | 000 = nom                                                                                        
              |                 | 001                                                                                              
              |                 | 110                                                                                              
              |                 | 111                                                                                              
              |                 | 100                                                                                              
              |                 | 101 = max                                                                                        
        ------+-----------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_FV_REF']='''

    0x0D20:    PMU_FV_REF - PMU Force Voltage reference value

        This register specifies the PMU Force Voltage level.  In order to obtain the desired voltage at the DUT pin, the reference level provided by
        this register is calibrated using data provided via the PMU_CALtable  The result from the calibration process is then sent to DAC in the PE
        Chip(PE_FV). See PMU_FV_COR register for the corrected value realized by the hardware.

        ------+-------+--------------------------------
          Bit | Name  | Description                    
        ------+-------+--------------------------------
        15:00 | VAL   | The PMU Force Voltage value    
              |       | 0x0000 = -1.4V, 0xffff = +6.0V 
        ------+-------+-------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_IC_COR']='''

    0x0D4C:    PMU_IC_COR - PMU  Current Clamp Corrected value

        This register reads back the PMU Force Current Clamp Corrected level (after applying gain and offset) as applied to the hardware.  It reflects
        the actual state of the hardware.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+----------------------------------------------------------
          Bit | Name     | Description                                              
        ------+----------+----------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by 
              |          | the hardware.                                            
              |          | 0 = user value is realized by hardware.                  
              |          | 1 = user value is not realized by hardware.              
        ------+----------+----------------------------------------------------------
        07:00 | VAL      | The PMU Current Clamp Corrected value                    
              |          | Full scale 74mA (1mA to 75mA) / 255 = 290uA              
        ------+----------+---------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_IRNG']='''

    0x0170:    PMU_IRNG - PMU Current Range and Compensation Control

        This register controls the PMU base current range resistors and PMU stability compensation control. When PMU termination mode is enabled it is
        possible to connect multiple ranges in parallel but FI/MI are not supported in this configuration. See section 4.2.1 , section 4.2.5 , and
        Figure 5 for details on recommended usage.

        ------+--------------+----------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                        
        ------+--------------+----------------------------------------------------------------------------------------------------
           15 | COMP_WE      |                                                                                                    
        ------+--------------+----------------------------------------------------------------------------------------------------
        14:13 | CCOMPC_RSEN  | Duplicate signal, Unused                                                                           
        ------+--------------+----------------------------------------------------------------------------------------------------
           12 | DISC_COMP_OS | Duplicate signal, unused                                                                           
        ------+--------------+----------------------------------------------------------------------------------------------------
        11:07 | COMPC        | This bit selects compensation capacitor. Each bit enables one.                                     
              |              | Bit 0: 10pF                                                                                        
              |              | Bit 1: 20pF                                                                                        
              |              | Bit 2: 40pF                                                                                        
              |              | Bit 3: 70pF                                                                                        
              |              | Bit 4: 150pF                                                                                       
              |              | Recommended settings:                                                                              
              |              | For Cload ? 150pF use 0b11000                                                                      
              |              | For Cload ?   0.1uF use 0b11111                                                                    
              |              | For glitch prevention these bits should be changed when the PMU is disconnected (PMU_CFG_CONNECT = 
              |              | 0).                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------
           06 | RNG_WE       |                                                                                                    
        ------+--------------+----------------------------------------------------------------------------------------------------
        05:00 | RNG          | PMU Range selection                                                                                
              |              | Control bits - 5:0                                                                                 
              |              | Bit 0 = Selects PMU FI/MI range of 2uA (250 k? resistor)                                           
              |              | Bit 1 = Selects PMU FI/MI range of 20uA (25 k? resistor)                                           
              |              | Bit 2 = Selects PMU FI/MI range of 200uA (2.5 k? resistor)                                         
              |              | Bit 3 = Selects PMU FI/MI range of 2mA (250 ? resistor)                                            
              |              | Bit 4 = Selects PMU FI/MI range of 50mA (10 ? resistor).  Reduced voltage range at max current  in 
              |              | this mode.                                                                                         
              |              | Bit 5 = Unused                                                                                     
        ------+--------------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_TERM']='''

    0x0174:    PMU_TERM - PMU  load resistor control

        NOTE: PMU termination mode is no longer supported in Stinger in the beta revision.  It has been replaced with driver RLOAD functionality.  Leave
        this register at it default state.
        This register controls the additional PMU load resistors for use in PMU termination mode. See section 4.2.1 , section 4.2.5 , and Figure 5 for
        details on recommended usage.

        ------+---------+------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                          
        ------+---------+------------------------------------------------------------------------------------------------------
           15 | CTRL_WE |                                                                                                      
        ------+---------+------------------------------------------------------------------------------------------------------
           14 | CTRL    | When set to "1" the range control selection for all PMU resistors including the core FI range        
              |         | resistors is switched over to this register (bits [5:0]).  When set to "0" all PMU_TERM[x] signals   
              |         | are forced low and control of the MI range resistors is set to the PMU_IRNG register.                
        ------+---------+------------------------------------------------------------------------------------------------------
           13 | RES_WE  |                                                                                                      
        ------+---------+------------------------------------------------------------------------------------------------------
        12:06 | RES     | Selects termination mode resistors when PMU_TERM_CTRL is set to "1". When PMU_TERM_CTRL is           
              |         | Control bits - 6:0                                                                                   
              |         | set to "0" then all of these bits are forced to "0". Digital block output pin term_head_enable is    
              |         | set high with logic (bit 0 OR bit 1 OR bit 2).                                                       
              |         | Bit 0 = Selects term mode driver with 125 ? resistor for termination mode only.                      
              |         | Bit 1 = Selects term mode driver with 570 ? resistor for termination mode only.                      
              |         | Bit 2 = Selects term mode driver with 1425 ? resistor for termination mode only.                     
              |         | Bit 3 = When enabled in conjunction with PMU_IRNG[1] (25 k?) this switch sets a resistance of 5 k?   
              |         | total. See Figure 5.                                                                                 
              |         | Bit 4 = When enabled in conjunction with PMU_IRNG[1] (25 k?) this switch sets a resistance of 10 k?  
              |         | total. See Figure 5.                                                                                 
              |         | Bit 5 = When enabled in conjunction with PMU_IRNG[0] (250 k?) this switch sets a resistance of 50 k? 
              |         | total. See Figure 5.                                                                                 
              |         | Bit 6 = When enabled in conjunction with PMU_IRNG[0] (250 k?) this switch sets a resistance of 100   
              |         | k? total. See Figure 5.                                                                              
        ------+---------+------------------------------------------------------------------------------------------------------
        05:00 | RNG     | Selection of PMU range resistors during PMU termination mode. When PMU_TERM_CTRL is set to "1"       
              |         | these bits are used to control pins  reg_a_pmu_irng_rng[5:0].                                        
              |         | Bit 0 = Selects PMU FI/MI range of 2uA (250 k? resistor)                                             
              |         | Bit 1 = Selects PMU FI/MI range of 20uA (25 k? resistor)                                             
              |         | Bit 2 = Selects PMU FI/MI range of 200uA (2.5 k? resistor)                                           
              |         | Bit 3 = Selects PMU FI/MI range of 2mA (250 ? resistor)                                              
              |         | Bit 4 = Selects PMU FI/MI range of 50mA (10 ? resistor). Reduced voltage range at max current  in    
              |         | this mode.                                                                                           
              |         | Bit 5 = Unused                                                                                       
        ------+---------+------------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PMU_VCH_COR']='''

    0x0D44:    PMU_VCH_COR - PMU  Voltage Clamp High Corrected value

        This register reads back the PMU Force Voltage High Clamp Corrected level (after applying gain and offset) as applied to the hardware.  It
        reflects the actual state of the hardware.
        The MSB of this register will indicate if the user value is realized by the hardware or cached for later use.

        ------+----------+--------------------------------------------------------------------
          Bit | Name     | Description                                                        
        ------+----------+--------------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized by           
              |          | the hardware. If not realized, VAL will saturate at 0 for negative 
              |          | VAL or 0xFF for VAL > 8-bits.                                      
              |          | 0 = user value is realized by hardware.                            
              |          | 1 = user value is not realized by hardware.                        
        ------+----------+--------------------------------------------------------------------
        06:00 | VAL      | The PMU Voltage Clamp value. VAL of 0 corresponds to 0V            
              |          | Full scale 6V (0V to 6V) / 255 = 23.5mV                            
        ------+----------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_VCH_REF']='''

    0x0D28:    PMU_VCH_REF - PMU FI mode Voltage Clamp High reference value

        This register specifies the PMU Voltage Clamp High level.  In order to obtain the desired voltage, the reference level provided by this register
        is calibrated using the PMU_CAL table. The result from the calibration process is then sent to DAC in the PE Chip PE_PMU_FI_VCH. See PMU_VCH_COR
        register for the corrected value realized by the hardware.

        ------+-------+---------------------------------------------------------
          Bit | Name  | Description                                             
        ------+-------+---------------------------------------------------------
        08:00 | VAL   | The PMU High Voltage Clamp value                        
              |       | bit[8] is sign bit and the full scle is -6V to +6V-1LSB 
              |       | 0x0000 = 0V , 0xff = 6V-1LSB, 0x100 = -6V               
        ------+-------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_VCL_COR']='''

    0x0D48:    PMU_VCL_COR - PMU  Voltage Clamp LOW Corrected value

        This register reads back the PMU Force Voltage Low Clamp Corrected level (after applying gain and offset) as applied to the hardware.  It
        reflects the actual state of the hardware.
        The MSB of this register will indicate if the user value is realized by the hardware.

        ------+----------+--------------------------------------------------------------
          Bit | Name     | Description                                                  
        ------+----------+--------------------------------------------------------------
           31 | REALIZED | This bit indicates whether the user value is realized        
              |          | by the hardware. If not realized, VAL will saturate at 0 for 
              |          | negative VAL or 0xFF for VAL > 8-bits.                       
              |          | 0 = user value is realized by hardware.                      
              |          | 1 = user value is not realized by hardware.                  
        ------+----------+--------------------------------------------------------------
        06:00 | VAL      | The PMU Voltage Clamp value. VAL of 85 corresponds to 0V     
              |          | Full scale 6V (-2V to 4V) / 255 = 23.5mV                     
        ------+----------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PMU_VCL_REF']='''

    0x0D2C:    PMU_VCL_REF - PMU FI mode Voltage Clamp Low reference value

        This register specifies the PMU Voltage Clamp LOW level.  In order to obtain the desired voltage, the reference level provided by this register
        is calibrated using the PMU_CAL table. The result from the calibration process is then sent to DAC in the PE Chip PE_PMU_FI_VCL. See PMU_VCL_COR
        register for the corrected value realized by the hardware.

        ------+-------+---------------------------------------------------------
          Bit | Name  | Description                                             
        ------+-------+---------------------------------------------------------
        08:00 | VAL   | The PMU Low Voltage Clamp value                         
              |       | bit[8] is sign bit and the full scle is -6V to +6V-1LSB 
              |       | 0x0000 = 0V , 0xff = 6V-1LSB, 0x100 = -6V               
        ------+-------+--------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PSR_MODE_STB']='''

    0x0D6C:    PSR_MODE_STB - Timing generator strobe mode

        The strobe mode of operation of the TGs.  This data is copied to the SPEAR device into register TGMODE_STB but only to the STB field. To ensure
        lock step operation, this register is used in place of Spear PE_TGMODE_STB and the STB field of STGPAT TG_MODE_STB.
        The STB encoded value is split out for independent access by orthogonal software drivers. The STB field programmed value  is determined
        according to this table:
        WFCAP  SYNC  TSU  MASK | PE_TGMODE_STB (Spear)
        ------------------------|-----------------
        1      X    X     X  |  1 : WFC MODE
        0      1    X     X  |  2 : TSU MODE
        0      X    1     X  |  2 : TSU MODE
        0      0    0     1  |  3 : MASK MODE
        0      0    0     0  |  0 : NORMAL MODE

        ------+----------+---------------------------------------------------------------------------
          Bit | Name     | Description                                                               
        ------+----------+---------------------------------------------------------------------------
           07 | WFCAP_WE |                                                                           
        ------+----------+---------------------------------------------------------------------------
           06 | WFCAP    | This bit controls the Waveform Capture mode.                              
              |          | 0: Disable Waveform Capture mode.                                         
              |          | 1: Enable Waveform Capture mode.                                          
        ------+----------+---------------------------------------------------------------------------
           05 | SYNC_WE  |                                                                           
        ------+----------+---------------------------------------------------------------------------
           04 | SYNC     | This bit controls the TMU / TSU sample mode for pin based SYNC reference. 
              |          | 0: Disable TMU / TSU sample mode for pin SYNC reference.                  
              |          | 1: Enable TMU / TSU sample mode for pin SYNC reference.                   
        ------+----------+---------------------------------------------------------------------------
           03 | TSU_WE   |                                                                           
        ------+----------+---------------------------------------------------------------------------
           02 | TSU      | This bit controls the TMU / TSU sample mode for TMU operation.            
              |          | 0: Disable TMU / TSU sample mode for TMU operation.                       
              |          | 1: Enable TMU / TSU sample mode for TMU operation.                        
        ------+----------+---------------------------------------------------------------------------
           01 | MASK_WE  |                                                                           
        ------+----------+---------------------------------------------------------------------------
           00 | MASK     | This bit controls the normal operation fail mask.                         
              |          | 0: normal operation, fails are created                                    
              |          | 1: mask fails.                                                            
        ------+----------+--------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PVPC_MEM']='''

    0x05A8:    PVPC_MEM - PVPC cache memory

        .The Parallel Vector Pattern Cache memory. Real depth is 8192 locations of 8 words. A pattern can be preloaded into this ram for execution
        without the use of the external ram. After a write operation the pointer must be written prior to a read operation to ensure correct data is
        read. This ram is to be used during pattern decompression as the Gwid lookup table,through GWID_DAT.

        ------+-------+---------------
          Bit | Name  | Description   
        ------+-------+---------------
        31:00 | DAT   | ADR[2:0]:     
              |       | 0: vda[31:0]  
              |       | 1: vda[63:32] 
              |       | 2: vdb[31:0]  
              |       | 3: vdb[63:32] 
              |       | 4: vdc[31:0]  
              |       | 5: vdc[63:32] 
              |       | 6: opc[31:0]  
              |       | 7: opc[63:32] 
        ------+-------+--------------- 
'''

#################################################################################
registry['help']['reg']['PVPC_MEM_P']='''

    0x05AC:    PVPC_MEM_P - PVPC cache memory pointer

        Pointer register incremented by access to PVPC_MEM

        ------+-------+-----------------------
          Bit | Name  | Description           
        ------+-------+-----------------------
        15:00 | ADR   | The PVPC_MEM address, 
              |       | 2:0 word selection    
              |       | 15:3 ram depth        
        ------+-------+----------------------- 
'''

#################################################################################
registry['help']['reg']['PVP_IPTR']='''

    0x0490:    PVP_IPTR - Sequencer Current Instruction Pointer

        The current pointer value

        ------+-------+----------------------------------------------------------------------
          Bit | Name  | Description                                                          
        ------+-------+----------------------------------------------------------------------
        29:00 | ADR   | Current vector address in the main parallel pattern sequencer module 
        ------+-------+---------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PVP_ISEG']='''

    0x0494:    PVP_ISEG - Sequencer Current Segment Pointer

        The current segment table pointer value

        ------+-------+-----------------
          Bit | Name  | Description     
        ------+-------+-----------------
        09:00 | ADR   | Current segment 
        ------+-------+----------------- 
'''

#################################################################################
registry['help']['reg']['PVSOT_LEN']='''

    0x0408:    PVSOT_LEN - SDRAM PVG Segment order table length

        Parallel Vector Segment Order Table length. Length in terms entries (4 x 32 bit words)

        ------+---------+------------------------------------------------------------------
          Bit | Name    | Description                                                      
        ------+---------+------------------------------------------------------------------
           17 | EN_WE   |                                                                  
        ------+---------+------------------------------------------------------------------
           16 | EN      | Enable Prime function                                            
              |         | 0: segment table is not primed, table must be loaded by PVSOC    
              |         | 1: enable Prime to fetch LGTH entries from VMEM_DAT at PVSOT_PTR 
        ------+---------+------------------------------------------------------------------
           15 | LGTH_WE |                                                                  
        ------+---------+------------------------------------------------------------------
        10:00 | LGTH    | Segment table entries to be retrieved 1-1024                     
        ------+---------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['PVSOT_PTR']='''

    0x0404:    PVSOT_PTR - SDRAM PVG Segment order table start address

        Parallel Vector Segment Order Table Pointer contains the address (vector based) where the table is to be loaded from by the Prime function.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        29:00 | ADR   | Runtime Start address of the segment order table in SDRAM, vector address, load on a vector 
              |       | boundary.                                                                                   
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PV_SOC']='''

    0x0588:    PV_SOC - PVG Segment order cache

        .The Parallel Vector Seg1ment Order Cache, provides access to the cache which is normally accessed by the prime function.

        ------+-------+----------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                            
        ------+-------+----------------------------------------------------------------------------------------
        31:00 | DAT   | Segment order entry. The following describes the bit fields for the words depending on 
              |       | ADR[1:0] in the pointer.                                                               
              |       | ADR 0:                                                                                 
              |       | 31-00 Start Vector address                                                             
              |       | ADR 1:                                                                                 
              |       | 31-24: Type = 1 for PAR vectors                                                        
              |       | 21: Initialize Ignore Fail state for this segment                                      
              |       | 20: IGF state                                                                          
              |       | 19: Initialize DC state for this segment                                               
              |       | 18: DC state                                                                           
              |       | 17: Initialize HC state for this segment                                               
              |       | 16: HC state                                                                           
              |       | 15-00: Repeat count,                                                                   
              |       | 0x0000: execute segment 1 time,                                                        
              |       | 0x0001: execute segment 1 times,                                                       
              |       | 0x0002: execute segment 2 times                                                        
              |       | 0xfffe: execute segment 65534 times                                                    
              |       | 0xffff: execute segment in an infinite loop                                            
              |       | ADR 2:                                                                                 
              |       | 31-00: Stop Vector address                                                             
              |       | ADR 3:                                                                                 
              |       | 31-24: 0x0E: END of segment table else continue.                                       
              |       | 24-00: reserved                                                                        
        ------+-------+---------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['PV_SOC_P']='''

    0x058C:    PV_SOC_P - PVG Segment order cache pointer

        Pointer register incremented by access to PV_SOC

        ------+-------+--------------------
          Bit | Name  | Description        
        ------+-------+--------------------
        11:00 | ADR   | The PV_SOC address 
        ------+-------+-------------------- 
'''

#################################################################################
registry['help']['reg']['PWRCTL']='''

    0x0100:    PWRCTL - Per channel power control

        Channel power down options.  These power control bits are used for power dissipation optimization during power up and mode switching. This
        register should not be directly written by S/W! FPGA FW will control the bits in this register based on the SW PE mode selected.

        ------+----------------+-------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                     
        ------+----------------+-------------------------------------------------------------------------------------------------
           15 | DRVCTRL_WE     |                                                                                                 
        ------+----------------+-------------------------------------------------------------------------------------------------
        14:13 | SLEW           | Sets driver slew rate.                                                                          
              |                | 00 = 17%                                                                                        
              |                | 01 = 33%                                                                                        
              |                | 10 = 67%                                                                                        
              |                | 11 = 100%                                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------
        12:11 | BIAS           | Sets driver bias level.                                                                         
              |                | 00 = 40%                                                                                        
              |                | 01 = 60%                                                                                        
              |                | 10 = 80%                                                                                        
              |                | 11 = 100%                                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------
           10 | VERN_BYP_WE    |                                                                                                 
        ------+----------------+-------------------------------------------------------------------------------------------------
           09 | VERN_DRV_BYP   | Writing this bit controls the vernier bypass enable signals for DL,DH,IOEL and                  
              |                | IOEH also written by registers VERN_SPAN and VERN_SPAN_PTR. A logic one enables bypass mode for 
              |                | all four driver verniers.                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------
           08 | VERN_STB_BYP   | Writing this bit controls the vernier bypass enable signals for STB0A, STB0B,                   
              |                | STB1A and STB1B also written by registers VERN_SPAN and VERN_SPAN_PTR. A logic one enables      
              |                | bypass mode for all four strobe verniers.                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------
           07 | COMP_ENA_WE    |                                                                                                 
        ------+----------------+-------------------------------------------------------------------------------------------------
           06 | COMPH_ENA      | Power up enable for comparators. A logic 1 powers comparator on and a logic 0 puts              
              |                | comparator in reduced power standby mode. Comparators are non-functional in Standby mode.       
        ------+----------------+-------------------------------------------------------------------------------------------------
           05 | COMPL_ENA      | Power up enable for comparators. A logic 1 powers comparator on and a logic 0 puts              
              |                | comparator in reduced power standby mode. Comparators are non-functional in Standby mode.       
        ------+----------------+-------------------------------------------------------------------------------------------------
           04 | DRV_ENA_WE     |                                                                                                 
        ------+----------------+-------------------------------------------------------------------------------------------------
           03 | DRV_ENA        | Power up enable for driver . A logic 1 powers driver on and a logic 0 puts driver in            
              |                | reduced power standby mode.                                                                     
        ------+----------------+-------------------------------------------------------------------------------------------------
           02 | PMU_ENA_WE     |                                                                                                 
        ------+----------------+-------------------------------------------------------------------------------------------------
           01 | PMU_ENA        | Power up enable for PMU .                                                                       
              |                | Bit 1 = PMU Power up control.                                                                   
              |                | 0 = Low power standby mode                                                                      
              |                | 1 = Full power                                                                                  
        ------+----------------+-------------------------------------------------------------------------------------------------
           00 | PMU_TERM_LIMIT | If set Limit term value for power control (Limits values of PMU termination                     
              |                | resistors selectable during clock mode to those greater than 1k?)                               
        ------+----------------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RESUME_CSR']='''

    0x05CC:    RESUME_CSR - Resume Event control

        This register provides control and status of the Resume event.

        ------+---------+------------------------------------------------------------
          Bit | Name    | Description                                                
        ------+---------+------------------------------------------------------------
        07:04 | RESCTR  | A counter that increments each time Resume go is generated 
        ------+---------+------------------------------------------------------------
           01 | MOON_WE |                                                            
        ------+---------+------------------------------------------------------------
           00 | MOON    | 1: Select the Resume event aligned to the moon event.      
              |         | 0: Select the Resume event from the pre moon delay path.   
        ------+---------+------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['RES_LATENCY_CNT']='''

    0x05D0:    RES_LATENCY_CNT - Resume Event latency Control

        This register determines the delay of the moon aligned Resume Event to the sequencer in terms of instrument clock domain clock periods. It is
        used to align the Resume Event at the DUT across all instruments. This register must be modified by the setPeriod routine. Note that SLT field
        from PAT_START_INST_T0 is added internally to the value of the DLY field in RES_LATENCY_CNT

        ------+--------+---------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                 
        ------+--------+---------------------------------------------------------------------------------------------
           24 | CYC_WE |                                                                                             
        ------+--------+---------------------------------------------------------------------------------------------
        23:16 | CYC    | Post moon delay of Resume Event trigger in terms of instrument user periods                 
        ------+--------+---------------------------------------------------------------------------------------------
           08 | DLY_WE |                                                                                             
        ------+--------+---------------------------------------------------------------------------------------------
        07:00 | DLY    | Post moon delay of Resume Event trigger in terms of instrument clock domain to align to BOC 
              |        | signal.                                                                                     
        ------+--------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RES_LATENCY_MEAS']='''

    0x05D4:    RES_LATENCY_MEAS - Resume Event latency Measure

        This register determines the delay of the moon aligned Resume Event to the sequencer in terms of instrument clock domain clock periods. It is
        used to align the Resume Event at the DUT across all instruments. The counters do NOT rollover so a maximum value is a failure to detect the
        stop event.

        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        23:16 | CYC   | Post moon delay of Resume Event trigger in terms of instrument user periods. Start on       
              |       | Resume stop on CLOOPEND                                                                     
        ------+-------+---------------------------------------------------------------------------------------------
        11:00 | DLY   | Post moon delay of Resume Event trigger in terms of instrument clock domain to align to BOC 
              |       | signal. Start on RESUME stop on BOC                                                         
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLOAD_CAL']='''

    0x0E3C:    RLOAD_CAL - Rload calibration values

        The RLOAD calibration table provides the Spear register programming values necessary to obtain one of 13 possible RLOAD values in either SS, HS,
        or HV mode.
        There is a 32 location RLOAD calibration table for each pin.  The first 16 locations of the table specify the Spear register settings for High
        Voltage (HV) mode.  The second 16 locations of the table are the Spear register settings for High Speed (HS) mode.  The upper locations
        (RLOAD_CAL_P[5] = 1) are for the Super Speed mode. Selection of SS/HV/HS mode in STGPAT is done through the DRVR_MODE register.
        When the RLOAD_VAL register or the HS_MODE register is written, the values in this table are sent to Spear registers CMP_CFG, PMU_FI_VCL and
        PMU_FI_VCH.
        Group resource reads are not supported for this register.
        |RLOAD Table Location   |Spear CMP_CFG          |Spear PMU_FI_VCL       |Spear PMU_FI_VCH      |RLOAD value        |
        |(per pin)              |RLOAD_SINKSRC[7:4]     |RLOAD_SINK[3:0]        |RLOAD_SRC[3:0]        |                   |
        |0                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |100 ohm  HV        |
        |1                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |120 ohm  HV        |
        |2                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |150 ohm  HV        |
        |3                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |180 ohm  HV        |
        |4                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |220 ohm  HV        |
        |5                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |270 ohm  HV        |
        |6                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |330 ohm  HV        |
        |7                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |390 ohm  HV        |
        |8                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |470 ohm  HV        |
        |9                      |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |680 ohm  HV        |
        |10                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |820 ohm  HV        |
        |11                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |1000 ohm  HV       |
        |12                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |4200 ohm  HV       |
        |13                     |0                      |0                      |0                     |future R HV        |
        |14                     |0                      |0                      |0                     |future R HV        |
        |15                     |0                      |0                      |0                     |future R HV        |
        |16                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |100 ohm  HS        |
        |17                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |120 ohm  HS        |
        |18                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |150 ohm  HS        |
        |19                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |180 ohm  HS        |
        |20                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |220 ohm  HS        |
        |21                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |270 ohm  HS        |
        |22                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |330 ohm  HS        |
        |23                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |390 ohm  HS        |
        |24                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |470 ohm  HS        |
        |25                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |680 ohm  HS        |
        |26                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |820 ohm  HS        |
        |27                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |1000 ohm  HS       |
        |28                     |RLOAD_SINKSRC          |RLOAD_SNK              |RLOAD_SRC             |4200 ohm  HS       |
        |29                     |0                      |0                      |0                     |future R HS        |
        |30                     |0                      |0                      |0                     |future R HS        |
        |31                     |0                      |0                      |0                     |future R HS        |

        ------+-------+-------------------------------------------------
          Bit | Name  | Description                                     
        ------+-------+-------------------------------------------------
        11:00 | VAL   | The 12-bit value programmed here is:            
              |       | RO_SINKSRC[3:0], RLOAD_SNK[3:0], RLOAD_SRC[3:0] 
        ------+-------+------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLOAD_CAL_P']='''

    0x0E38:    RLOAD_CAL_P - Rload calibration table pointer

        This register is used to select one of 32 locations in a (per-pin) RLOAD_CAL table.  This register is auto-incremented on writes and reads to
        RLOAD_CAL.

        ------+--------+----------------------------------------------------------------------------
          Bit | Name   | Description                                                                
        ------+--------+----------------------------------------------------------------------------
           05 | ADR_SS | Pointer for RLOAD_CAL Super Speed (This bit does NOT auto increment with ) 
              |        | Control bits - 4:0                                                         
        ------+--------+----------------------------------------------------------------------------
        04:00 | ADR    | Pointer for RLOAD_CAL                                                      
        ------+--------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLOAD_VAL']='''

    0x0E44:    RLOAD_VAL - Rload resistance selection

        The RLOAD_VAL register selects one of the 13 values in the RLOAD_CAL table.
        When the RLOAD_VAL register or the HS_MODE register is written, the RLOAD_CAL values are sent to Spear registers CMP_CFG, PMU_FI_VCL and
        PMU_FI_VCH.
        Group resource reads are not supported for this register.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        03:00 | RES   | RLOAD value  
              |       | 0: 100 ohm   
              |       | 1: 120 ohm   
              |       | 2: 150 ohm   
              |       | 3: 180 ohm   
              |       | 4: 220 ohm   
              |       | 5: 270 ohm   
              |       | 6: 330 ohm   
              |       | 7: 390 ohm   
              |       | 8: 470 ohm   
              |       | 9: 680 ohm   
              |       | 10: 820 ohm  
              |       | 11: 1000 ohm 
              |       | 12: 4200 ohm 
              |       | 13: reserved 
              |       | 14: reserved 
              |       | 15: reserved 
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['RLYCTRL0']='''

    0x0310:    RLYCTRL0 - Relay Control word 0

        This register and RLYCTRL1 cotrol a chain of 3 MAX4823 8 channel relay driver parts. R0 maps to the DOUT0 of the first device in the serial
        chain, R8 maps to DOUT0 of the seond device in the serial chain.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           31 | DIRTY  | Read 1: data has changed and not been sent to the external devices 
              |        | write 1: send data to the external devices                         
        ------+--------+--------------------------------------------------------------------
           23 | R14_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           22 | R14    | CALR_CMV                                                           
        ------+--------+--------------------------------------------------------------------
           21 | R13_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           20 | R13    | CALR_GND                                                           
        ------+--------+--------------------------------------------------------------------
           19 | R12_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           18 | R12    | CALR_125                                                           
        ------+--------+--------------------------------------------------------------------
           17 | R11_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           16 | R11    | CALR_32                                                            
        ------+--------+--------------------------------------------------------------------
           15 | R08_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           14 | R08    | CAL_S_C                                                            
        ------+--------+--------------------------------------------------------------------
           13 | R07_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           12 | R07    | CAL_S_B                                                            
        ------+--------+--------------------------------------------------------------------
           11 | R06_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           10 | R06    | CALS_A                                                             
        ------+--------+--------------------------------------------------------------------
           09 | R05_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           08 | R05    | CALR_ENF_N                                                         
        ------+--------+--------------------------------------------------------------------
           07 | R04_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           06 | R04    | CALR_ENS_N                                                         
        ------+--------+--------------------------------------------------------------------
           05 | R03_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           04 | R03    | CALR_MUX_SEL_A2                                                    
        ------+--------+--------------------------------------------------------------------
           03 | R02_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           02 | R02    | CALR_MUX_SEL_A1                                                    
        ------+--------+--------------------------------------------------------------------
           01 | R01_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           00 | R01    | CALR_MUX_SEL_A0                                                    
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLYCTRL1']='''

    0x0314:    RLYCTRL1 - Relay Control word 1

        This register and RLYCTRL0 cotrol a chain of 3 MAX4823 8 channel relay driver parts. R0 maps to the DOUT4 of the first device in the serial
        chain, R4 maps to DOUT0 of the seond device in the serial chain.

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
           31 | DIRTY  | Read 1: data has changed and not been sent to the external devices 
              |        | write 1: send data to the external devices                         
        ------+--------+--------------------------------------------------------------------
           23 | R28_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           22 | R28    | CRM_PWR_ENA                                                        
        ------+--------+--------------------------------------------------------------------
           21 | R27_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           20 | R27    | Data                                                               
        ------+--------+--------------------------------------------------------------------
           19 | R26_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           18 | R26    | Data                                                               
        ------+--------+--------------------------------------------------------------------
           17 | R25_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           16 | R25    | Data                                                               
        ------+--------+--------------------------------------------------------------------
           15 | R24_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           14 | R24    | ADC_GRP_ENA_N                                                      
        ------+--------+--------------------------------------------------------------------
           13 | R23_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           12 | R23    | CRM_B                                                              
        ------+--------+--------------------------------------------------------------------
           11 | R22_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           10 | R22    | CRM_A                                                              
        ------+--------+--------------------------------------------------------------------
           09 | R21_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           08 | R21    | CRM_ENA                                                            
        ------+--------+--------------------------------------------------------------------
           07 | R18_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           06 | R18    | CAL_HF_C                                                           
        ------+--------+--------------------------------------------------------------------
           05 | R17_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           04 | R17    | CAL_HF_B                                                           
        ------+--------+--------------------------------------------------------------------
           03 | R16_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           02 | R16    | CAL_HF_A                                                           
        ------+--------+--------------------------------------------------------------------
           01 | R15_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
           00 | R15    | CALR_LS                                                            
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RLYCTRL_RB']='''

    0x0318:    RLYCTRL_RB - Relay Control word readback

        This register, for debug purposes, contains the data that is received from the relay driver chain during the shift out operation.

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        23:16 | DAT3  | Data received from the third relay control device:  
        ------+-------+-----------------------------------------------------
        15:08 | DAT2  | Data received from the second relay control device: 
        ------+-------+-----------------------------------------------------
        07:00 | DAT1  | Data received from the first relay control device:  
        ------+-------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ROUT_CAL']='''

    0x0E40:    ROUT_CAL - Rout calibration values

        The ROUT_CAL register provides the Spear register programming values necessary to control the 50 ohm driver resistance in either High Speed (HS)
        or High Voltage (HV) mode.  This register contains Spear register programming values for both HS and HV mode.
        When the ROUT_CAL register or the DRVR_MODE register is written, the values in this register are sent to Spear registers ANA_MISC and DRV_ROUT.
        Group resource reads are not supported for this register.

        ------+------------------+---------------------------------------------------------------------------------
          Bit | Name             | Description                                                                     
        ------+------------------+---------------------------------------------------------------------------------
           29 | HS_RO_SRCSINK_WE |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        28:25 | HS_RO_SRCSINK    | These 2 bits are used to trim the poly resistor portion of the                  
              |                  | driver output resistance. Use in conjunction with the registers RO_SRC[3:0] and 
              |                  | RO_SINK[3:0].                                                                   
              |                  | Bit[3] = Unused                                                                 
              |                  | bit[2] = Unused                                                                 
              |                  | bit[1] = RO_SRCSINK[1]                                                          
              |                  | bit[0] = RO_SRCSINK[0]                                                          
              |                  | (sent to Spear ANA_MISC_RO_SRCSINK[1:0])                                        
        ------+------------------+---------------------------------------------------------------------------------
           24 | HS_RO_SINK_WE    |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        23:20 | HS_RO_SINK       | These bits adjust driver output sinking resistance. Nominal is 50?.             
              |                  | 0111 = +3.5 ?                                                                   
              |                  | 0000 = 0%                                                                       
              |                  | 1000 = - 4 ?                                                                    
              |                  | (sent to Spear DRV_ROUT_RO_SINK[3:0])                                           
        ------+------------------+---------------------------------------------------------------------------------
           19 | HS_RO_SRC_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        18:15 | HS_RO_SRC        | These bits adjust driver output sourcing resistance. Nominal is 50?.            
              |                  | 0111 = +3.5 ?                                                                   
              |                  | 0000 = 0%                                                                       
              |                  | 1000 = - 4 ?                                                                    
              |                  | (sent to Spear DRV_ROUT_RO_SRC[3:0])                                            
        ------+------------------+---------------------------------------------------------------------------------
           14 | HV_RO_SRCSINK_WE |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        13:10 | HV_RO_SRCSINK    | These 2 bits are used to trim the poly resistor portion of the                  
              |                  | driver output resistance. Use in conjunction with the registers RO_SRC[3:0] and 
              |                  | RO_SINK[3:0].                                                                   
              |                  | Bit[3] = Unused                                                                 
              |                  | bit[2] = Unused                                                                 
              |                  | bit[1] = RO_SRCSINK[1]                                                          
              |                  | bit[0] = RO_SRCSINK[0]                                                          
              |                  | (sent to Spear ANA_MISC_RO_SRCSINK[1:0])                                        
        ------+------------------+---------------------------------------------------------------------------------
           09 | HV_RO_SINK_WE    |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        08:05 | HV_RO_SINK       | These bits adjust driver output sinking resistance. Nominal is 50?.             
              |                  | 0111 = +3.5 ?                                                                   
              |                  | 0000 = 0%                                                                       
              |                  | 1000 = - 4 ?                                                                    
              |                  | (sent to Spear DRV_ROUT_RO_SINK[3:0])                                           
        ------+------------------+---------------------------------------------------------------------------------
           04 | HV_RO_SRC_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        03:00 | HV_RO_SRC        | These bits adjust driver output sourcing resistance. Nominal is 50?.            
              |                  | 0111 = +3.5 ?                                                                   
              |                  | 0000 = 0%                                                                       
              |                  | 1000 = - 4 ?                                                                    
              |                  | (sent to Spear DRV_ROUT_RO_SRC[3:0])                                            
        ------+------------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['ROUT_CAL_SS']='''

    0x0E58:    ROUT_CAL_SS - Rout calibration values

        The ROUT_CAL_SS register provides the Spear register programming values necessary to control the 50 ohm driver resistance in Super Speed (SS)
        mode.
        When the ROUT_CAL_SS register or the DRVR_MODE register is written, the values in this register are sent to Spear registers ANA_MISC and
        DRV_ROUT (if in SS mode).
        Group resource reads are not supported for this register.

        ------+------------------+---------------------------------------------------------------------------------
          Bit | Name             | Description                                                                     
        ------+------------------+---------------------------------------------------------------------------------
           14 | SS_RO_SRCSINK_WE |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        13:10 | SS_RO_SRCSINK    | These 2 bits are used to trim the poly resistor portion of the                  
              |                  | driver output resistance. Use in conjunction with the registers RO_SRC[3:0] and 
              |                  | RO_SINK[3:0].                                                                   
              |                  | Bit[3] = Unused                                                                 
              |                  | bit[2] = Unused                                                                 
              |                  | bit[1] = RO_SRCSINK[1]                                                          
              |                  | bit[0] = RO_SRCSINK[0]                                                          
              |                  | (sent to Spear ANA_MISC_RO_SRCSINK[1:0])                                        
        ------+------------------+---------------------------------------------------------------------------------
           09 | SS_RO_SINK_WE    |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        08:05 | SS_RO_SINK       | These bits adjust driver output sinking resistance. Nominal is 50?.             
              |                  | 0111 = +3.5 ?                                                                   
              |                  | 0000 = 0%                                                                       
              |                  | 1000 = - 4 ?                                                                    
              |                  | (sent to Spear DRV_ROUT_RO_SINK[3:0])                                           
        ------+------------------+---------------------------------------------------------------------------------
           04 | SS_RO_SRC_WE     |                                                                                 
        ------+------------------+---------------------------------------------------------------------------------
        03:00 | SS_RO_SRC        | These bits adjust driver output sourcing resistance. Nominal is 50?.            
              |                  | 0111 = +3.5 ?                                                                   
              |                  | 0000 = 0%                                                                       
              |                  | 1000 = - 4 ?                                                                    
              |                  | (sent to Spear DRV_ROUT_RO_SRC[3:0])                                            
        ------+------------------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RPTI_MEM']='''

    0x05A0:    RPTI_MEM - RPTI lookup table

        .The RPT indirect counter value lookup table..

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        31:00 | DAT   | Repeat Value 
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['RPTI_MEM_P']='''

    0x05A4:    RPTI_MEM_P - RPTI lookup table pointer

        Pointer register incremented by access to RPTI_MEM

        ------+-------+----------------------
          Bit | Name  | Description          
        ------+-------+----------------------
        09:00 | ADR   | The RPTI_MEM address 
        ------+-------+---------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_CEN_CFG']='''

    0x0518:    RSP_CEN_CFG - RSP central configuration

        The low speed configuration sets the channel count of the 8 RSPG modules.

        ------+---------+-------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           07 | RSPM_WE | WE [5:0]                                                                                        
        ------+---------+-------------------------------------------------------------------------------------------------
        05:02 | RSPM    | RSP Module Count                                                                                
              |         | 0: Disables RSP                                                                                 
              |         | 1-8: Number of RSP Modules enabled. Modules are enabled in order 0 through 7                    
        ------+---------+-------------------------------------------------------------------------------------------------
        01:00 | RSPC    | RSP Channel Count mode                                                                          
              |         | This field sets the channel configuration for the 8 RSPG modules. This allows for (RSPM * RSPC) 
              |         | RSP channels where M is 0..8, C is 1,2,4,8                                                      
              |         | Valid combinations use the highest value of M.                                                  
              |         | 0: reserved                                                                                     
              |         | 1: reserved                                                                                     
              |         | 2: reserved                                                                                     
              |         | 3: 8 channels 0,1,2,3,4,5,6,7                                                                   
        ------+---------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_CHN_CFG']='''

    0x051C:    RSP_CHN_CFG - RSP channel configuration


        ------+---------+--------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                
        ------+---------+--------------------------------------------------------------------------------------------
           03 | MSPG_WE |                                                                                            
        ------+---------+--------------------------------------------------------------------------------------------
        02:00 | MSPG    | Selects the MSPG to provide load and next control to the RSPG when running MSP vectors and 
              |         | MSPEN is true                                                                              
        ------+---------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_IPTR']='''

    0x04A4:    RSP_IPTR - RSP current vector address

        The current pointer value

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        30:00 | ADR   | Current VMEM_DAT address in the RSP module 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_MEM']='''

    0x0568:    RSP_MEM - RSP vector memory

        This register provides the read write access to RSP vector data memory which is organized as 256 words by 32 bits. It can be written while the
        pattern is in a cpu loop,

        ------+-------+---------------------------------------------------------------------
          Bit | Name  | Description                                                         
        ------+-------+---------------------------------------------------------------------
        31:00 | DAT   | RSP data                                                            
              |       | The channel is identified by RSP_MEM_P.ADR [2:0]                    
              |       | 0: rspg channel 0 data. The 32 bits are executed serially lsb first 
              |       | 1: rspg channel 1                                                   
              |       | ...                                                                 
              |       | 7: rspg channel 7                                                   
        ------+-------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_MEM_P']='''

    0x056C:    RSP_MEM_P - RSP vector memory pointer

        Pointer register incremented by access to RSP_MEM

        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        07:00 | ADR   | The RSP_MEM address 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_SOC']='''

    0x0598:    RSP_SOC - RSP Segment order cache

        .The Register Send Pattern Segment Order Control, defines the start address and length of the RSP pattern to be executed out of RSP_MEM . May be
        written while in a cpu loop where no RSP Step instructions are begin used..

        ------+--------+-------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
           31 | EN_WE  |                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
           30 | EN     | Enable the RPSG.                                                                                
              |        | Also writing this bit loads the RSP_IPTR with the STA field value and resets the RSP_STPC step  
              |        | counter in preparation for executing the RSPG pattern.                                          
              |        | The same function is performed by VGEN_CSR_INIT_SEQ and the opcode LXSPP (RSP) from the PVPG or 
              |        | associated MSPG                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
           26 | DAT_WE | WE [25:0]                                                                                       
        ------+--------+-------------------------------------------------------------------------------------------------
        25:16 | LGTH   | Segment length-1                                                                                
              |        | The LGTH field prevents RSP_IPTR from moving beyond STA+LGTH                                    
        ------+--------+-------------------------------------------------------------------------------------------------
        09:00 | STA    | Pattern segment start address in RSP_MEM vector memory, in terms of 0 to 1023 vectors (not      
              |        | the same as RSP_MEM_P)                                                                          
        ------+--------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSP_STPC']='''

    0x04AC:    RSP_STPC - RSP Test Counter

        The current next counter value

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        31:00 | DAT   | Current next count  in the RSP module 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['RSRC']='''

    0x00F0:    RSRC - Resource register


        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
        07:00 | DAT   | Register based selected Resources. Used as the resource selection when the host transfer 
              |       | indicates to use this register                                                           
        ------+-------+------------------------------------------------------------------------------------------ 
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
registry['help']['reg']['SEQ_GOTO_PTR']='''

    0x0444:    SEQ_GOTO_PTR - Jump Target Cache Goto Pointer

        The current value for the goto pointer for Jump Target Cache blocks, and a valid bit to indicate the block must be loaded by the Prime function.
        The sequencer parameter field contains the cache block number to jump to and this register contains the vector address. For GOTO and short JSR
        subroutine instructions a single seq_goto_ptr entry is required. For JSR instructions without the short parameter, 2 consecutive seq_goto_ptr
        entries are required where the second ADR field is +128 from the first entry.

        ------+-------+-------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                               
        ------+-------+-------------------------------------------------------------------------------------------
           31 | EN    | Indicates this cache block is utilized and must be loaded by the prime function before    
              |       | pattern burst                                                                             
        ------+-------+-------------------------------------------------------------------------------------------
        29:00 | ADR   | Goto Vector Address for the cache block indicated by SEQ_GOTO_PTR_P CNUM field. The 3 lsb 
              |       | are ignored by the memory access module and set to 0.                                     
        ------+-------+------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEQ_GOTO_PTR_P']='''

    0x044C:    SEQ_GOTO_PTR_P - Pointer for SEQ_GOTO_PTR


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        04:00 | CNUM  | Index into the hydrant SEQ_GOTO_PTR                                                         
              |       | Note that cnum 0 corresponds to physical cache block 63, and 31 to cache block 32. Physical 
              |       | cache block 32 is accessed directly by PVPC_MEM_P 0x8000.                                   
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['SEQ_JSRI']='''

    0x0440:    SEQ_JSRI - Indirect subroutine target

        This provides an indirect address for the JSRI jump subroutine opcode. This register may be updated by the cpu at any time, but for predictable
        operation while the pattern is running, the pattern should be in a cpu loop that does not contain an active JSRI instruction.

        ------+-------+------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                              
        ------+-------+------------------------------------------------------------------------------------------
           15 | SHORT | Indicates that the subroutine is fully contained with the targeted cache blocks. This    
              |       | allows the start point to be anywhere in the targeted cache blocks.                      
        ------+-------+------------------------------------------------------------------------------------------
        13:08 | INDX  | Index into the array of SEQ_GOTO_PTR registers. This provides the full vector address of 
              |       | the start of the cache block.                                                            
        ------+-------+------------------------------------------------------------------------------------------
        06:00 | OFFS  | Offset in to the 128 location cache.                                                     
              |       | If short OFFS may be 0 to127                                                             
              |       | if not short OFFS may 0 to 7                                                             
        ------+-------+------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SEQ_STAT_FLG']='''

    0x0450:    SEQ_STAT_FLG - Sequencer Status Flags

        This register allows for readback of the sequencer status flags that are set externally and evaluated in order to determine a branch/jump
        condition. This is the state of flags as set/cleared by the cpu or the sequencer flag opcodes and may differ from VGEN_STAT. The cpu controlled
        state is only transferred into VGEN_STAT by a Resume event. Only [7:4] are transferred. This transfer places the state of these 4 flags into the
        sequencer pipeline at the same time for all segments of Stinger instruments running in lock step.
        The status flags can also be set or cleared via the data bus, see SEQ_STAT_FLG_SET and SEQ_STAT_FLG_CLR for details.

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        07:00 | VAL   | Status Flag                              
              |       | Bit[0] : Match active/                   
              |       | Bit[1] : Reserved                        
              |       | Bit[2] : Test Count Inhibit(TCI) flag    
              |       | Bit[3] : IFAIL                           
              |       | Bit[4] : CPU, Cleared by resume trigger. 
              |       | Bit[5] : General purpose flag F1         
              |       | Bit[6] : General purpose flag F2         
              |       | Bit[7] : General purpose flag F3         
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['SEQ_STAT_FLG_CLR']='''

    0x0458:    SEQ_STAT_FLG_CLR - Sequencer Status Flags clear controls

        This register allows for databus clearing of the sequencer status flags that are normally set externally and evaluated in order to determine a
        branch/jump condition.
        See SEQ_STAT_FLG for more details.

        ------+-------+-------------------
          Bit | Name  | Description       
        ------+-------+-------------------
        07:00 | VAL   | Clear Status Flag 
        ------+-------+------------------- 
'''

#################################################################################
registry['help']['reg']['SEQ_STAT_FLG_SET']='''

    0x0454:    SEQ_STAT_FLG_SET - Sequencer Status Flags set controls

        This register allows for databus setting of the sequencer status flags that are normally set externally and evaluated in order to determine a
        branch/jump condition.
        See SEQ_STAT_FLG for more details.

        ------+-------+-----------------
          Bit | Name  | Description     
        ------+-------+-----------------
        07:00 | VAL   | Set Status Flag 
        ------+-------+----------------- 
'''

#################################################################################
registry['help']['reg']['SIG_ID']='''

    0x05E8:    SIG_ID - Maps channel to virtual channel number

        Maps the signal/scan ID of the received compressed data packet to a resource.  The corresponding resource is used to determine which per-
        resource GWID table is used to decompress the data.  If multiple SIG_ID registers contain the same signal/scan ID, the lowest matching resource
        is used.

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
           14 | EN_WE |                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
           13 | EN    | 1: The signal/scan ID in the ID field is valid.                                            
              |       | 0: ID field value is not valid and not used to compare against the incoming signal/scan ID 
        ------+-------+--------------------------------------------------------------------------------------------
           12 | ID_WE |                                                                                            
        ------+-------+--------------------------------------------------------------------------------------------
        11:00 | ID    | Indicates the global signal/scan ID corresponding to this resource                         
        ------+-------+-------------------------------------------------------------------------------------------- 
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

    0x0100:    STATUS - Status readback

        This is the status for the device for polling by the status poller

        ------+----------+--------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                          
        ------+----------+--------------------------------------------------------------------------------------
           31 | PGERR    | Period Generator Error - reserved                                                    
        ------+----------+--------------------------------------------------------------------------------------
           30 | TGERR    | Timing Generator Error see TG_CSR                                                    
        ------+----------+--------------------------------------------------------------------------------------
           29 | PSERR    | Pattern System Error see VGEN_CSR                                                    
        ------+----------+--------------------------------------------------------------------------------------
           28 | SPERR    | Spear interface Error                                                                
        ------+----------+--------------------------------------------------------------------------------------
           27 | DCRDY    | DC ddr3 sdram memory controller init completed                                       
        ------+----------+--------------------------------------------------------------------------------------
           26 | VMRDY    | VM sodimm  memory controller init completed                                          
        ------+----------+--------------------------------------------------------------------------------------
           25 | PE_BERR  | Pe bus error when pe register r/w is executed during adc measurement from LVL_STATUS 
        ------+----------+--------------------------------------------------------------------------------------
           24 | DAC_ERR  | This bit is no longer supported by the STGPAT FPGA from 1.4.106, reads back 0        
        ------+----------+--------------------------------------------------------------------------------------
           11 | LVL_BUSY | Level write in progress DAC_BUSY OR PE_BUSY from LVL_STATUS                          
        ------+----------+--------------------------------------------------------------------------------------
           10 | ADC_BUSY | Measurement in progress ADC_BUSY from LVL_STATUS                                     
        ------+----------+--------------------------------------------------------------------------------------
           09 | CAP_DONE | DCM has captured the requested length, from CGEN_CSR                                 
        ------+----------+--------------------------------------------------------------------------------------
           08 | CFLG     | Pattern CPU flag state from SEQ_STAT_FLG                                             
        ------+----------+--------------------------------------------------------------------------------------
           07 | F3       | Pattern Flag3 from SEQ_STAT_FLG                                                      
        ------+----------+--------------------------------------------------------------------------------------
           06 | F2       | Pattern Flag2 from SEQ_STAT_FLG                                                      
        ------+----------+--------------------------------------------------------------------------------------
           05 | F1       | Pattern Flag1 from SEQ_STAT_FLG                                                      
        ------+----------+--------------------------------------------------------------------------------------
           04 | PDONE    | Pattern run done, from VGEN_CSR                                                      
        ------+----------+--------------------------------------------------------------------------------------
           03 | INIT_SEQ | Prime in progress, from VGEN_CSR                                                     
        ------+----------+--------------------------------------------------------------------------------------
           02 | KAP      | Pattern is executing from KAP cache, set on entrance into KAP, from VGEN_CSR         
        ------+----------+--------------------------------------------------------------------------------------
           01 | BUSY     | Pattern executing from the segment order table, from VGEN_CSR                        
        ------+----------+--------------------------------------------------------------------------------------
           00 | RUN_EN   | Pattern primed or running, from VGEN_CSR                                             
        ------+----------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['STB_TGMSK']='''

    0x0130:    STB_TGMSK - Mask memory for the TGSTB marker

        Timing Mask data for STB. This register probably has no value to SW. Mainly used for debug and diagnostics.

        ------+-------+-----------------------------------------------------
          Bit | Name  | Description                                         
        ------+-------+-----------------------------------------------------
        15:00 | DAT   | This is the mask data for the STB TG memory entries 
              |       | Mask Address: (LSBs of TGPTR)                       
              |       | 00: associated with TGSTB addresses 0- 15           
              |       | 01: associated with TGSTB addresses 16-31           
              |       | 10: associated with TGSTB addresses 32-47           
              |       | 11: associated with TGSTB addresses 48-63           
        ------+-------+----------------------------------------------------- 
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
registry['help']['reg']['TESTMEM_D']='''

    0x003C:    TESTMEM_D - Test mode memory for TGDR and TGDAT

        Test bench memory. This memory is 64 deep and provides the TGDR and TGDAT input to the on chip Test Mode Data source (see section 7.1.2.1).  Use
        in conjunction with TESTMEM_P to program the test mode memory.

        ------+-------+------------------------------------------------------------------
          Bit | Name  | Description                                                      
        ------+-------+------------------------------------------------------------------
        15:00 | DAT   | [15:8]: 8 bits TGDR, 1 bit per channel, bit 15 is for channel 7. 
              |       | [7:0]: 8 bits TGDAT, 1 bit per channel, bit 7 is for channel 7.  
        ------+-------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TESTMEM_I']='''

    0x0040:    TESTMEM_I - Test mode memory for TGIO and TGIOE

        Test bench memory. This memory is 64 deep and provides the TGIO and TGIOE input to the on chip Test Mode Data source (see section 7.1.2.1).  Use
        in conjunction with TESTMEM_P to program the test mode memory.

        ------+-------+-------------------------------------------------------------------
          Bit | Name  | Description                                                       
        ------+-------+-------------------------------------------------------------------
        15:00 | DAT   | [15:8]: 8 bits TGIOE, 1 bit per channel, bit 15 is for channel 7. 
              |       | [7:0]: 8 bits TGIO, 1 bit per channel, bit 7 is for channel 7.    
        ------+-------+------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TESTMEM_P']='''

    0x0038:    TESTMEM_P - Test mode memory pointer


        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        05:00 | ADR   | Address Pointer for TESTMEM memory 
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TESTMEM_S']='''

    0x0044:    TESTMEM_S - Test mode memory for TGSTB, BOCS, BOCD and TSA

        Test bench memory. This memory is 64 deep and provides the TGIO and TGIOE input to the on chip Test Mode Data source (see section 7.1.2.1).  Use
        in conjunction with TESTMEM_P to program the test mode memory.

        ------+-------+-----------------------------------------------------------------
          Bit | Name  | Description                                                     
        ------+-------+-----------------------------------------------------------------
        15:00 | DAT   | [15]:BOCD, global                                               
              |       | [14]: BOCS, global                                              
              |       | [13:8]: TSA, global                                             
              |       | [7:0]: 8 bits TGSTB, 1 bit per channel, bit 7 is for channel 7. 
        ------+-------+----------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TEST_CFG']='''

    0x0030:    TEST_CFG - Test Mode Configuration

        Test Mode Configuration of the Test Mode Data Source for use on the Test bench. It can be used generate data patterns while bypassing the data-
        path de-multiplexed DDR interface to SPEAR.  See Section 7.1.2.1 for a description of how to use the Test Mode Data Source.

        ------+--------------+----------------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                          
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           13 | COUNT_WE     |                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
        12:07 | COUNT        | (Count_Modulus / Stop_Count) (for Test_Mode using counterandmemory)                                                  
              |              | Counter counts from 0 to Countandthen restarts at 0.                                                                 
              |              | If Run (bit 3) is set to 0 while counting, then stops counting at Count.                                             
              |              | Step (bit 5) overrides Count (ie, counter will single-step past Count).                                              
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           06 | STEP_WE      |                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           05 | STEP         | (for Test_Mode using counterandmemory)                                                                               
              |              | Increments current counter value by 1, up to Count_Limit (currently 63 decimal), ignoring Count_Modulus (bits 11:7). 
              |              | Run (bit 3) must be 0.                                                                                               
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           04 | RUN_WE       |                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           03 | RUN          | (for Test_Mode using counterandmemory)                                                                               
              |              | 0:  Does not count, or, if written to 0 while counting, stops counting at Count (bits 11:7).                         
              |              | 1:  Counts                                                                                                           
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           02 | TEST_MODE_WE |                                                                                                                      
        ------+--------------+----------------------------------------------------------------------------------------------------------------------
           00 | TEST_MODE    | 0:  Disable Test Modeandreset counter                                                                                
              |              | 1:  Test Mode using counterandmemory                                                                                 
        ------+--------------+---------------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_DAT0']='''

    0x0134:    TGCAL_DAT0 - Calibration data for TGDRV 0

        Fine calibration data for TGDRV Data 0.

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        09:00 | DAT   | TGDRV data low fine calibration 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_DAT1']='''

    0x0138:    TGCAL_DAT1 - Calibration data for TGDRV 1

        Fine calibration data for TGDRV Data 1.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        09:00 | DAT   | TGDRV data high fine calibration 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_IOD0']='''

    0x0140:    TGCAL_IOD0 - Calibration data for TGIOE 0 in clock mode

        Fine calibration data for TGIOE Enable 0.

        ------+-------+--------------------------------------------------
          Bit | Name  | Description                                      
        ------+-------+--------------------------------------------------
        09:00 | DAT   | TGIOE Drive Low fine calibration for clock mode. 
        ------+-------+-------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_IOD1']='''

    0x0148:    TGCAL_IOD1 - Calibration data for TGIOE 1 in clock mode

        Fine calibration data for TGIOE Enable 1, is also copied to SPEAR register

        ------+-------+---------------------------------------------------
          Bit | Name  | Description                                       
        ------+-------+---------------------------------------------------
        09:00 | DAT   | TGIOE Drive High fine calibration for clock mode. 
        ------+-------+--------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_IOE0']='''

    0x013C:    TGCAL_IOE0 - Calibration data for TGIOE 0

        Fine calibration data for TGIOE Enable 0.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        09:00 | DAT   | TGIOE Driver off fine calibration 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_IOE1']='''

    0x0144:    TGCAL_IOE1 - Calibration data for TGIOE 1

        Fine calibration data for TGIOE Enable 1, is also copied to SPEAR register

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        09:00 | DAT   | TGIOE Driver on  fine calibration 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGCAL_STB0A']='''

    0x014C:    TGCAL_STB0A - Calibration data for TGSTB0A

        Fine calibration data for TGSTB Compare Low

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        09:00 | DAT   | TGSTB comparator low A  fine calibration 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TGCAL_STB0B']='''

    0x0150:    TGCAL_STB0B - Calibration data for TGSTB0B

        Fine calibration data for TGSTB Compare Low

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        09:00 | DAT   | TGSTB comparator low B  fine calibration 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TGCAL_STB1A']='''

    0x0154:    TGCAL_STB1A - Calibration data for TGSTB 1A

        Fine calibration data for TGSTB Compare High

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        09:00 | DAT   | TGSTB comparator high A fine calibration 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TGCAL_STB1B']='''

    0x0158:    TGCAL_STB1B - Calibration data for TGSTB1B

        Fine calibration data for TGSTB Compare High

        ------+-------+------------------------------------------
          Bit | Name  | Description                              
        ------+-------+------------------------------------------
        09:00 | DAT   | TGSTB comparator high B fine calibration 
        ------+-------+------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TGDRV']='''

    0x011C:    TGDRV - TG Drive Data Marker Memory

        Timing Generator data for Drive Data. Memory is 64 deep by 10 wide. This memory should not be directly written by SW! The entire TG marker
        should be written to FPGA, which will automatically transfer the PE portion of the marker data

        ------+--------+-----------------------------------------------------
          Bit | Name   | Description                                         
        ------+--------+-----------------------------------------------------
           09 | MSKDRV | 0: generate marker                                  
              |        | 1: mask marker, this bit can be set by TGMSK:MSKDRV 
        ------+--------+-----------------------------------------------------
        08:00 | DAT    | This is the vernier data for the marker             
        ------+--------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGFMT']='''

    0x0114:    TGFMT - TG Format

        Drive and IO formatter control and configuration.

        ------+---------+-------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                           
        ------+---------+-------------------------------------------------------------------------------------------------------
           15 | FIOE_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
        14:13 | FIOE    | FORCE the IO_ENABLE in the pin electronics driver. This has no effect on the state of the IO          
              |         | formatter flip flop which retains its state and is controlled by the SIOE field. When this force is   
              |         | released the driver will return to the enable state indicated by the output of the drive IO           
              |         | formatter.                                                                                            
              |         | FIOE[1] FIOE[0]                                                                                       
              |         | 0    X Pattern                                                                                        
              |         | 1     0 Force Driver Off                                                                              
              |         | 1     1 Force Driver On                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------
           12 | FDAT_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
        11:10 | FDAT    | FORCE the DATA in the pin electronics driver. This has no effect on the state of the IO               
              |         | formatter flip flop which retains its state and is controlled by the SDAT field. When this force is   
              |         | released the driver will return to the logic level indicated by the output of the drive formatter (as 
              |         | selected by register DRIVER_MODE).                                                                    
              |         | FDAT[1] FDAT[0]                                                                                       
              |         | 0    X Pattern                                                                                        
              |         | 1     0 Force Data 0                                                                                  
              |         | 1     1 Force Data 1                                                                                  
        ------+---------+-------------------------------------------------------------------------------------------------------
           09 | HOLD_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
           08 | HOLD    | A 1 masks all markers on drive and strobes to maintain the current formatter and strobe FF            
              |         | state.  This does not control the driver or comparator.                                               
              |         | 0: Pattern                                                                                            
              |         | 1: force the drive formatter and strobe FF to hold its current state                                  
        ------+---------+-------------------------------------------------------------------------------------------------------
           07 | SIOE_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
           06 | SIOE    | Preset the IO_ENABLE in the pin electronics driver. The WE bit initiates the generation of            
              |         | Control bits - 7                                                                                      
              |         | a pulse to preset the IO format flip flop and the value of bit[6] determines whether it is generated  
              |         | on the preset  off (0) or preset on(1) pin.  This control only presets the format flop which is       
              |         | overridden by any future marker pulses.  This will not override FIO.                                  
              |         | 0: preset OFF                                                                                         
              |         | 1: preset ON                                                                                          
        ------+---------+-------------------------------------------------------------------------------------------------------
           05 | SDAT_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
           04 | SDAT    | Preset the DATA in the pin electronics driver. The WE bit initiates the generation of a               
              |         | Control bits - 5                                                                                      
              |         | pulse to preset the drive format flip flop and the value of bit[4] determines whether it is generated 
              |         | on the preset low (0) or preset high(1) pin.  This control only presets the format flop which is      
              |         | overridden by any future marker pulses.  This will not override FDAT.                                 
              |         | 0: preset LOW                                                                                         
              |         | 1: preset HIGH                                                                                        
        ------+---------+-------------------------------------------------------------------------------------------------------
           03 | CH      | State of the high comparator data                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------------
           02 | CL      | State of the low comparator data                                                                      
        ------+---------+-------------------------------------------------------------------------------------------------------
           01 | I       | State of the drive enable in SPEAR                                                                    
        ------+---------+-------------------------------------------------------------------------------------------------------
           00 | D       | State of the drive data in SPEAR                                                                      
        ------+---------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGIOE']='''

    0x0120:    TGIOE - TG I/O Marker Memory

        Timing Generator data for IOE. Memory is 64 deep by 10 wide. This memory should not be directly written by SW! The entire TG marker should be
        written to FPGA, which will automatically transfer the PE portion of the marker data

        ------+--------+-----------------------------------------------------
          Bit | Name   | Description                                         
        ------+--------+-----------------------------------------------------
           09 | MSKIOE | 0: generate marker                                  
              |        | 1: mask marker, this bit can be set by TGMSK:MSKIOE 
        ------+--------+-----------------------------------------------------
        08:00 | DAT    | This is the vernier data for the marker             
        ------+--------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGMODE_DRV']='''

    0x0108:    TGMODE_DRV - TG mode control Drive

        TG Drive Mode

        ------+----------------+----------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                    
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           12 | LJCDIV_WE      |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
        11:09 | LJCDIV         | Divide ratio for LJC (Only valid for Even Channels 0,2,4,6.  Writing to the odd channel of a channel           
              |                | pair will do nothing.)                                                                                         
              |                | 000: Divide by 1 (no divide)                                                                                   
              |                | 001: Divide by 2                                                                                               
              |                | 010: Divide by 4                                                                                               
              |                | 011: Divide by 8                                                                                               
              |                | 100: Divide by 16                                                                                              
              |                | 101: Divide by 32                                                                                              
              |                | 110: Divide by 64                                                                                              
              |                | 111: Reserved                                                                                                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           08 | DRIVER_MODE_WE |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
        07:06 | DRIVER_MODE    | 0: Normal - Use Driver formatter output for driver input                                                       
              |                | 1: LJC Mode - Use LJC (possibly divided) for driver input (and force driver to be enabled)                     
              |                | 2: IO  - Use IO formatter for driver input (and force driver to be enabled)                                    
              |                | 3: Strobe - Use "Strobe High" to set driver high, and "Strobe Low" to set driver low (and force driver to be   
              |                | enabled).  This mode uses a separate test only formatting flop instead of the IO format flop.                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           05 | CLKMODE_WE     |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           04 | CLKMODE        | Write one to enable                                                                                            
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           03 | TERM_RLOAD_WE  |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           02 | TERM_RLOAD     | Enables high resistance RLOAD driver termination mode.  Used when a termination of greater than 50             
              |                | ohms is desired.                                                                                               
              |                | 0: Normal operation.                                                                                           
              |                | 1: RLOAD driver  termination mode is enabled.                                                                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           01 | TERM_VTT_WE    |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           00 | TERM_VTT       | Mode_VTT select. This bit determines what state the driver goes to when disabled.                              
              |                | 0: Selects drive HiZ when drive enable is low.                                                                 
              |                | 1: Selects drive to VTT level when drive enable is high.  VTT voltage level is programmed with register VTERM. 
              |                | TERM_RLOAD TERM_VTT                                                                                            
              |                | 0  0  Drive HiZ when driver is disabled.                                                                       
              |                | 0  1  Drive to VTT at 50 ohms when driver is disabled.                                                         
              |                | 1  0  Drive to VTT at termination resistance determined by                                                     
              |                | RLOAD_SRCSINK[7:4], RLOAD_SRC[3:0], and                                                                        
              |                | RLOAD_SINK[3:0] when driver is disabled.                                                                       
              |                | 1  1  Invalid state. Do not use.                                                                               
        ------+----------------+---------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGMODE_STB']='''

    0x010C:    TGMODE_STB - TG mode control  Strobe

        TG Strobe Mode

        ------+------------+---------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                 
        ------+------------+---------------------------------------------------------------------------------------------
           14 | FRCPTR_WE  |                                                                                             
        ------+------------+---------------------------------------------------------------------------------------------
        13:12 | FRCPTR     | Force strobe A B pointer selection.                                                         
              |            | 0,1: normal                                                                                 
              |            | 2: Force A                                                                                  
              |            | 3: Force B                                                                                  
        ------+------------+---------------------------------------------------------------------------------------------
           11 | DDS_STB_WE |                                                                                             
        ------+------------+---------------------------------------------------------------------------------------------
           10 | DDS_STBL   | This bit controls the test MUX between the strobe low (BCL) vernier output and the strobe   
              |            | FF.  Used for DDS clock calibration and testing of the timing verniers.                     
              |            | 0: none                                                                                     
              |            | 1: select DDS clock for strobe times                                                        
        ------+------------+---------------------------------------------------------------------------------------------
           09 | DDS_STBH   | This bit controls the test MUX between the strobe high(ACH) vernier output and the strobe   
              |            | FF.  Used for DDS clock calibration and testing of the timing verniers.                     
              |            | 0: none                                                                                     
              |            | 1: select DDS clock for strobe times                                                        
        ------+------------+---------------------------------------------------------------------------------------------
           08 | STB_SEL_WE |                                                                                             
        ------+------------+---------------------------------------------------------------------------------------------
           07 | LOW_SEL    | Select input to Edge Strobe FF and Pre-scaler. This bit controls the test MUX following the 
              |            | compare low (BCL) comparator.                                                               
              |            | 0: Select BCL (Below Comparator Low). Normal operation.                                     
              |            | 1: IO (ENA input to DUT drive) for CL.                                                      
        ------+------------+---------------------------------------------------------------------------------------------
           06 | HIGH_SEL   | Select input to Edge Strobe FF and Pre-scaler                                               
              |            | 0: Select ACH (Above Comparator High). Normal operation..                                   
              |            | 1: Select DRIVE (D input to DUT driver) for CH.                                             
        ------+------------+---------------------------------------------------------------------------------------------
           05 | PRE_WE     |                                                                                             
        ------+------------+---------------------------------------------------------------------------------------------
        04:03 | PRE        | Pre-scaler for capture data                                                                 
              |            | 0: normal path                                                                              
              |            | 1: divide by 2 (also selects pre-scaler output to TX (to STGPAT))                           
              |            | 2: divide by 4 (also selects pre-scaler output to TX (to STGPAT))                           
              |            | 3: divide by 8 (also selects pre-scaler output to TX (to STGPAT))                           
        ------+------------+---------------------------------------------------------------------------------------------
           02 | STB_WE     |                                                                                             
        ------+------------+---------------------------------------------------------------------------------------------
        01:00 | STB        | Strobe mode                                                                                 
              |            | 0: Normal, channel generates fail signals                                                   
              |            | 1: Waveform Capture mode, no user strobe                                                    
              |            | 2: TSU sample mode, no user strobe                                                          
              |            | 3: pin fail mask, channel does not generate fail signals                                    
        ------+------------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGMODE_TST']='''

    0x0110:    TGMODE_TST - TG mode control Test

        TG Test Mode

        ------+----------------+-------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                           
        ------+----------------+-------------------------------------------------------------------------------------------------------
           05 | COMPHI_SSEL_WE |                                                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------------
        04:03 | COMPHI_SSEL    | Ach_esff is one of the input signals to DMUX0.                                                        
              |                | 0: Use ach_mux as the source of ach_esff (ach_mux is either the output of the high comparator (ACH)   
              |                | or the D (drive) input to the DUT driver, as selected by TGMODE_STB, bits [6].                        
              |                | Or                                                                                                    
              |                | Use output of ach pre-scalar if TGMODE_STB[4:3] ? 0.                                                  
              |                | 1: Use bcl_mux as the source of ach_esff. The bcl_mux selects either the output of the low comparator 
              |                | (BCL) or the IO (enable) input to the DUT driver, as selected by TGMODE_STB[7].                       
              |                | Or                                                                                                    
              |                | Use output of bcl pre-scalar if TGMODE_STB[4:3] ? 0.                                                  
              |                | 2: Use the output the ACH Strobe Output FIFO as the source of ach_esff.  The input to the ACH Strobe  
              |                | Output FIFO  is either the ACH Edge Strobe FF output or the, as determined by TGMODE_STB[4:3].        
              |                | Or                                                                                                    
              |                | The output of the ACH pre-scalar strobe flip flop if TGMODE_STB[4:3] ? 0.                             
              |                | 3: Use the output the BCL Strobe Output FIFO as the source of ach_esff.  The input to the BCL Strobe  
              |                | Output FIFO  is the BCL Edge Strobe FF output,                                                        
              |                | or                                                                                                    
              |                | The output of the ACH pre-scalar strobe flip flop if TGMODE_STB[4:3] ? 0.                             
        ------+----------------+-------------------------------------------------------------------------------------------------------
           02 | COMPLO_SSEL_WE |                                                                                                       
        ------+----------------+-------------------------------------------------------------------------------------------------------
        01:00 | COMPLO_SSEL    | Bcl_esff is one of the input signals to DMUX0.                                                        
              |                | 0: Use ach_mux as the source of bcl_esff (ach_mux is either the output of the high comparator (ACH)   
              |                | or the D (drive) input to the DUT driver, as selected by TGMODE_STB, bits [6].                        
              |                | Or                                                                                                    
              |                | Use output of ach pre-scalar if TGMODE_STB[4:3] ? 0.                                                  
              |                | 1: Use bcl_mux as the source of bcl_esff. The bcl_mux selects either the output of the low comparator 
              |                | (BCL) or the IO (enable) input to the DUT driver, as selected by TGMODE_STB[7].                       
              |                | Or                                                                                                    
              |                | Use output of bcl pre-scalar if TGMODE_STB[4:3] ? 0.                                                  
              |                | 2: Use the output the ACH Strobe Output FIFO as the source of bcl_esff.  The input to the ACH Strobe  
              |                | Output FIFO  is either the ACH Edge Strobe FF output or the, as determined by TGMODE_STB[4:3].        
              |                | Or                                                                                                    
              |                | The output of the ACH pre-scalar strobe flip flop if TGMODE_STB[4:3] ? 0.                             
              |                | 3: Use the output the BCL Strobe Output FIFO as the source of bcl_esff.  The input to the BCL Strobe  
              |                | Output FIFO  is the BCL Edge Strobe FF output,                                                        
              |                | or                                                                                                    
              |                | The output of the ACH pre-scalar strobe flip flop if TGMODE_STB[4:3] ? 0.                             
        ------+----------------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGMSK']='''

    0x0118:    TGMSK - TG Mask


        ------+--------+-----------------------------------------------------------------------------------
          Bit | Name   | Description                                                                       
        ------+--------+-----------------------------------------------------------------------------------
           02 | MSKSTB | Write 1 to mask TG_STB at all locations. Effect can be read back in TGSTB_MSKSTB. 
              |        | Writing a "0" does nothing.                                                       
        ------+--------+-----------------------------------------------------------------------------------
           01 | MSKIOE | Write 1 to mask TG_IOE at all locations. Effect can be read back in TGIOE_MSKIOE. 
              |        | Writing a "0" does nothing.                                                       
        ------+--------+-----------------------------------------------------------------------------------
           00 | MSKDRV | Write 1 to mask TG_DRV at all locations. Effect can be read back in TGDRV_MSKDRV. 
              |        | Writing a "0" does nothing.                                                       
        ------+--------+----------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGOVR_DAT']='''

    0x015C:    TGOVR_DAT - Override data for TGDRV0 and TGDRV1

        Manual override vernier data for TGDRV Data 0 and Data 1 verniers. This vernier data is selected when VERN_OVR bit (in CTRL register) is set to
        "1'".

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        15:08 | DAT1  | TGDRV data high vernier override setting.             
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+-------------------------------------------------------
        07:00 | DAT0  | TGDRV data low vernier override setting.              
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGOVR_IOE']='''

    0x0160:    TGOVR_IOE - Override data for TGIOE0 and TGIOE1

        Manual override vernier data for TGIO Enable 0 and Enable 1 verniers. This vernier data is selected when VERN_OVR bit (in CTRL register) is set
        to "1'".

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        15:08 | IOE1  | TGIOE drive on vernier override setting.              
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+-------------------------------------------------------
        07:00 | IOE0  | TGIOE drive off vernier override setting.             
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGOVR_STB0']='''

    0x0164:    TGOVR_STB0 - Override data for TGSTB0A and TGSTB0B

        Manual override vernier data for TGSTB low verniers. This vernier data is selected when VERN_OVR bit (in CTRL register) is set to "1'".

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        15:08 | A     | TGSTB strobe low A vernier  override setting.         
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+-------------------------------------------------------
        07:00 | B     | TGSTB strobe low B vernier  override setting.         
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGOVR_STB1']='''

    0x0168:    TGOVR_STB1 - Override data for TGSTB1A and TGSTB1B

        Manual override vernier data for TGSTB high verniers. This vernier data is selected when VERN_OVR bit (in CTRL register) is set to "1'".

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        15:08 | A     | TGSTB strobe high A vernier override setting.         
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+-------------------------------------------------------
        07:00 | B     | TGSTB strobe high B vernier override setting.         
              |       | "00000000" = min delay (0ns)                          
              |       | "11111111" = max delay (2.5ns after span calibration) 
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TGPERIOD']='''

    0x00D8:    TGPERIOD - TG Period Memory

        Timing Generator data for Period. Memory is 64 deep and contains Vernier period data

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        08:00 | DAT   | Period Generator Value 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['TGPERIOD_P']='''

    0x00DC:    TGPERIOD_P - TG Period Memory Ptr


        ------+-------+-----------------------------
          Bit | Name  | Description                 
        ------+-------+-----------------------------
        05:00 | ADR   | Address for TGPERIOD memory 
        ------+-------+----------------------------- 
'''

#################################################################################
registry['help']['reg']['TGPTR']='''

    0x00D4:    TGPTR - Memory Ptr for: TGDRV. TGIOE, TGSTB, DRV_TGMSK, IOE_TGMSK, STB_TGMSK

        Pointer for all the TG memories and TG mask hydrant memories

        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        05:00 | ADR   | Address for TGDRV/IOE/STB memory and TGMSK registers 
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TGSTB']='''

    0x0124:    TGSTB - TG Strobe Marker Memory

        Timing Generator data for STB. Memory is 64 deep by 10 wide. This memory should not be directly written by SW! The entire TG marker should be
        written to FPGA, which will automatically transfer the PE portion of the marker data

        ------+--------+-----------------------------------------------------
          Bit | Name   | Description                                         
        ------+--------+-----------------------------------------------------
           09 | MSKSTB | 0: generate marker                                  
              |        | 1: mask marker, this bit can be set by TGMSK:MSKSTB 
        ------+--------+-----------------------------------------------------
        08:00 | DAT    | This is the vernier data for the marker             
        ------+--------+----------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_COMP_TRIG']='''

    0x0864:    TG_COMP_TRIG - Comparator Trigger event

        Any comparator can be selected to drive any 1 of the 8 event lines. The rising or falling edge of the dut can be selected to generate a pulse on
        1 of 8 event lines. Also level can be selected to pass through the comparator state without edge detection. Note that it requires two register
        writes, the first with EN=0 the second with EN=1 to effectively change the setup.

        ------+--------+----------------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                                    
        ------+--------+----------------------------------------------------------------------------------------------------------------
           16 | LVL_WE | WE [15]                                                                                                        
        ------+--------+----------------------------------------------------------------------------------------------------------------
           15 | LVL    | Enable event level to track comparator output                                                                  
              |        | 0: event pulse                                                                                                 
              |        | 1: event level                                                                                                 
        ------+--------+----------------------------------------------------------------------------------------------------------------
           14 | EN_WE  | WE [13:10]                                                                                                     
        ------+--------+----------------------------------------------------------------------------------------------------------------
           13 | EN     | Enable event.                                                                                                  
              |        | When changing the setup in this register this bit should be written to 0 to avoid noise in the event system. A 
              |        | second write with EN=1 will then bring the new setup state into effect. No changes occur without the rising    
              |        | transition on EN.                                                                                              
              |        | Also the EN will be effectively 0 until the pattern burst is executed. If LVL=1 the comparator state will      
              |        | continue to be transmitted after the pattern burst concludes. No edge detection occurs outside of the pattern  
              |        | burst.                                                                                                         
        ------+--------+----------------------------------------------------------------------------------------------------------------
        12:10 | EV     | Event number to drive                                                                                          
        ------+--------+----------------------------------------------------------------------------------------------------------------
           09 | CMP_WE | WE [8:0]                                                                                                       
        ------+--------+----------------------------------------------------------------------------------------------------------------
           08 | CMP    | Comparator to select.                                                                                          
              |        | 0: Comparator Low Vol, which is 1 when the DUT is below Vol                                                    
              |        | 1: Comparator High Voh, which is 1 when the DUT is above Voh                                                   
        ------+--------+----------------------------------------------------------------------------------------------------------------
           07 | POL    | Polariity                                                                                                      
              |        | 0: Invert the comparator state                                                                                 
              |        | 1: No inversion of comparator state                                                                            
        ------+--------+----------------------------------------------------------------------------------------------------------------
        05:00 | CH     | Channel to select as trigger source.                                                                           
        ------+--------+---------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_CSR']='''

    0x0838:    TG_CSR - Tgen Control and Status

        Control and Status of the TGEN. All ERR fields are reset on pattern start or KAP exit.

        ------+--------------+----------------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                                    
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           31 | SAW_ERR      | 1 indicates the while pattern is busy a period ram was written at a location that was being accessed           
              |              | for functional operation. Assumes no time set switch in the CPU loop, and because there is only one period ram 
              |              | this is only reported on resource 0.                                                                           
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           30 | SERR         | TGSTB programming error, out of orderTC from counters or TC in same cycle, minimum retrigger violation         
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           29 | IERR         | TGIOE programming error, out of orderTC from counters or TC in same cycle, minimum retrigger violation         
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           28 | DERR         | TGDRV programming error, out of orderTC from counters or TC in same cycle, minimum retrigger violation         
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           27 | TSUERR       | TSU Mode Error is set when vector is checking for L,H,V,M and not masked by X or TG_STB.MSK while also         
              |              | in TSU mode according to TG_MODE_STB.                                                                          
              |              | No error if PFM field is 1.                                                                                    
              |              | No error if PSR_MODE_STB.MASK is 1                                                                             
              |              | This detects if the TSU or SYNC mode has been left true in functional test by mistake.                         
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           03 | INH_TGERR_WE |                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           02 | INH_TGERR    | Inhibit the ERR fields in this register from contributing to the TGERR signal. Normal operation                
              |              | enables these error bits to generate a TGERR signal that  can be used by the history log                       
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           01 | PFM_WE       |                                                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------------------------
           00 | PFM          | Pin fail mask, channel does not generate fail signals to dcm/vmc                                               
        ------+--------------+---------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_DAC_PWRCTL']='''

    0x0D64:    TG_DAC_PWRCTL - DAC Power control setting register

        Note:  This register is no longer used.  The DAC_PWRCTL register in Spear should be read directly.
        Shadowed version of DAC enable control register FV bit in Spear DAC_PWRCTL register.  Note that the other bits in the Spear DAC_PWRCTL register
        are not shadowed here.
        These power control bits are used for power dissipation optimization during power up and mode switching. This register should not be directly
        written by S/W! FPGA FW will control the bits in this register based on the SW PE mode selected.

        ------+-----------+-----------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                             
        ------+-----------+-----------------------------------------------------------------------------------------
           11 | FV_ENA_WE |                                                                                         
        ------+-----------+-----------------------------------------------------------------------------------------
           10 | FV_ENA    | Power up enable for FV level DAC. Controls "Enable DAC" pin on the FV DAC core.  The FV 
              |           | DAC "Enable Bias" pin is hardwired to a logic"1"                                        
        ------+-----------+----------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_DRV']='''

    0x0818:    TG_DRV - data timing

        Timing memory for the TGDRV marker. The fine delay value is copied to the SPEAR chip TGDRV register, and this register should be used to
        ensure matching data in Stgpat and Spear.
        When reading from this register, the notification of a read event is not forwarded on to Spear thus TG_TIMESET_P in StgPat and Spear will not be
        in sync.

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
           30 | MSK   | 0: generate marker                                    
              |       | 1: mask marker, this bit can be set by TG_MODE.MSKDRV 
        ------+-------+-------------------------------------------------------
        22:00 | DAT   | User Timing for drive data edges                      
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_DRVDAT_T0']='''

    0x0854:    TG_DRVDAT_T0 - TGDR T0 coarse offset


        ------+-------+----------------------------------------
          Bit | Name  | Description                            
        ------+-------+----------------------------------------
        03:00 | DAT   | T0 coarse offset for drive data timing 
        ------+-------+---------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_FMT']='''

    0x0848:    TG_FMT - Tgen channel Format

        This maps the 3 bit vector code to the DATA, IOEN and strobe expect fields.

        ------+-------+----------------------------------------------------
          Bit | Name  | Description                                        
        ------+-------+----------------------------------------------------
        06:05 | IOEN  | Driver enable                                      
              |       | 0: off, enable 0, set  previous_state to 0         
              |       | 1: on, enable 1, set previous_state to 1           
              |       | 2: enable is previous_state                        
        ------+-------+----------------------------------------------------
        04:03 | DAT   | Drive data                                         
              |       | 0: data 0, set previous_state to 0                 
              |       | 1: data 1, set previous_state to 1                 
              |       | 2: data is previous_state                          
        ------+-------+----------------------------------------------------
        02:01 | EXP   | Expect data                                        
              |       | 0: expect low Fail if CMPLO false                  
              |       | 1: expect high, Fail if CMPHI false                
              |       | 2: expect mid level, Fail if (CMPLO or CMPHI)      
              |       | 3: expect valid level, Fail if NOT(CMPLO or CMPHI) 
        ------+-------+----------------------------------------------------
           00 | MSK   | Mask FAIL                                          
        ------+-------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_FMT_P']='''

    0x084C:    TG_FMT_P - Format Memory ptr

        Pointer for. TG_FMT

        ------+-------+--------------------
          Bit | Name  | Description        
        ------+-------+--------------------
        02:00 | ADR   | Address in memory, 
        ------+-------+-------------------- 
'''

#################################################################################
registry['help']['reg']['TG_IOCK_T0']='''

    0x08E0:    TG_IOCK_T0 - TGIO clk mode T0 coarse offset


        ------+-------+-----------------------------------------------------------------
          Bit | Name  | Description                                                     
        ------+-------+-----------------------------------------------------------------
        03:00 | DAT   | T0 coarse offset for IO TG data timing. Replaces TG_IOE_T0 when 
              |       | TG_MODE_DRV.CLKMODE is 1.                                       
        ------+-------+----------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_IOE']='''

    0x0820:    TG_IOE - IO enable timing

        Timing memory for the TGIOE marker. The fine delay value is copied to the SPEAR chip TGIOE register, and this register should be used to ensure
        matching data in Stgpat and Spear.
        When reading from this register, the notification of a read event is not forwarded on to Spear thus TG_TIMESET_P in StgPat and Spear will not be
        in sync.

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
           30 | MSK   | 0: generate marker                                    
              |       | 1: mask marker, this bit can be set by TG_MODE.MSKIOE 
        ------+-------+-------------------------------------------------------
        22:00 | DAT   | User Timing for driver enable edges                   
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_IOEN_T0']='''

    0x0858:    TG_IOEN_T0 - TGIO T0 coarse offset


        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        03:00 | DAT   | T0 coarse offset for driver on/of normal mode timing 
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TG_LJC_DIV']='''

    0x0834:    TG_LJC_DIV - LJC Divider

        This data is copied to the SPEAR device into registers TGMODE_DRV. To ensure lock step operation this register is used and not the spear
        PE_TGMODE_DRV. This provides access to the even channel register when either resource of the odd/even pair is selected.

        ------+--------+-----------------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                               
        ------+--------+-----------------------------------------------------------------------------------------------------------
           12 | DIV_WE |                                                                                                           
        ------+--------+-----------------------------------------------------------------------------------------------------------
        11:09 | DIV    | Divide ratio for LJC (Only valid for Even Channels 0,2,4,6.  Writing to the odd channel of a channel pair 
              |        | will transfer the data to the even channel register)                                                      
              |        | 000: Divide by 1 (no divide)                                                                              
              |        | 001: Divide by 2                                                                                          
              |        | 010: Divide by 4                                                                                          
              |        | 011: Divide by 8                                                                                          
              |        | 100: Divide by 16                                                                                         
              |        | 101: Divide by 32                                                                                         
              |        | 110: Divide by 64                                                                                         
              |        | 111: Reserved                                                                                             
        ------+--------+----------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_LTSA']='''

    0x0800:    TG_LTSA - Local Timeset Address

        This feature is no longer available. The Instruction word TSA field bits 5:0 are used to address the the TG rams during pattern execution.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        05:00 | LTSA  | None         
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['TG_LTSA_P']='''

    0x0804:    TG_LTSA_P - LTSA pointer


        ------+-------+---------------------
          Bit | Name  | Description         
        ------+-------+---------------------
        07:00 | ADR   | Pointer for TG_LTSA 
        ------+-------+--------------------- 
'''

#################################################################################
registry['help']['reg']['TG_MASK']='''

    0x0828:    TG_MASK - All Marker Mask

        Mask preset for all timeset locations. This register also accesses Spear TGMSK, and should be used to ensure matching data in Stgpat and Spear.

        ------+--------+----------------------------------------------------------------------------
          Bit | Name   | Description                                                                
        ------+--------+----------------------------------------------------------------------------
           23 | MSKSTB | Write 1 to mask TG_STB at all locations. Effect can be read back in TG_STB 
        ------+--------+----------------------------------------------------------------------------
           22 | MSKIOE | Write 1 to mask TG_IOE at all locations. Effect can be read back in TG_IOE 
        ------+--------+----------------------------------------------------------------------------
           21 | MSKDRV | Write 1 to mask TG_DRV at all locations. Effect can be read back in TG_DRV 
        ------+--------+---------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_MODE_DRV']='''

    0x083C:    TG_MODE_DRV - Tgen Driver Mode of Opertation

        The mode of operation of the TGs. This data is copied to the SPEAR device into registersTGMODE_DRV. To ensure lock step operation this register
        is used and not the spear PE_TGMODE_DRV

        ------+----------------+----------------------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                                    
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           12 | LJCDIV_WE      |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
        11:09 | LJCDIV         | Divide ratio for LJC (Only valid for Even Channels 0,2,4,6.  Writing to the odd channel of a channel           
              |                | pair will do nothing.)                                                                                         
              |                | 000: Divide by 1 (no divide)                                                                                   
              |                | 001: Divide by 2                                                                                               
              |                | 010: Divide by 4                                                                                               
              |                | 011: Divide by 8                                                                                               
              |                | 100: Divide by 16                                                                                              
              |                | 101: Divide by 32                                                                                              
              |                | 110: Divide by 64                                                                                              
              |                | 111: Reserved                                                                                                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           08 | DRIVER_MODE_WE |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
        07:06 | DRIVER_MODE    | 0: Normal - Use Driver formatter output for driver input                                                       
              |                | 1: LJC Mode - Use LJC (possibly divided) for driver input (and force driver to be enabled)                     
              |                | 2: IO  - Use IO formatter for driver input (and force driver to be enabled)                                    
              |                | 3: Strobe - Use "Strobe High" to set driver high, and "Strobe Low" to set driver low (and force driver to be   
              |                | enabled).  This mode uses a separate test only formatting flop instead of the IO format flop.                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           05 | CLKMODE_WE     |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           04 | CLKMODE        | Write one to enable                                                                                            
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           03 | TERM_RLOAD_WE  |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           02 | TERM_RLOAD     | Enables high resistance RLOAD driver termination mode.  Used when a termination of greater than 50             
              |                | ohms is desired.                                                                                               
              |                | 0: Normal operation.                                                                                           
              |                | 1: RLOAD driver  termination mode is enabled.                                                                  
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           01 | TERM_VTT_WE    |                                                                                                                
        ------+----------------+----------------------------------------------------------------------------------------------------------------
           00 | TERM_VTT       | Mode_VTT select. This bit determines what state the driver goes to when disabled.                              
              |                | 0: Selects drive HiZ when drive enable is low.                                                                 
              |                | 1: Selects drive to VTT level when drive enable is high.  VTT voltage level is programmed with register VTERM. 
              |                | TERM_RLOAD TERM_VTT                                                                                            
              |                | 0  0  Drive HiZ when driver is disabled.                                                                       
              |                | 0  1  Drive to VTT at 50 ohms when driver is disabled.                                                         
              |                | 1  0  Drive to VTT at termination resistance determined by                                                     
              |                | RLOAD_SRCSINK[7:4], RLOAD_SRC[3:0], and                                                                        
              |                | RLOAD_SINK[3:0] when driver is disabled.                                                                       
              |                | 1  1  Invalid state. Do not use.                                                                               
        ------+----------------+---------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_MODE_STB']='''

    0x0840:    TG_MODE_STB - Tgen Strobe Mode of Opertation

        The mode of operation of the TGs. This data is copied to the SPEAR device into register TGMODE_STB. To ensure lock step operation this register
        is used in place of PE_TGMODE_STB

        ------+------------+-----------------------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                                     
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           17 | SSC_FA     | SSC tracking feature available.                                                                                 
              |            | 0: indicates a version of FPGA is loaded which does not incorporate the SSC TMPG feunctionality                 
              |            | 1: this fpga version supports SSC Tracking Mode Pattermn Generator funciont                                     
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           16 | SSC_WE     |                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           15 | SSC        | 0: normal mode not tracking                                                                                     
              |            | 1: ssc tracking mode enable                                                                                     
              |            | Tracking causes the TG LTSA to be sourced from a track mode engine. This specialized mode allows capture data   
              |            | to be collected each tester cycle but normal pass/fail operations are masked.                                   
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           14 | FRCPTR_WE  |                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
        13:12 | FRCPTR     | Force strobe A B pointer selection.                                                                             
              |            | 0,1: normal                                                                                                     
              |            | 2: Force A                                                                                                      
              |            | 3: Force B                                                                                                      
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           11 | DDS_STB_WE |                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           10 | DDS_STBL   | This bit controls the test MUX between the strobe low (BCL) vernier output and the strobe FF.  Used             
              |            | for DDS clock calibration and testing of the timing verniers.                                                   
              |            | 0: none                                                                                                         
              |            | 1: select DDS clock for strobe times                                                                            
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           09 | DDS_STBH   | This bit controls the test MUX between the strobe high(ACH) vernier output and the strobe FF.  Used             
              |            | for DDS clock calibration and testing of the timing verniers.                                                   
              |            | 0: none                                                                                                         
              |            | 1: select DDS clock for strobe times                                                                            
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           08 | STB_SEL_WE |                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           07 | LOW_SEL    | Select input to Edge Strobe FF and Prescaler. This bit controls the test MUX following the compare              
              |            | low (BCL) comparator.                                                                                           
              |            | 0: Select BCL (Below Comparator Low). Normal operation.                                                         
              |            | 1: IO (ENA input to DUT drive) for CL.                                                                          
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           06 | HIGH_SEL   | Select input to Edge Strobe FF and Prescaler                                                                    
              |            | 0: Select ACH (Above Comparator High). Normal operation..                                                       
              |            | 1: Select DRIVE (D input to DUT driver) for CH.                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           05 | PRE_WE     |                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
        04:03 | PRE        | Prescaler for capture data                                                                                      
              |            | 0: normal path                                                                                                  
              |            | 1: divide by 2 (also selects prescaler output to TX (to STGPAT))                                                
              |            | 2: divide by 4 (also selects prescaler output to TX (to STGPAT))                                                
              |            | 3: divide by 8 (also selects prescaler output to TX (to STGPAT))                                                
        ------+------------+-----------------------------------------------------------------------------------------------------------------
           02 | STB_WE     |                                                                                                                 
        ------+------------+-----------------------------------------------------------------------------------------------------------------
        01:00 | STB        | Strobe mode.  This field is only for debug purposes.  It is a direct reflection of the TGMODE_STB register      
              |            | in Spear.  The PSR_MODE_STB register should be used to set the strobe mode in Spear, as it provides a           
              |            | separately controllable bit for each strobe mode.                                                               
              |            | The readback value of these bits reflects the current strobe mode in Spear, whether it was written through this 
              |            | register or PSR_MODE_STB.  This field should only be read when LVL_BUSY is 0, as that will ensure any writes to 
              |            | PSR_MODE_STB have been captured in this register.                                                               
              |            | 0: Normal, channel generates fail signals                                                                       
              |            | 1: Waveform Capture mode, no user strobe                                                                        
              |            | 2: TSU sample mode, no user strobe                                                                              
              |            | 3: pin fail mask, channel does not generate fail signals                                                        
        ------+------------+----------------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_PEFMT']='''

    0x08E8:    TG_PEFMT - TG Format

        Drive and IO formatter control and configuration.  This register is a shadow of the TGFMT register writeable bits in Spear.  The read only bits
        in the Spear TGFMT register are not provided in this register. The Spear TG_FMT register must be read directly to obtain the status of these
        bits.

        ------+---------+-------------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                           
        ------+---------+-------------------------------------------------------------------------------------------------------
           15 | FIOE_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
        14:13 | FIOE    | FORCE the IO_ENABLE in the pin electronics driver. This has no effect on the state of the IO          
              |         | formatter flip flop which retains its state and is controlled by the SIOE field. When this force is   
              |         | released the driver will return to the enable state indicated by the output of the drive IO           
              |         | formatter.                                                                                            
              |         | FIOE[1] FIOE[0]                                                                                       
              |         | 0    X Pattern                                                                                        
              |         | 1     0 Force Driver Off                                                                              
              |         | 1     1 Force Driver On                                                                               
        ------+---------+-------------------------------------------------------------------------------------------------------
           12 | FDAT_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
        11:10 | FDAT    | FORCE the DATA in the pin electronics driver. This has no effect on the state of the IO               
              |         | formatter flip flop which retains its state and is controlled by the SDAT field. When this force is   
              |         | released the driver will return to the logic level indicated by the output of the drive formatter (as 
              |         | selected by register DRIVER_MODE).                                                                    
              |         | FDAT[1] FDAT[0]                                                                                       
              |         | 0    X Pattern                                                                                        
              |         | 1     0 Force Data 0                                                                                  
              |         | 1     1 Force Data 1                                                                                  
        ------+---------+-------------------------------------------------------------------------------------------------------
           09 | HOLD_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
           08 | HOLD    | A 1 masks all markers on drive and strobes to maintain the current formatter and strobe FF            
              |         | state.  This does not control the driver or comparator.                                               
              |         | 0: Pattern                                                                                            
              |         | 1: force the drive formatter and strobe FF to hold its current state                                  
        ------+---------+-------------------------------------------------------------------------------------------------------
           07 | SIOE_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
           06 | SIOE    | Preset the IO_ENABLE in the pin electronics driver. The WE bit initiates the generation of            
              |         | Control bits - 7                                                                                      
              |         | a pulse to preset the IO format flip flop and the value of bit[6] determines whether it is generated  
              |         | on the preset  off (0) or preset on(1) pin.  This control only presets the format flop which is       
              |         | overridden by any future marker pulses.  This will not override FIO.                                  
              |         | 0: preset OFF                                                                                         
              |         | 1: preset ON                                                                                          
        ------+---------+-------------------------------------------------------------------------------------------------------
           05 | SDAT_WE |                                                                                                       
        ------+---------+-------------------------------------------------------------------------------------------------------
           04 | SDAT    | Preset the DATA in the pin electronics driver. The WE bit initiates the generation of a               
              |         | Control bits - 5                                                                                      
              |         | pulse to preset the drive format flip flop and the value of bit[4] determines whether it is generated 
              |         | on the preset low (0) or preset high(1) pin.  This control only presets the format flop which is      
              |         | overridden by any future marker pulses.  This will not override FDAT.                                 
              |         | 0: preset LOW                                                                                         
              |         | 1: preset HIGH                                                                                        
        ------+---------+------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_PERIOD']='''

    0x0808:    TG_PERIOD - Tester Period

        The main user period. One of 64 values selected by the TG_LTSA for the first pin group as addressed by the global TSA
        Spear register TGPERIOD is written to when this register is written, and this register should be used to ensure matching data in Stgpat and
        Spear.

        ------+-------+------------------------------------------------------------------------
          Bit | Name  | Description                                                            
        ------+-------+------------------------------------------------------------------------
        22:00 | DAT   | User Period Value                                                      
              |       | Bits 22:9 = Major (5ns resolution) Period Value                        
              |       | Bits 8:0 = Vernier (~9.8pS resolution) Period Value                    
              |       | A value less than 0x200 should not be used as resolution less than 5nS 
              |       | is not allowed.                                                        
        ------+-------+------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TG_PERIOD_P']='''

    0x080C:    TG_PERIOD_P - pointer

        Spear register TGPERIOD_P is written to when this register is written, and this register should be used to ensure matching data in Stgpat and
        Spear.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        05:00 | ADR   | Pointer for TG_PERIOD, TG_PERIODB 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_PMU_CFG']='''

    0x0D60:    TG_PMU_CFG - PMU Configuration and Control

        Shadowed version of PMU_CFG mode register in Spear.

        ------+------------------+---------------------------------------------------------------------------------------------------
          Bit | Name             | Description                                                                                       
        ------+------------------+---------------------------------------------------------------------------------------------------
           14 | DISC_COMP_OUT_WE |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           13 | DISC_COMP_OUT    | None                                                                                              
        ------+------------------+---------------------------------------------------------------------------------------------------
           12 | CON_COMP_RSEN_WE |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
        11:10 | CON_COMP_RSEN    | This bit is used to connect a compensation capacitors across Rsense.                              
        ------+------------------+---------------------------------------------------------------------------------------------------
           09 | REMOTE_WE        |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           08 | REMOTE           | This bit enables PMU remote sense mode.  This bit needs to be set on the channel that is          
              |                  | being used as the force (only even channels should be in REMOTE).  The channel that is being used 
              |                  | as sense must be configured through register settings such that the PMU is disconnected and the   
              |                  | driver is tri-stated.  Hi-Z of sense channel is not automated within the hardware. Remote sense   
              |                  | (determined by this bit and the MV bit in the PMU_CFGN register only) causes an ADC measurement   
              |                  | of this channel to come from the remote sense channel (odd channel in pair). For debug purposes   
              |                  | only, a force channel measurement will also occur from this channel and be placed in the odd      
              |                  | channels PMU_ADC register (local sense)                                                           
              |                  | 0: Normal PMU operation                                                                           
              |                  | 1: Remote sense is connected to adjacent channel DUT pin. Adjacent odd/even channel pairs can be  
              |                  | used together to force voltage and sense voltage at the DUT.  LOOP must also be set to "1". See   
              |                  | Figure 3.                                                                                         
        ------+------------------+---------------------------------------------------------------------------------------------------
           07 | FB_WE            |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           06 | FB               | This bit selects the PMU feedback mode                                                            
              |                  | 0:                                                                                                
              |                  | 1:                                                                                                
        ------+------------------+---------------------------------------------------------------------------------------------------
           05 | LOOP_WE          |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           04 | LOOP             | This bit selects between tight loop operation and normal operation on the PMU. Tight loop         
              |                  | is used for setting a stable default condition and when forcing voltage while PMU is being used   
              |                  | as a resistive load. See Figure 3.                                                                
              |                  | 0: Default, tight loop enabled                                                                    
              |                  | 1: Normal PMU operation                                                                           
        ------+------------------+---------------------------------------------------------------------------------------------------
           03 | FI_FV_WE         |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           02 | FI_FV            | This bit selects between FI or FV mode.                                                           
              |                  | 0: FV                                                                                             
              |                  | 1: FI                                                                                             
        ------+------------------+---------------------------------------------------------------------------------------------------
           01 | CONNECT_WE       |                                                                                                   
        ------+------------------+---------------------------------------------------------------------------------------------------
           00 | CONNECT          | This bit enables PMU output.                                                                      
              |                  | 0: PMU output is tri-stated                                                                       
              |                  | 1: PMU is active                                                                                  
        ------+------------------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_PMU_IRNG']='''

    0x0D5C:    TG_PMU_IRNG - PMU Current Range and Compensation Control

        This register controls the PMU base current range resistors and PMU stability compensation control. It is a shadow of the register, PMU_IRNG, in
        Spear.
        When PMU termination mode is enabled it is possible to connect multiple ranges in parallel but FI/MI are not supported in this configuration.
        See section 4.2.1 , section 4.2.5 , and Figure 5 in the Spear FS for details on recommended usage.

        ------+--------------+---------------------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                             
        ------+--------------+---------------------------------------------------------------------------------------------------------
           15 | COMP_WE      |                                                                                                         
        ------+--------------+---------------------------------------------------------------------------------------------------------
        14:13 | CCOMPC_RSEN  | Duplicate signal, Unused                                                                                
        ------+--------------+---------------------------------------------------------------------------------------------------------
           12 | DISC_COMP_OS | Duplicate signal, unused                                                                                
        ------+--------------+---------------------------------------------------------------------------------------------------------
        11:07 | COMPC        | This bit selects compensation capacitor. Each bit enables one.                                          
              |              | Bit 0: 10pF                                                                                             
              |              | Bit 1: 20pF                                                                                             
              |              | Bit 2: 40pF                                                                                             
              |              | Bit 3: 70pF                                                                                             
              |              | Bit 4: 150pF                                                                                            
        ------+--------------+---------------------------------------------------------------------------------------------------------
           06 | RNG_WE       |                                                                                                         
        ------+--------------+---------------------------------------------------------------------------------------------------------
        05:00 | RNG          | PMU Range selection                                                                                     
              |              | Control bits - 5:0                                                                                      
              |              | Bit 0 = Selects PMU FI/MI range of 2uA (250 k? resistor)                                                
              |              | Bit 1 = Selects PMU FI/MI range of 20uA (25 k? resistor)                                                
              |              | Bit 2 = Selects PMU FI/MI range of 200uA (2.5 k? resistor)                                              
              |              | Bit 3 = Selects PMU FI/MI range of 2mA (250 ? resistor)                                                 
              |              | Bit 4 = Selects PMU FI/MI range of 50mA (10 ? resistor).  Reduced voltage range at max current  in this 
              |              | mode.                                                                                                   
              |              | Bit 5 = Unused                                                                                          
        ------+--------------+--------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_RTDFF']='''

    0x0860:    TG_RTDFF - Round Trip Delay


        ------+-------+-------------------------------------------------------------
          Bit | Name  | Description                                                 
        ------+-------+-------------------------------------------------------------
        07:00 | WDLY  | Delay added to TGST to enable write of PE capture data into 
              |       | capture fifo.                                               
        ------+-------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_STB']='''

    0x0824:    TG_STB - Strobe Timing

        Timing memory for the TGSTB marker. The fine delay value is copied to the SPEAR chip TGSTB register, and this register should be used to ensure
        matching data in Stgpat and Spear.
        When reading from this register, the notification of a read event is not forwarded on to Spear thus TG_TIMESET_P in StgPat and Spear will not be
        in sync.

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
           30 | MSK   | 0: generate marker                                    
              |       | 1: mask marker, this bit can be set by TG_MODE.MSKSTB 
        ------+-------+-------------------------------------------------------
        22:00 | DAT   | User Timing for strobe data edges                     
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TG_STROBE_T0']='''

    0x085C:    TG_STROBE_T0 - TGST T0 coarse offset


        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        03:00 | DAT   | T0 coarse offset for strobe timing 
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TG_TIMESET_P']='''

    0x081C:    TG_TIMESET_P - pointer

        Time set pointer for loading timing data rams. This register also accesses Spear TGPTR, and should be used to ensure matching data in Stgpat and
        Spear. Note that this register is really resources=0,8..63 to match the spear register but is defined as 1 per channel to aid s/w simulator
        support.

        ------+--------+------------------------------------
          Bit | Name   | Description                        
        ------+--------+------------------------------------
           15 | ADR_WE |                                    
        ------+--------+------------------------------------
        05:00 | ADR    | Pointer for TG_DRV, TG_IOE, TG_STB 
        ------+--------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['TG_WFCAP']='''

    0x0868:    TG_WFCAP - Waveform Capture Phase

        This controls the BOCS signal to the spear device which generates a nominal 200MHz sample clock used in place of the normal user defined
        strobes. A write to this register will also cause data to be written to PE.CAP_VERN.

        ------+---------+-------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           15 | MODE_WE |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
           14 | MODE    | 0: BOCS to spear is the 200MHz sample clock for TMU mode, starting at pattern start             
              |         | 1: BOCS to spear is the 200MHZ waveform capture clock after trigger                             
        ------+---------+-------------------------------------------------------------------------------------------------
           13 | TMUV_WE |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        12:11 | TMUV    | For TMU Capture Mode                                                                            
              |         | 0: Do not increment vernier                                                                     
              |         | 1: Increment vernier by 1 LSB                                                                   
              |         | 2: Increment vernier by 3 LSBs                                                                  
              |         | 3: Increment vernier by 5 LSBs                                                                  
              |         | This modifies the rate of the capture 200MHz sample clock. Writing to this register causes a    
              |         | write to the Spear equivalent CAP_VERN. This vernier value modifies the default 5.0ns sample    
              |         | clock for anti-aliasing purposes. The capture clock is utilized by channels where the           
              |         | comparator data is captured and returned to the channel TMU logic. Individual channels can      
              |         | select this sample clock in place of normal strobes in TG_MODE.STB.                             
        ------+---------+-------------------------------------------------------------------------------------------------
           10 | WFCV_WE |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        09:00 | WFCV    | Shifts the waveform cap strobe from BOC by this amount, 0-9.99ns range                          
              |         | This is the phase of the waveform capture 200MHz sample clock. Writing to this register causes  
              |         | a write to the Spear equivalent CAP_VERN. The DCM capture rate is 100M samples per second, so   
              |         | the 5ns bit [9] in theis register is implemented in the stgpat to delay sample recording by one 
              |         | clock tick. The tester cycle to start capture is indicated by CGEN_TRIG_CNT.                    
        ------+---------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_FREQ_CSR']='''

    0x0900:    TM_FREQ_CSR - Frequency measurement control

        Time Measurement Frequency counter gate control.

        ------+-------+---------------------------------------------------------------------------------
          Bit | Name  | Description                                                                     
        ------+-------+---------------------------------------------------------------------------------
           04 | EN_WE |                                                                                 
        ------+-------+---------------------------------------------------------------------------------
        03:02 | EN    | Enable the frequency counter gate                                               
              |       | 0: close gate                                                                   
              |       | 1: open gate on Pattern TMU trigger bit                                         
              |       | 2: open gate immediately for TM_FREQ_GATE time                                  
              |       | 3: open gate manually, for event counting, no valid gate time, close with EN =0 
        ------+-------+---------------------------------------------------------------------------------
           01 | ARMD  | Enabled waiting for trigger to open gate                                        
        ------+-------+---------------------------------------------------------------------------------
           00 | BSY   | Triggered and Gate is open                                                      
        ------+-------+--------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_FREQ_CTR']='''

    0x0908:    TM_FREQ_CTR - Frequency counter channel result

        Time Measurement Frequency counter data. The counter only counts when the GATE is open. The clock to the counter is selected from a comparator
        data. The channel must be in SAMPLE mode in TG_MODE, not user strobes. The counter is reset to 0 at the GATE open event, and the data remains
        available until the next GATE open event. The BSY bit in TM_FREQ_CSR indicates the gate is still open and this counter may change value.

        ------+--------+-------------------------------------------------------------------------------------------------
          Bit | Name   | Description                                                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
           28 | EN_WE  |                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
           27 | EN     | 0: do not make a measurement, do not reset CTR on GATE                                          
              |        | 1: make a measurement on receiving a gate signal. This allows individual channels to be enabled 
              |        | while preserving data in disabled channels.                                                     
        ------+--------+-------------------------------------------------------------------------------------------------
           26 | CMP_WE |                                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
           25 | CMP    | Comparator slection for clock input to the counter                                              
              |        | 0: CLO falling DUT output                                                                       
              |        | 1: CHI rising DUT output                                                                        
        ------+--------+-------------------------------------------------------------------------------------------------
           24 | OVF    | Overflow, the GATE count is too long and the counter overflowed due to the number of            
              |        | stimulus events                                                                                 
        ------+--------+-------------------------------------------------------------------------------------------------
        23:00 | CTR    | Count value.                                                                                    
              |        | Frequency = CTR/TM_FREQ_GATE/5ns                                                                
        ------+--------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_FREQ_GATE']='''

    0x0904:    TM_FREQ_GATE - Frequency measurement gate

        Time Measurement Frequency counter gate time value.

        ------+-------+-------------------------------------------------------------
          Bit | Name  | Description                                                 
        ------+-------+-------------------------------------------------------------
        31:00 | GATE  | Gate time, during which the frequency counter is allowed to 
              |       | increment.                                                  
        ------+-------+------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_GATE_DLY']='''

    0x090C:    TM_GATE_DLY - Gate Delay to Channel

        Time Measurement Frequency counter gate delay per channel, moves the gate signal from the central resource gate interval generator. Note that
        this circuit cannot retrigger in less time than the DLY value

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        07:00 | DLY   | Delay value with 5ns resolution. 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_SAMPL_CSR']='''

    0x0920:    TM_SAMPL_CSR - Sample clock control

        The comparator data is sampled in the SPEAR with a 200MHz clock. The phase of this clock is modified by this delay value. The period of the
        clock can be increased to avoid aliasing.

        ------+--------+--------------------------------------------------------------
          Bit | Name   | Description                                                  
        ------+--------+--------------------------------------------------------------
           13 | PER_WE |                                                              
        ------+--------+--------------------------------------------------------------
        12:08 | PER    | Period extension of the 5.0ns sample clock, lsb is 5.0ns/512 
        ------+--------+--------------------------------------------------------------
           07 | DLY_WE |                                                              
        ------+--------+--------------------------------------------------------------
        06:00 | DLY    | Capture clock phase delay, lsb 5.0ns/512.                    
        ------+--------+-------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_CSR']='''

    0x0910:    TM_TSU_CSR - Time Stamp control

        Time Measurement Timestamp Unit control. The Timestamp counter is a central resource whose value is recorded in channel memories by selected
        channel compartor events.

        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           12 | IN_MUX_WE |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        11:10 | IN_MUX    | Input select mode for TSU MEM                                                                    
              |           | 0: Select normal Input CH/CL (from spear)                                                        
              |           | The next 3 modes select the drive markers from StgPat for Debug                                  
              |           | 1: Select CH={BOCD,BOCS,LTSA[5:0]} CL={STB}                                                      
              |           | 2: Select CH={DAT}  CL={DR}                                                                      
              |           | 3: Select CH={IOE}  CL={IO}                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           09 | TRG_WE    |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        08:06 | TRG       | Select one of the 8 input events from the CPI segment event bus                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
           05 | EN_WE     |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
        04:02 | EN        | Enable the TSU Timestamp counter                                                                 
              |           | 0: disable, stop counter and recording                                                           
              |           | 1: enable on Pattern Start, counter resets to 0 on Pattern Start event, reset memory pointers to 
              |           | 0 immediately, enable recording at Pattern Start                                                 
              |           | 2: enable on Pattern TSU trigger bit, counter resets to 0 on trigger reset memory pointers to 0  
              |           | immediately, enable recording at trigger                                                         
              |           | 3: enable on segment event bus trigger selected by TRG, counter resets to 0 on trigger, reset    
              |           | memory pointers to 0 immediately, enable recording at trigger                                    
              |           | 4: enable manually, TSU counter resets to 0, reset memory pointers to 0 immediately, enable      
              |           | recording                                                                                        
        ------+-----------+--------------------------------------------------------------------------------------------------
           01 | WT        | Enabled waiting for trigger                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           00 | BSY       | Triggered and recording is enabled This bit is cleared by end of pattern execution or            
              |           | entering the KAP pattern.                                                                        
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_MEM']='''

    0x0918:    TM_TSU_MEM - Time stamp results memory

        Time Stamp Unit results memory. This memory can be read at any time during pattern execution or idle.

        ------+-------+-----------------------------------------------------------
          Bit | Name  | Description                                               
        ------+-------+-----------------------------------------------------------
           27 | CHR   | Comp high rising, DUT rising through VOH, DUT above VOH   
        ------+-------+-----------------------------------------------------------
           26 | CHF   | Comp high falling, DUT falling through VOH, DUT below VOH 
        ------+-------+-----------------------------------------------------------
           25 | CLR   | Comp low rising, DUT falling through VOL, DUT below VOL   
        ------+-------+-----------------------------------------------------------
           24 | CLF   | Comp low falling, DUT rising through VOL, DUT above VOL   
        ------+-------+-----------------------------------------------------------
        23:00 | DAT   | Timestamp value                                           
        ------+-------+----------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_MODE']='''

    0x091C:    TM_TSU_MODE - Time stamp channel mode

        Time Stamp Unit memory control per channel.. This controls the memory writes and reads. The enabled edges cause the TSU_STMP to be written into
        the TMU_TSU_MEM. The channel must be in SAMPLE mode for the TSU information to be valid.

        ------+---------+-------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           31 | C_WE    | WE [27:24]                                                                                      
        ------+---------+-------------------------------------------------------------------------------------------------
           30 | CHR     | Enable DUT rising through VOH, DUT above VOH                                                    
        ------+---------+-------------------------------------------------------------------------------------------------
           29 | CHF     | Enable DUT falling through VOH, DUT below VOH                                                   
        ------+---------+-------------------------------------------------------------------------------------------------
           28 | CLR     | Enable DUT falling through VOL, DUT below VOL                                                   
        ------+---------+-------------------------------------------------------------------------------------------------
           27 | CLF     | Enable DUT rising through VOL, DUT above VOL                                                    
        ------+---------+-------------------------------------------------------------------------------------------------
           23 | REC_WE  | WE [27:24]                                                                                      
        ------+---------+-------------------------------------------------------------------------------------------------
        22:19 | REC     | Record arm control. This will delay the recording of events until the specified event           
              |         | occurs. The arming event is not recorded.                                                       
              |         | 0: all enabled events are recorded after the counter is started                                 
              |         | 1: Start recording on DUT rising through VOH, DUT above VOH                                     
              |         | 2: Start recording on DUT falling through VOH, DUT below VOH                                    
              |         | 3: Start recording on DUT falling through VOL, DUT below VOL                                    
              |         | 4: Start recording on DUT rising through VOL, DUT above VOL                                     
        ------+---------+-------------------------------------------------------------------------------------------------
           18 | BUSY    | The REQS number of samples has not been reached.                                                
        ------+---------+-------------------------------------------------------------------------------------------------
           17 | REQS_WE |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        16:09 | REQS    | Required Samples, this is the number of samples expected to be recorded. BUSY remains at 1      
              |         | until this count is met. A 0 in this field means the BUSY remains low. This field does not stop 
              |         | samples from being captured, only controls the BUSY flag.                                       
        ------+---------+-------------------------------------------------------------------------------------------------
           08 | MAX     | Indicates that 128 entries were captured, otherwise ADR entries were captured. This is          
              |         | reset by TM_TSU_CSR.EN                                                                          
        ------+---------+-------------------------------------------------------------------------------------------------
           07 | ADR_WE  |                                                                                                 
        ------+---------+-------------------------------------------------------------------------------------------------
        06:00 | ADR     | Pointer to TMU_TSU_MEM is incremented on writes and reads of the ram, including during          
              |         | capture. This is reset by TM_TSU_CSR.EN                                                         
        ------+---------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['TM_TSU_STMP']='''

    0x0914:    TM_TSU_STMP - Time Stamp counter

        Time Measurement Time Stamp value.

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        23:00 | DAT   | Current timestamp counter value 
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['TRIG_FLG_EN']='''

    0x045C:    TRIG_FLG_EN - Sequencer Trigger Flag enables

        This register enables/disables pattern generation of the sequencer trigger flags.
        When a trigger flag is enabled, a pattern TRIGGER opcode will generate the assigned external operation.
        This register powers up with all trigger flags disabled.
        See TRIG_FLG_GEN for more details.

        ------+-------+--------------------------
          Bit | Name  | Description              
        ------+-------+--------------------------
        07:00 | VAL   | Enable for Trigger Flags 
        ------+-------+-------------------------- 
'''

#################################################################################
registry['help']['reg']['TRIG_FLG_GEN']='''

    0x0460:    TRIG_FLG_GEN - Sequencer Trigger Flag manual generation

        This register allows for manual generation of the normally pattern generated sequencer trigger flags.
        When a trigger flag is generated, either from a pattern opcode or via the databus, the assigned operation occurs.
        Operation assignments:
        trig_flag[0]: *Currently un-assigned*
        trig_flag[1]: Also set by FCC_TRC trigger on count
        trig_flag[7:2]: *Currently un-assigned*

        ------+-------+-------------------
          Bit | Name  | Description       
        ------+-------+-------------------
        07:00 | VAL   | Generate Triggers 
        ------+-------+------------------- 
'''

#################################################################################
registry['help']['reg']['TXRX_ALIGN']='''

    0x0020:    TXRX_ALIGN - TX and RX digital pins alignment

        This register provides modes in the data path for the TX and RX digital pins to allow alignment of data with respect to the clkref400 and
        clkref50 to be observed. Also allows a direct loopback path to test the link at full speed.
        The following is the current group assignments (specified by the RTL) for the spear while in loopback mode
        Select group=0,(reg=1)
        ch1 tgdat1_d[3:0]
        ch0 tgdat0_d[3:0]
        cl1 tgst1_d[3:0]
        cl0 tgst0_d[3:0]
        Select group=1,(reg=2)
        ch1 tgioe1_d[3:0]
        ch0 tgioe0_d[3:0]
        cl1 tgio1_d[3:0]
        cl0 tgio0_d[3:0]
        Select group=2,(reg=3)
        ch1 tgdr1_d[3:0]
        ch0 tgdr0_d[3:0]
        cl1 tgboc_d[3:0]
        cl0 tgtsa_d[3:0]

        ------+------------+---------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                           
        ------+------------+---------------------------------------------------------------------------------------
           07 | ALGN_WE    |                                                                                       
        ------+------------+---------------------------------------------------------------------------------------
        06:05 | ALGN       | Select an alignment mode                                                              
              |            | 0: static D0 input, rising edge of clkref400                                          
              |            | 1: static D1 input, falling edge of clkref400                                         
              |            | 2: clkref50 capture                                                                   
              |            | 3: loopback mode                                                                      
        ------+------------+---------------------------------------------------------------------------------------
           04 | LPBK_WE    |                                                                                       
        ------+------------+---------------------------------------------------------------------------------------
        03:02 | LPBK       | Connects the RX digital inputs to the TX digital outputs for alignment and diagnostic 
              |            | testing.                                                                              
              |            | 0: normal mode                                                                        
              |            | 1: select loopback group 0                                                            
              |            | 2: select loopback group 1                                                            
              |            | 3: select loopback group 2                                                            
        ------+------------+---------------------------------------------------------------------------------------
           01 | LPBK_EN_WE |                                                                                       
        ------+------------+---------------------------------------------------------------------------------------
           00 | LPBK_EN    | Connects the RX digital inputs to the TX digital outputs for alignment and diagnostic 
              |            | testing.                                                                              
              |            | 0: normal mode                                                                        
              |            | 1: select alignment data                                                              
        ------+------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VDAT']='''

    0x01C0:    VDAT - Vernier data diagnostic read back

        Vernier data diagnostic read back.  Reads back the last data input into the vernier data pipe. Register VDATPTR selects which vernier data is
        presented for read at this address.

        ------+-------+----------------------------------
          Bit | Name  | Description                      
        ------+-------+----------------------------------
        10:00 | VAL   | Last data input to vernier pipe. 
        ------+-------+---------------------------------- 
'''

#################################################################################
registry['help']['reg']['VDATPTR']='''

    0x00D0:    VDATPTR - Pointer for diagnostic vernier data read back from register VDAT

        Pointer for all the vernier data diagnostic read back (VDAT).  Reads back the last data input into the vernier data pipe.

        ------+-------+---------------------------
          Bit | Name  | Description               
        ------+-------+---------------------------
        02:00 | ADR   | Pointer for VDAT register 
              |       | 0 = Drive High            
              |       | 1 = Drive Low             
              |       | 2 = Enable High           
              |       | 3 = Enable Low            
              |       | 4 = Strobe High A         
              |       | 5 = Strobe High B         
              |       | 6 = Strobe Low A          
              |       | 7 = Strobe Low B          
        ------+-------+--------------------------- 
'''

#################################################################################
registry['help']['reg']['VERN_FIX_SPAN']='''

    0x01B4:    VERN_FIX_SPAN - Vernier span calibration setting. Span control is for fixed

        Vernier span value for fixed 1.25ns muxed delay in the verniers. Used to compensate vernier full scale span for process variation as well as to
        adjust full scale delay for variable clock.

        ------+-------+---------------------------------------------------------------------
          Bit | Name  | Description                                                         
        ------+-------+---------------------------------------------------------------------
        09:00 | VAL   | Span calibration  value for the vernier addressed in register       
              |       | VERN_MUXDLY_PTR.  Note: These are inverted polarity from VERN_SPAN. 
              |       | "0000000000" = max delay                                            
              |       | "1111111111" = min delay                                            
        ------+-------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VERN_FIX_SPAN_P']='''

    0x00CC:    VERN_FIX_SPAN_P - Pointer for Channel based VERN_FIX_SPAN

        Pointer for VERN_MUXDLY_SPAN register.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        02:00 | ADR   | Pointer for VERN_MUXDLY_SPAN register 
              |       | 0 =DRVH                               
              |       | 1 = DRVL                              
              |       | 2 = IOEH                              
              |       | 3 = IOEL                              
              |       | 4 = STB1A                             
              |       | 5 = STB1B                             
              |       | 6 = STB0A                             
              |       | 7 = STB0B                             
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VERN_SPAN']='''

    0x01B0:    VERN_SPAN - Vernier span calibration setting 10 bit plus control. Span

        Used to compensate vernier full scale span for process variation as well as to adjust full scale delay for variable clock. VERN_SPAN_PTR is used
        to determine which vernier is being addressed.  This controls the variable portion of the vernier delay.

        ------+--------+-----------------------------------------------------------------------------
          Bit | Name   | Description                                                                 
        ------+--------+-----------------------------------------------------------------------------
           12 | BYP_WE |                                                                             
        ------+--------+-----------------------------------------------------------------------------
           11 | BYP    | Vernier bypass enable.                                                      
        ------+--------+-----------------------------------------------------------------------------
           10 | VAL_WE |                                                                             
        ------+--------+-----------------------------------------------------------------------------
        09:00 | VAL    | Span calibration value for the vernier addressed in register VERN_SPAN_PTR. 
              |        | "0000000000" = min delay                                                    
              |        | "1111111111" = max delay                                                    
        ------+--------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VERN_SPAN_P']='''

    0x00C8:    VERN_SPAN_P - Pointer for Channel based VERN_SPAN

        Vernier span value for STB low B. Used to compensate vernier full scale span for process variation as well as to adjust full scale delay for
        variable clock.

        ------+-------+---------------------------------
          Bit | Name  | Description                     
        ------+-------+---------------------------------
        02:00 | ADR   | Pointer for VERN_SPAN  register 
              |       | 0 =DRVH                         
              |       | 1 = DRVL                        
              |       | 2 = IOEH                        
              |       | 3 = IOEL                        
              |       | 4 = STB1A                       
              |       | 5 = STB1B                       
              |       | 6 = STB0A                       
              |       | 7 = STB0B                       
        ------+-------+--------------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_CACHE_LOG']='''

    0x04C8:    VGEN_CACHE_LOG - Cache fetch history log

        The Cache Fetch history for the PVPG. The last 64 fetch operations are recorded here. This log is for fault debug not user pattern history. The
        Valid bit is cleared at init_seq and the pointer reset to 0. The pointer always wraps if more than 64 fetch instructions are issued.

        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        31:00 | DAT   | Log data, fields are dependent on ADR and there are 4 words per log entry   
              |       | ADR 1:0 == 0                                                                
              |       | 27:0 Fetch Request Pointer value                                            
              |       | ADR 1:0 == 1                                                                
              |       | 19:17 Current state of PVC state machine                                    
              |       | 16      Fetch request command bit                                           
              |       | 15      Abort request command bit                                           
              |       | 14     Tag request id bit, toggles with each fetch request                  
              |       | 13      cache Check bit, toggles with each fetch to the same block          
              |       | 12:7   Cache Block to be filled, one of 64                                  
              |       | 6:0     Request Length, note 64 is 128 user vectors                         
              |       | ADR 1:0 == 2                                                                
              |       | 27:0  Current vector address being executed by the sequencer                
              |       | ADR 1:0 == 3                                                                
              |       | 0        Valid entry, 1=entry is valid for last execution, 0=entry is stale 
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_CACHE_LOG_P']='''

    0x04C4:    VGEN_CACHE_LOG_P - Cache fetch log pointer

        Pointer to the cache fetch history log. Timing of the EN requires that it be written and read before reading back the log data. This log is for
        fault debug not user pattern history..

        ------+--------+--------------------------------------------------------------------
          Bit | Name   | Description                                                        
        ------+--------+--------------------------------------------------------------------
        23:16 | WADR   | Current value of the functional ptr                                
        ------+--------+--------------------------------------------------------------------
           11 | EN_WE  |                                                                    
        ------+--------+--------------------------------------------------------------------
           10 | EN     | Enable the functional operation mode of the log.                   
              |        | 0: the ADR field of this register is used to access the log memory 
              |        | 1: the functional mode of operation for the log memory.            
        ------+--------+--------------------------------------------------------------------
           09 | ADR_WE |                                                                    
        ------+--------+--------------------------------------------------------------------
        07:00 | ADR    | Address to be read from log memory                                 
        ------+--------+-------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_CACHE_STAT']='''

    0x0434:    VGEN_CACHE_STAT - Sequencer Cache status

        These read-only bits indicate the cache-ready status of the caches. The ERR and ST fields are also cleared by INIT_SEQ.

        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        27:03 | ADR   | Cache fetch vector block address (8 vector block)                                    
        ------+-------+--------------------------------------------------------------------------------------
           02 | ERR   | Cache check bit did not match expected value. All ERR bits are ored together to make 
              |       | VGEN_CSR_CACHE_ERR bit to indicate underflow in cache fetch operations.              
        ------+-------+--------------------------------------------------------------------------------------
        01:00 | ST    | Cache Status value                                                                   
              |       | 3: READY cache fetched, used then freed up to be ready for reuse                     
              |       | 2: USED: cache read during pattern burst                                             
              |       | 1: FETCHED: cache fetch completed                                                    
              |       | 0: NOP reset state                                                                   
        ------+-------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_CACHE_STAT_P']='''

    0x0438:    VGEN_CACHE_STAT_P - Sequencer Cache status pointer


        ------+-------+----------------------------
          Bit | Name  | Description                
        ------+-------+----------------------------
        05:00 | CNUM  | Pointer to VGEN_CACHE_STAT 
        ------+-------+---------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_CSR']='''

    0x0400:    VGEN_CSR - Vector Sequencer CSR

        This register is the control/status register for the Sequencer
        Pattern Execution States
        Pdone Init_seq KAP busy Run_en |  State
        ----------------------------------------------------
        0        0      0    0    0    | 0 IDLE
        0        1      0    0    0    | 8 PRIME
        0        0      0    0    1    | 1 PRIMED
        0        0      0    1    1    | 3 RUN
        1        0      0    0    1    |17 DONE
        1        0      1    0    0    |20 KAP
        0        1      1    0    0    |12 KAP_PRIME
        0        0      1    0    1    | 5 KAP_EXIT
        1        0      0    0    0    |16 KAP_STOP
        The name_ERR bits are Ored together to make PSERR in the STATUS register.

        ------+-----------+--------------------------------------------------------------------------------------------------
          Bit | Name      | Description                                                                                      
        ------+-----------+--------------------------------------------------------------------------------------------------
           31 | ADR_ERR   | Attempt to access pattern data beyond available ram size                                         
        ------+-----------+--------------------------------------------------------------------------------------------------
           30 | CACHE_ERR | Sequencer error, pattern data underflow. Pattern data not available in cache.                    
        ------+-----------+--------------------------------------------------------------------------------------------------
           29 | FRM_ERR   | Frame error due to length being shorter than the VGEN_FRAME register contents.                   
        ------+-----------+--------------------------------------------------------------------------------------------------
           28 | JSR_ERR   | Error in the subroutine state machine, too many JSR instructions, exceeded stack depth.          
        ------+-----------+--------------------------------------------------------------------------------------------------
           27 | RET_ERR   | Error in the subroutine state machine, too many RET instructions, exceeded stack depth.          
        ------+-----------+--------------------------------------------------------------------------------------------------
           26 | LPH_ERR   | Error in the loop state machine. Too many loop_head instructions, exceeded stack                 
        ------+-----------+--------------------------------------------------------------------------------------------------
           25 | LPT_ERR   | Error in the loop state machine. Too many loop_to instructions, exceeded stack                   
        ------+-----------+--------------------------------------------------------------------------------------------------
           24 | SEQ_ERR   | Error in the pattern execution state machine. Unexpected INIT_SEQ received and ignored.          
        ------+-----------+--------------------------------------------------------------------------------------------------
           23 | MTCH_ERR  | Error in the match loop. The conditional branch was executed before the fail could               
              |           | return 11+1 user cycles plus 550ns after ClrFlag SEQF                                            
        ------+-----------+--------------------------------------------------------------------------------------------------
           22 | DSP_ERR   | DSP sequencer error, pattern data underflow. Pattern data not available in cache.                
        ------+-----------+--------------------------------------------------------------------------------------------------
           21 | FRMTO_ERR | Frame loop timeout error. Frame is used as a conditional loopend. The loop was                   
              |           | executed the number of times indicated in the loophead instruction before the frame flag was     
              |           | cleared. Usually indicates another segment was still independently executing a preceding         
              |           | conditional (match) loop.                                                                        
        ------+-----------+--------------------------------------------------------------------------------------------------
           11 | CLR_PAT   | Clears the Enables in the pattern control. Note these affect the actions of the prime            
              |           | function. The pattern will run from existing PVSOC cache if a pattern burst is started           
              |           | The following fields are cleared to 0.                                                           
              |           | PVSOT_LEN_EN, DSPSOT_LEN_EN, MSP_VEC_LEN_EN, KAP_VEC_LEN_EN SEQ_GOTO_PTR EN for all locations.   
        ------+-----------+--------------------------------------------------------------------------------------------------
           10 | CPU_HALT  | Return pattern execution to IDLE                                                                 
        ------+-----------+--------------------------------------------------------------------------------------------------
           09 | DSP_SEG   | A cpu initiated fetch of the DSP is in progress after switching to a new segment (duration under 
              |           | 1us) see DSP_ISEG.                                                                               
        ------+-----------+--------------------------------------------------------------------------------------------------
           08 | EN_KAP_WE |                                                                                                  
        ------+-----------+--------------------------------------------------------------------------------------------------
           07 | EN_KAP    | 0: There is no active KAP pattern. At the the end of the pattern segment table the execution     
              |           | stops, BUSY drops. Any JMPKA instructions encountered in the pattern will also cause the         
              |           | execution to stop.                                                                               
              |           | 1: There is an active KAP pattern in cache ram. At the end of the pattern segment table the      
              |           | execution is continued from the KAP cache. BUSY remains high, KAP goes high. The JMPKA opcode in 
              |           | the pattern causes execution to continue from KAP and the rest of the pattern segment table is   
              |           | ignored.                                                                                         
        ------+-----------+--------------------------------------------------------------------------------------------------
           06 | KAPC      | KAP Cache address MSB for the currently active KAP execution. This divides the KAPC memory       
              |           | into two 128 vector segments so that KAPC other half can be primed in state kap_prime.. This is  
              |           | reset to 0 by init_seq in ps_prime state prior to the start of a pattern burst. The bit will     
              |           | toggle when moving from kap_exit to run state.                                                   
        ------+-----------+--------------------------------------------------------------------------------------------------
           05 | MODE_WE   | WE [4:3]                                                                                         
        ------+-----------+--------------------------------------------------------------------------------------------------
           04 | PDONE     | Pattern done, segment table end reached or HALT, HAL_FAIL, JMPKA encountered                     
        ------+-----------+--------------------------------------------------------------------------------------------------
           03 | INIT_SEQ  | Initialize sequencer, Prime the runtime caches from SDRAM. fetches cache blocks                  
              |           | indicated in the                                                                                 
              |           | SEQ_GOTO_PTR, PVSOT_PTR, DSPSOT_PTR,                                                             
              |           | MSPVEC_PTR,  KAP_VEC_PTR (if EN_KAP  and IDLE)                                                   
              |           | Writing to 1 causes reset of the *_ERR fields in this register, plus PFC_FAIL, *_FAIL_CNT*,      
              |           | *_TSTC*, VGEN_STAT, TG_MODE.*ERR                                                                 
              |           | TMU Gate signals                                                                                 
              |           | This bit is cleared to 0 when the priming sequence is complete.                                  
              |           | Moves from Idle to Primed state waiting for PSTART event                                         
              |           | Moves from KAP state to KAP_EXIT waiting for RESUME event                                        
        ------+-----------+--------------------------------------------------------------------------------------------------
           02 | KAP       | Pattern is executing from KAP cache, set on entrance into KAP. Write 1 to clear then             
              |           | generate RESUME event to synchronously exit KAP and halt execution.                              
        ------+-----------+--------------------------------------------------------------------------------------------------
           01 | BUSY      | Pattern execution is pending or is executing. Goes to 1 after PSTART or RESUME event and         
              |           | the Segement Order table vectors are being executed. Falls to 0 when not executing vectors from  
              |           | the segment order table and the Fail pipeline has completed.                                     
        ------+-----------+--------------------------------------------------------------------------------------------------
           00 | RUN_EN    | Run_enable                                                                                       
              |           | "run_enable" is used to switch between                                                           
              |           | 0:CPU mode                                                                                       
              |           | 1: RUN mode                                                                                      
              |           | Sequencer must be in CPU Access mode to load jump target caches and perform sequencer init.      
              |           | Sequencer Init on completion sets RUN mode to allow the Sequencer to execute vectors.            
        ------+-----------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_FRAME']='''

    0x04B8:    VGEN_FRAME - Pattern Frame length

        Vector generator minimum Frame length

        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        31:16 | CTR   | Count of the number of frame flag events generated. This is reset by init_seg in VGEN_CSR  
              |       | when in the IDLE state. It is not reset in any other state.                                
        ------+-------+--------------------------------------------------------------------------------------------
        15:00 | LGTH  | Minimum length of a Frame loop, 5ns lsb. A loop is defined by the spacing between Set_Flag 
              |       | Frame 1 commands The lsb of the field is 5ns.                                              
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VGEN_STAT']='''

    0x043C:    VGEN_STAT - Vector Sequencer Status

        This register contains the state of the flags used by the sequencer. They can be set or cleared under pattern opcode control.
        IFAIL inhibits fails being sent to the event switch and the history ram.
        MATCH overrides IFAIL to allow fails to be sent to the event switch for match loops across instruments.
        The IFAIL and MatchActive flags interact to ignore fails, and inhibit fails to the backplane.
        If Match : fails sent out
        Else if IFAIl : fails not sent out
        Else: fails sent out
        It is expected that both IFAIL and MatchActive are set true before a match loop
        The SetFlag and ClrFlag opcodes have special functions with respect to MatchActive:
        SetFlag IFAIL Match = and gt; IFAIL = 1, MatchActive = 1
        SetFlag IFAIL            = and gt; IFAIL = 1, MatchActive = 0
        ClrFlag IFAIL             = and gt; IFAIL = 0, MatchActive = 0

        ------+--------------+----------------------------------------------------------------------------------------------
          Bit | Name         | Description                                                                                  
        ------+--------------+----------------------------------------------------------------------------------------------
           30 | TRUE_FAIL    | Latch to indicate synchronous fail occurred outside match loop.                              
        ------+--------------+----------------------------------------------------------------------------------------------
        29:22 | LP_TO        | LoopN Timeout                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------
           21 | RPT_TO       | Repeat Timeout                                                                               
        ------+--------------+----------------------------------------------------------------------------------------------
           20 | MTCH_TO      | Match Timeout                                                                                
        ------+--------------+----------------------------------------------------------------------------------------------
           11 | DDUT         | Dead DUT flag, used by the opcode SetFlag to record the state of the SEQF flag into the      
              |              | PFC_DEAD_DUT register                                                                        
        ------+--------------+----------------------------------------------------------------------------------------------
           10 | MBSY         | MSPG Busy flag set by JSRM and cleared in the MSPG executing RET.                            
        ------+--------------+----------------------------------------------------------------------------------------------
           09 | FRM          | Frame Flag, indicating the vector sequencer is within a User Frame loop, set by opcode       
              |              | clear by Resume. Can be manipulated by opcode.                                               
        ------+--------------+----------------------------------------------------------------------------------------------
           08 | SEQF         | Sequencer Fail flag utilized in match mode.and selected by conditional opcode. Can be        
              |              | manipulated by opcode.                                                                       
        ------+--------------+----------------------------------------------------------------------------------------------
        07:00 | VGEN_SEQ_FLG | Vgen_seq flags, controlled by vector opcodes.                                                
              |              | The flags in bits [7:4] can also be controlled by the CPU. The values in bits 7:4 are mapped 
              |              | into register SEQ_STAT_FLG when the bit is changed in this register, by opcode.              
              |              | To change the state of a flag in this register from the CPU, write to SEQ_STAT_FLG_SET or    
              |              | SEQ_STAT_FLG_CLR, then generate a resume trigger. The resume will transfer the values of     
              |              | SEQ_STAT_FLG bits 7:4 into VGEN_STAT for use in conditional commands.                        
              |              | 0000_0001 : MatchActive                                                                      
              |              | 0000_0010 : Reserved                                                                         
              |              | 0000_0100 : Test Count Inhibit(TCI) flag                                                     
              |              | 0000_1000 : IFAIL                                                                            
              |              | 0001_0000 : CPU flag                                                                         
              |              | 0010_0000 : General purpose flag F1                                                          
              |              | 0100_0000 : General purpose flag F2                                                          
              |              | 1000_0000 : General purpose flag F3                                                          
        ------+--------------+---------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLC_CSR']='''

    0x054C:    VLC_CSR - Vector Load Cache Control/Status Register

        This register controls the vector load cache and its status. The vector load cache is used by the stream loader, the prime function in pattern
        initialize, and the VMEM_DAT register for access to the SODIMM memory. The is no arbitration, prime takes priority over stream loader, over
        VMEM_DAT which are mutually exclusive in normal operation. Any operation that does not have priority is simply dropped and not performed.

        ------+------------+--------------------------------------------------------------------------------------------------
          Bit | Name       | Description                                                                                      
        ------+------------+--------------------------------------------------------------------------------------------------
           30 | INSTRM     | In vld stream state, other requests are dropped                                                  
        ------+------------+--------------------------------------------------------------------------------------------------
           29 | INPRM      | In prime state, other requests are dropped                                                       
        ------+------------+--------------------------------------------------------------------------------------------------
           28 | VLD_PTR_OF | VLD_PTR overflow. This bit is set when the VLD_PTR is incremented beyond the                     
              |            | available vector memory and is reset only by a "vlc_reset". Inhibits writes to Pattern Memory if 
              |            | Overflow is detected.                                                                            
        ------+------------+--------------------------------------------------------------------------------------------------
        25:24 | VLCTL_SM   | For debug only; value of the vector-load-control state machine                                   
        ------+------------+--------------------------------------------------------------------------------------------------
        21:16 | GB         | SODIMM memory depth in GB                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           15 | VLC_RST    | VLC reset; resets all control and status for VLC                                                 
        ------+------------+--------------------------------------------------------------------------------------------------
           08 | FLUSH      | Flush now                                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           07 | FETCH      | Fetch now                                                                                        
        ------+------------+--------------------------------------------------------------------------------------------------
           06 | AF_WE      | WE [5:4]                                                                                         
        ------+------------+--------------------------------------------------------------------------------------------------
           05 | AFTCH      | Auto-fetch cache blocks                                                                          
        ------+------------+--------------------------------------------------------------------------------------------------
           04 | AFLSH      | Auto-flush cache blocks                                                                          
        ------+------------+--------------------------------------------------------------------------------------------------
        03:00 | DIRTY      | Cache dirty bits                                                                                 
        ------+------------+-------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_CNT_ACT']='''

    0x0544:    VLD_CNT_ACT - Vector Load Actual Vector Block Count

        The number of actual vectors received as determined by the number of Vectors in the packet.

        ------+-------+-----------------
          Bit | Name  | Description     
        ------+-------+-----------------
        14:00 | VAL   | Actual VB Count 
        ------+-------+----------------- 
'''

#################################################################################
registry['help']['reg']['VLD_CNT_EXP']='''

    0x0540:    VLD_CNT_EXP - Vector Load Expected Vector Block Count

        The number of expected vectors, 0 based.
        Value comes directly from Vector Length field in the packet header.

        ------+-------+------------------------
          Bit | Name  | Description            
        ------+-------+------------------------
        14:00 | VAL   | Expected Vector Length 
        ------+-------+------------------------ 
'''

#################################################################################
registry['help']['reg']['VLD_CSR']='''

    0x052C:    VLD_CSR - Pattern Vector load control and status

        This register controls the vector loading and status

        ------+----------------+---------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                           
        ------+----------------+---------------------------------------------------------------------------------------
        29:24 | VLD_SM         | For debug only; value of the vector-load state machine                                
        ------+----------------+---------------------------------------------------------------------------------------
           23 | CACHE_ERR      | When receiving packet_header the cache is not valid, vld_ptr must be written prior to 
              |                | packet. No data from the packet is written to memory.                                 
        ------+----------------+---------------------------------------------------------------------------------------
           21 | V_CNT_MISMATCH | Vector count mismatch. ERROR indicates expected count different than actual.          
              |                | Refer to VLD_CNT_EXP and VLD_CNT_ACT for more info.                                   
        ------+----------------+---------------------------------------------------------------------------------------
           19 | BAD_CRC32      | Indicates a bad CRC32 was detected during vector load streaming. The CRC32 at the end 
              |                | of the packet is compared with the computed CRC32.                                    
        ------+----------------+---------------------------------------------------------------------------------------
           16 | BUSY           | Indicates vector load is still busy                                                   
        ------+----------------+---------------------------------------------------------------------------------------
           15 | RST            | Writing a "1" to "reset" causes a local reset to vector load logic                    
        ------+----------------+---------------------------------------------------------------------------------------
           14 | FLUSH_PIPELN   | Write a '1' at the end of the vector load stream to flush remaining data into         
              |                | vector memory                                                                         
        ------+----------------+---------------------------------------------------------------------------------------
           10 | RSP_WE         |                                                                                       
        ------+----------------+---------------------------------------------------------------------------------------
           09 | RSP            | RSP load mode destination                                                             
              |                | 0: load stream data to external vector ram                                            
              |                | 1: load stream data to RSP_MEM directly                                               
        ------+----------------+---------------------------------------------------------------------------------------
           08 | MODE_WE        |                                                                                       
        ------+----------------+---------------------------------------------------------------------------------------
        07:04 | MODE           | Stream mode                                                                           
              |                | 0: uncompressed PV channel                                                            
              |                | 1: uncompressed PV Opcode and control                                                 
              |                | 2: compressed PV channel data                                                         
              |                | 3: compressed Scan channel data                                                       
              |                | 4: DSP format A, serial LSB                                                           
              |                | 5: DSP format A, serial MSB                                                           
              |                | 6: DSP format B parallel                                                              
              |                | 7: DSP format C scan                                                                  
              |                | 8: RSP format A, serial LSB                                                           
              |                | 9: RSP format A, seial MSB                                                            
              |                | 10: RSP format B, parallel                                                            
              |                | 11: MODI format, Instrucion modification                                              
        ------+----------------+---------------------------------------------------------------------------------------
           02 | CRC32_CHK_WE   | WE [1:0]                                                                              
        ------+----------------+---------------------------------------------------------------------------------------
           01 | CRC32_CHK      | Disable CRC32 checking during vector load streaming data.                             
        ------+----------------+--------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_DSP_BIT']='''

    0x053C:    VLD_DSP_BIT - Vector Load DSP Bit Map

        This maps the parallel vector bit number into the DSP channel when loading parallel stream vectors into DSP..

        ------+--------+------------------------------------------------------------------
          Bit | Name   | Description                                                      
        ------+--------+------------------------------------------------------------------
           10 | EN_WE  |                                                                  
        ------+--------+------------------------------------------------------------------
           09 | EN     | Enable this DSP channel to store parallel vector data            
        ------+--------+------------------------------------------------------------------
           08 | BIT_WE |                                                                  
        ------+--------+------------------------------------------------------------------
        07:00 | BIT    | Select a bit from the parallel vector to map to this DSP channel 
              |        | 0-127; bit number in parallel vector word.                       
        ------+--------+------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VLD_DSP_CSR']='''

    0x0538:    VLD_DSP_CSR - Vector Load DSP configuration

        The number of serial channels to load within a pattern segment and the current channel number within that group are required prior to streaming
        data for DSP.

        ------+----------+-------------------------------------------------------------------------------------------------
          Bit | Name     | Description                                                                                     
        ------+----------+-------------------------------------------------------------------------------------------------
           31 | VBIT_CLR | Reset the EN fields in all instances of VLD_DSP_BIT register. Use before setting up a           
              |          | new map.                                                                                        
        ------+----------+-------------------------------------------------------------------------------------------------
           29 | DSPC_WE  |                                                                                                 
        ------+----------+-------------------------------------------------------------------------------------------------
        28:23 | DSPC     | Pointer to channel number in VLD_DSP_BIT, VLD_SCAN_ID, increments on access.  In scan           
              |          | mode, this value represents the offset into memory from the first stored scan channel in a scan 
              |          | vector page.                                                                                    
        ------+----------+-------------------------------------------------------------------------------------------------
           22 | VBIT_WE  |                                                                                                 
        ------+----------+-------------------------------------------------------------------------------------------------
           21 | VBIT     | This indicates if the bit cell should include VDA and VDB data                                  
              |          | 0: VDA only                                                                                     
              |          | 1: VDA and VDB                                                                                  
        ------+----------+-------------------------------------------------------------------------------------------------
           20 | CH_WE    |                                                                                                 
        ------+----------+-------------------------------------------------------------------------------------------------
        19:12 | CH       | Current serial stream number to be loaded in this pattern segment                               
              |          | 0-63,                                                                                           
              |          | This is ignored for parallel DSP load modes and scan mode.                                      
        ------+----------+-------------------------------------------------------------------------------------------------
           08 | MAX_WE   |                                                                                                 
        ------+----------+-------------------------------------------------------------------------------------------------
        07:00 | MAX      | Maximum number of serial streams or parallel width of an array in this pattern. This will       
              |          | match the value DSPG*DSPC used in DSP_CEN_CFG.when the pattern is executed.                     
              |          | 1-64                                                                                            
        ------+----------+------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_FINAL_CRC32']='''

    0x0548:    VLD_FINAL_CRC32 - Vector Load Final CRC32

        This is the final CRC32 after vector load

        ------+-------+-------------------------------------------------------
          Bit | Name  | Description                                           
        ------+-------+-------------------------------------------------------
        31:00 | CRC32 | Final CRC32 computed for the vector load data stream. 
        ------+-------+------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_PTR']='''

    0x0524:    VLD_PTR - Vector Load Address

        Vector Load address pointer. Starting and current location for vectors in ram accessed through VLD_STREAM.

        ------+-------+----------------------------------------------------
          Bit | Name  | Description                                        
        ------+-------+----------------------------------------------------
        29:00 | ADR   | Vector address in SODIMM (4x64bit word resolution) 
        ------+-------+---------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_SCAN_ID']='''

    0x0534:    VLD_SCAN_ID - Scan Vector Chain ID per DSP channel

        There is one VLD_SCAN_ID register per DSP channel..
        This register is used by the Vector Load Stream module to determine which resources are selected by the incoming load stream.  This register
        applies only to streams of Scan Vectors channel data. The incoming load stream contains a 12-bit SCANID field, which is compared to the NUM
        field below.  If a match occurs, and the enable bit is also set, then the corresponding resource is selected as applying to the stream. This is
        not the register that assigns a dut pin channel to a scan id, that is doen through DAT_SEL_CFG.
        The resources EN-abled should be consecutive starting from 0.

        ------+--------+--------------------------------------------------------------------------
          Bit | Name   | Description                                                              
        ------+--------+--------------------------------------------------------------------------
           14 | EN_WE  |                                                                          
        ------+--------+--------------------------------------------------------------------------
           13 | EN     | Signal ID enable, 1=enabled, 0=disabled (signal ID is a don't-care)      
        ------+--------+--------------------------------------------------------------------------
           12 | NUM_WE | WE [11:0]                                                                
        ------+--------+--------------------------------------------------------------------------
        11:00 | NUM    | If enabled, the signal ID remaps 1-of-4096 signals to this DSP resource. 
        ------+--------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_SCAP']='''

    0x0550:    VLD_SCAP - Vector load stream capture memory

        Stream Capture memory for pattern stream debug

        ------+-------+--------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                          
        ------+-------+--------------------------------------------------------------------------------------
        31:00 | DAT   | Write data captured from VLD_STREAM.                                                 
              |       | Memory is 2 words wide.                                                              
              |       | 0 : write data to VLD_STREAM                                                         
              |       | 1: Type 0 plus state machine                                                         
              |       | Write is suspended by any detected error and the last location records the following 
              |       | 0: current VLD_PTR                                                                   
              |       | 1: Type 1: state machine and errors                                                  
        ------+-------+-------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_SCAP_P']='''

    0x0558:    VLD_SCAP_P - Vector load stream capture memory pointer


        ------+-------+-----------------------
          Bit | Name  | Description           
        ------+-------+-----------------------
        08:00 | ADR   | Pointer fro VLD_SCAP. 
        ------+-------+----------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_SIGNAL_ID']='''

    0x0530:    VLD_SIGNAL_ID - Parallel Vector Signal ID per channel

        There is one VLD_SIGNAL_ID register per resource.
        This register is used by the Vector Load Stream module to determine which resources are selected by the incoming load stream.  This register
        applies only to streams of Parallel Vectors channel data. The incoming load stream contains a 12-bit SIGID field, which is compared to the NUM
        field below.  If a match occurs, and the enable bit is also set, then the corresponding resource is selected as applying to the stream.

        ------+--------+---------------------------------------------------------------------
          Bit | Name   | Description                                                         
        ------+--------+---------------------------------------------------------------------
           14 | EN_WE  |                                                                     
        ------+--------+---------------------------------------------------------------------
           13 | EN     | Signal ID enable, 1=enabled, 0=disabled (signal ID is a don't-care) 
        ------+--------+---------------------------------------------------------------------
           12 | NUM_WE |                                                                     
        ------+--------+---------------------------------------------------------------------
        11:00 | NUM    | If enabled, the signal ID remaps 1-of-4096 signals to this channel. 
        ------+--------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VLD_STREAM']='''

    0x0528:    VLD_STREAM - Pattern vector load stream

        This register is the Stream Target address for Parallel/Scan vector load data.
        Writes to this register must comply with the Vector load Binary Format.
        If you wish to directly read/write the DRAMs, you must use VMEM_DAT, VMEM_DAT_P, VMEM_PAGE, registers instead of this address.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        31:00 | DAT   | See VLC packet format description 
        ------+-------+----------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_CSR']='''

    0x070C:    VMC_BIST_CSR - Vector Memory Built In Self Test Control and Status


        ------+----------------+------------------------------------------------------------------------------------------------
          Bit | Name           | Description                                                                                    
        ------+----------------+------------------------------------------------------------------------------------------------
           18 | PAT_DAT_SEL_WE |                                                                                                
        ------+----------------+------------------------------------------------------------------------------------------------
        17:13 | PAT_DAT_SEL    | Choose between PAT_DAT register values 0-32 when writing the custom output BIST                
              |                | pattern data registers                                                                         
              |                | 0: Select PAT_DAT0                                                                             
              |                | 1: Select PAT_DAT1 ...                                                                         
              |                | 31: Select PAT_DAT31                                                                           
        ------+----------------+------------------------------------------------------------------------------------------------
           12 | DAT_SEL_HI_WE  |                                                                                                
        ------+----------------+------------------------------------------------------------------------------------------------
        11:10 | DAT_SEL_HI     | Write enable for bits                                                                          
              |                | Control bits - 6:5                                                                             
              |                | Bits[3:2] of Data Select. See bits[2:1] below for description                                  
        ------+----------------+------------------------------------------------------------------------------------------------
           09 | EDAT_PTR_WE    |                                                                                                
        ------+----------------+------------------------------------------------------------------------------------------------
        08:05 | EDAT_PTR       | Hydrant pointer for EDAT                                                                       
        ------+----------------+------------------------------------------------------------------------------------------------
           04 | ERR            | BIST Error Flag. This is cleared upon the start of any BIST sequence.                          
        ------+----------------+------------------------------------------------------------------------------------------------
           03 | DAT_SEL_WE     |                                                                                                
        ------+----------------+------------------------------------------------------------------------------------------------
        02:01 | DAT_SEL        | Bits[1:0] of Data Select, combined with DAT_SEL_HI:                                            
              |                | Data Select[3:0]:                                                                              
              |                | 0: Alternating Ones and Zeros - most stressful case for SSO                                    
              |                | 1: LFSR32 - random shift register for a low stress test of address uniqueness                  
              |                | 2: All zeros - used to clear the memory                                                        
              |                | 3: All ones - used to check for single bit failures in the memory                              
              |                | 4: User-specified 1024-bit pattern.  See VMC_BIST_PAT_DAT.                                     
              |                | 5: Alternating Zeros and Ones - even toggle, low SSO                                           
              |                | 6: Walking zero - across all 64 bits                                                           
              |                | 7: Walking one - across all 64 bits                                                            
              |                | 8: Bit0 Alternating Ones and Zeros - used to find read eye per bit                             
              |                | 9: Bit1 Alternating Ones and Zeros - used to find read eye per bit                             
              |                | 10: Bit2 Alternating Ones and Zeros - used to find read eye per bit                            
              |                | 11: Bit3 Alternating Ones and Zeros - used to find read eye per bit                            
              |                | 12: Bit4 Alternating Ones and Zeros - used to find read eye per bit                            
              |                | 13: Bit5 Alternating Ones and Zeros - used to find read eye per bit                            
              |                | 14: Bit6 Alternating Ones and Zeros - used to find read eye per bit                            
              |                | 15: Bit7 Alternating Ones and Zeros - used to find read eye per bit                            
        ------+----------------+------------------------------------------------------------------------------------------------
           00 | START          | Writing a one to this register will start an SDRAM BIST. This bit will auto-clear to zero      
              |                | upon completion, and can be used for polling purposes. While this bit is one, all other access 
              |                | to the SDRAM will be blocked by the BIST engine.                                               
        ------+----------------+------------------------------------------------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_DPTH']='''

    0x0710:    VMC_BIST_DPTH - Vector Memory Built In Self Test Depth


        ------+-------+---------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                 
        ------+-------+---------------------------------------------------------------------------------------------
        30:00 | DEPTH | The value of this register determines how much of the memory to run the BIST against,       
              |       | in number of bytes, starting from address zero. To test the entire memory, the value should 
              |       | be set to 0x3FFFFFFC.or 0x7FFFFFFC for 256MV                                                
              |       | All SDRAM access is 4 bytes, therefore bits[1:0] are ignored and read back 0x0.             
        ------+-------+--------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_EADR']='''

    0x0714:    VMC_BIST_EADR - Vector Memory Built In Self Test Error Address


        ------+-------+--------------------------------------------------------------------------------------------
          Bit | Name  | Description                                                                                
        ------+-------+--------------------------------------------------------------------------------------------
        30:00 | ADDR  | The address of the first error detected by the BIST engine, if any. This register is valid 
              |       | only when the error bit in VMC_BIST_CSR is set.                                            
        ------+-------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_EDAT']='''

    0x0718:    VMC_BIST_EDAT - Vector Memory Built In Self Test Error Bits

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
registry['help']['reg']['VMC_BIST_EXP_DAT']='''

    0x073C:    VMC_BIST_EXP_DAT - Expected value of first BIST failure

        Expected data corresponding to the BIST fail address is VMC_BIST_EADR.  The expected data is 512-bits wide.  The edat_ptr bits in VMC_BIST_CSR
        are used to reset the pointer to bits [31:0] of the expected data word.

        ------+-------+----------------------------------------------
          Bit | Name  | Description                                  
        ------+-------+----------------------------------------------
        31:00 | DAT   | Expected data at VMC_BIST_EADR fail location 
              |       | If VMC_BIST_CSR_EDAT_PTR is 0:               
              |       | 1st read: exp_dat[31:0]                      
              |       | 2nd read: exp_dat[63:32]                     
              |       | ...                                          
              |       | 16th read: exp_dat[511:480]                  
        ------+-------+---------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_PAT_DAT']='''

    0x0740:    VMC_BIST_PAT_DAT - BIST custom output pattern data registers

        Specify a 1024-bit pattern to output to the SODIMM during the BIST test.  Thirty-two 32-bit registers are required to specify the 1024-bit
        pattern.  Selection of the thirty-two registers is done using the PAT_DAT_SEL bits in VMC_BIST_CSR.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        31:00 | DAT   | 32-bits of user-specified 1024-bit pattern 
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_RDMSK_H']='''

    0x0734:    VMC_BIST_RDMSK_H - BIST input data mask (upper 32-bits)

        Input data mask for data read from SODIMM during BIST.  A '1' in a bit position indicates the corresponding memory data bit is masked.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        31:00 | DAT   | Upper 32-bits of BIST data read mask 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_RDMSK_L']='''

    0x0738:    VMC_BIST_RDMSK_L - BIST input data mask (lower 32-bits)

        Input data mask for data read from SODIMM during BIST.  A '1' in a bit position indicates the corresponding memory data bit is masked.

        ------+-------+--------------------------------------
          Bit | Name  | Description                          
        ------+-------+--------------------------------------
        31:00 | DAT   | Lower 32-bits of BIST data read mask 
        ------+-------+-------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_WRMSK_H']='''

    0x071C:    VMC_BIST_WRMSK_H - BIST output data mask (upper 32-bits)

        Output data mask for BIST data sent to SODIMM.  A '1' in a bit position indicates the corresponding memory data bit is masked.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        31:00 | DAT   | Upper 32-bits of BIST data write mask 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_BIST_WRMSK_L']='''

    0x072C:    VMC_BIST_WRMSK_L - BIST output data mask (lower 32-bits)

        Output data mask for BIST data sent to SODIMM.  A '1' in a bit position indicates the corresponding memory data bit is masked.

        ------+-------+---------------------------------------
          Bit | Name  | Description                           
        ------+-------+---------------------------------------
        31:00 | DAT   | Lower 32-bits of BIST data write mask 
        ------+-------+--------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_DBG_IPTR_CRC']='''

    0x0724:    VMC_DBG_IPTR_CRC - Checksum for current Address

        Checksum for the PVPG address pointer for all vectors accessed in the pattern execution, excluding keep alive patterns. Reset to all 1's at
        pattern start.
        coeff = 0x04c11db7
        ncrc  = crc;                           // start with old crc
        limit = 32;                            // input size is 32bits
        for (ii=0; ii and lt;limit; ii=ii+1) begin
        nxt = ncrc[31] ^ data[ii];          // get next bit
        polynomial = nxt ? coeff : 'd0;     // if true, invert at coeff
        ncrc = {ncrc[30:0],1'b0} ^ polynomial;  // shift left, apply polynomial
        end

        ------+-------+------------------------------------
          Bit | Name  | Description                        
        ------+-------+------------------------------------
        31:00 | DAT   | Checksum of all executed addresses 
        ------+-------+------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VMC_DBG_PCHK_CSR']='''

    0x0744:    VMC_DBG_PCHK_CSR - Debug Parity Checker Control Status

        Checksums for the Vector Data and Time Set Address from the Pattern select module to Tgen module.
        ..

        ------+--------+------------------------------------------------
          Bit | Name   | Description                                    
        ------+--------+------------------------------------------------
           14 | IERR   | Instruction cache read parity Error            
        ------+--------+------------------------------------------------
           13 | VERR   | Vector cache read parity Error                 
        ------+--------+------------------------------------------------
           12 | WERR   | Write data to PVC cache parity Error           
        ------+--------+------------------------------------------------
           11 | PI_WE  |                                                
        ------+--------+------------------------------------------------
           10 | PI     | Enable parity check for read Instruction cache 
        ------+--------+------------------------------------------------
           09 | PV_WE  |                                                
        ------+--------+------------------------------------------------
           08 | PV     | Enable parity check for read vector data cache 
        ------+--------+------------------------------------------------
           07 | PW_WE  |                                                
        ------+--------+------------------------------------------------
           06 | PW     | Enable parity check for cache write data       
        ------+--------+------------------------------------------------
           05 | PTR_WE |                                                
        ------+--------+------------------------------------------------
        04:00 | PTR    | Pointer into VMC_DBG_PCHK_RSLT                 
        ------+--------+------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VMC_DBG_PCHK_RSLT']='''

    0x0748:    VMC_DBG_PCHK_RSLT - debug Parity Checker Results

        Results from the debugparity checker. The cache write data is held on first fail, plus address and other information..
        ..

        ------+-------+---------------------------------------------
          Bit | Name  | Description                                 
        ------+-------+---------------------------------------------
        31:00 | DAT   | PVC write data 511:0                        
              |       | 0: D 31:0                                   
              |       | 1: D 63:32                                  
              |       | 15: D 511:480                               
              |       | PVC read cache Instruction                  
              |       | 16: I 31:0                                  
              |       | 17: I 63:32                                 
              |       | 18: [7:0] Instruction check fail bits       
              |       | 19: cache read address for instruction fail 
              |       | PVC read cache Vector data                  
              |       | 20: VDA 31:0                                
              |       | 21: VDA 63:32                               
              |       | 22: VDB 31:0                                
              |       | 23: VDB 63:32                               
              |       | 24: VDC 31:0                                
              |       | 25: VDC 63:32                               
              |       | 26: [7:0] Instruction check fail bits       
              |       | 27: cache read address for instruction fail 
              |       | PVC Cache Write Parity Errors               
              |       | 28: E [31:0]                                
              |       | 28: E [63:32]                               
              |       | 28: Adr [11:0] cache failing write address  
        ------+-------+--------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_DBG_VD_CRC']='''

    0x0728:    VMC_DBG_VD_CRC - Checksum for Pattern Data

        Checksums for the Vector Data and Time Set Address from the Pattern select module to Tgen module.
        ..

        ------+-------+-----------------------------------------------------------------------------
          Bit | Name  | Description                                                                 
        ------+-------+-----------------------------------------------------------------------------
        31:00 | DAT   | Checksum based on ADR                                                       
              |       | 0: VDA 31:0                                                                 
              |       | 1: VDA 63:32                                                                
              |       | 2: VDB 31:0                                                                 
              |       | 3: VDB 63:32                                                                
              |       | 4: VDC 31:0                                                                 
              |       | 5: VDC 63:32                                                                
              |       | 6: TSA 23:0, Local Timeset address 6bits x4 groups with channels 7:0 in lsb 
              |       | 7: TSA 47:24, for channels 39:32 in lsb                                     
        ------+-------+----------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_DBG_VD_CRC_P']='''

    0x0730:    VMC_DBG_VD_CRC_P - Pointer for pattern checksum

        Pointer register for VMC_DBG_VD_CRC.

        ------+-------+-------------------------------------
          Bit | Name  | Description                         
        ------+-------+-------------------------------------
        02:00 | ADR   | Pointer into 1 of 8 checksum values 
        ------+-------+------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_GSF_CSR']='''

    0x0704:    VMC_GSF_CSR - Control the delay of Global SF

        Manipulates the SF receive path for match loop alignment..

        ------+---------+----------------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                        
        ------+---------+----------------------------------------------------------------------------------------------------
           16 | PINGED  | Received a global fail signal after Ping was set.                                                  
        ------+---------+----------------------------------------------------------------------------------------------------
           15 | PING    | Generate a Fail signal, clear the RTD value, stop RTD on receipt of global SF input                
        ------+---------+----------------------------------------------------------------------------------------------------
        14:08 | RTD     | Round trip delay of global SF, 5ns lsb This should return 42 for correct operation.                
        ------+---------+----------------------------------------------------------------------------------------------------
           06 | LPBK_WE |                                                                                                    
        ------+---------+----------------------------------------------------------------------------------------------------
           05 | LPBK    | Local loopback of the SF signal. No other segments participating, fail is  not sent to the segment 
              |         | bus/cpi                                                                                            
        ------+---------+----------------------------------------------------------------------------------------------------
           04 | DLY_WE  |                                                                                                    
        ------+---------+----------------------------------------------------------------------------------------------------
        03:00 | DLY     | Delay in received SF before presenting the SF to the sticky global fail flag SEQF at M105p0        
        ------+---------+---------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_PI_FRC']='''

    0x0720:    VMC_PI_FRC - Debug Phaser Shift Control

        Phaser In phase shift control register. Used for diagnostics only. To change a phaser value execute the following thre steps, repeating 2-4 as
        required.
        1: write FRC
        2: write INDX
        3: write WDAT
        4: write WEN

        ------+---------+--------------------------------------------------------------------------------------------
          Bit | Name    | Description                                                                                
        ------+---------+--------------------------------------------------------------------------------------------
           31 | FRC_WE  |                                                                                            
        ------+---------+--------------------------------------------------------------------------------------------
           30 | FRC     | Phaser In force mode enable. Allows this register to control Phaser In modules in the      
              |         | SODIMM interface.                                                                          
        ------+---------+--------------------------------------------------------------------------------------------
           28 | INDX_WE | WE [27:24]                                                                                 
        ------+---------+--------------------------------------------------------------------------------------------
        27:24 | INDX    | Phaser In index select to choose which Phaser to control:                                  
              |         | 3: Byte[0]                                                                                 
              |         | 2: Byte[1]                                                                                 
              |         | 1: Byte[2]                                                                                 
              |         | 0: Byte[3]                                                                                 
              |         | 11: Byte[4]                                                                                
              |         | 10: Byte[5]                                                                                
              |         | 9: Byte[6]                                                                                 
              |         | 8: Byte[7]                                                                                 
              |         | 4-7,12-15: Unused                                                                          
        ------+---------+--------------------------------------------------------------------------------------------
        17:12 | RDAT    | Phaser In delay read back.                                                                 
        ------+---------+--------------------------------------------------------------------------------------------
           10 | WDAT_WE | WE [9:4]                                                                                   
        ------+---------+--------------------------------------------------------------------------------------------
        09:04 | WDAT    | Phaser In delay selection. The span of this register is one UI of the SODIMM data period   
              |         | (i.e. one period of 1600MHz)                                                               
        ------+---------+--------------------------------------------------------------------------------------------
           03 | WREN_WE |                                                                                            
        ------+---------+--------------------------------------------------------------------------------------------
           02 | WREN    | Phaser In write enable. WDAT should be stable before, during and just after asserting this 
              |         | bit                                                                                        
        ------+---------+--------------------------------------------------------------------------------------------
           01 | RDEN_WE |                                                                                            
        ------+---------+--------------------------------------------------------------------------------------------
           00 | RDEN    | Phaser In read enable. Recommend to leave this at a logic high at all times                
        ------+---------+-------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_PRIME_DBG']='''

    0x0708:    VMC_PRIME_DBG - Control the Pattern Prime actions

        Manipulates the Prime state machine for debug purposes.

        ------+-------------+---------------------------------------------------------------------------------------------------
          Bit | Name        | Description                                                                                       
        ------+-------------+---------------------------------------------------------------------------------------------------
        28:26 | PVG_FRM_ST  | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
        25:23 | PVG_LOP_ST  | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
        22:20 | PVG_RPT_ST  | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
        19:17 | PVG_PVC_ST  | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
        16:12 | VLD_PRM_ST  | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
        11:08 | PVPG_PRM_ST | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
        07:04 | VMC_ARB_ST  | None                                                                                              
        ------+-------------+---------------------------------------------------------------------------------------------------
           03 | NO_DSP_WE   |                                                                                                   
        ------+-------------+---------------------------------------------------------------------------------------------------
           02 | NO_DSP      | Inhibit DSP cache prime action, cache 0 and 1 remain in same state as previous prime function, or 
              |             | may be written directly                                                                           
        ------+-------------+---------------------------------------------------------------------------------------------------
           01 | NO_START_WE |                                                                                                   
        ------+-------------+---------------------------------------------------------------------------------------------------
           00 | NO_START    | Inhibit start address cache prime action, cache 0 and 1 remain in same state as previous prime    
              |             | function, or may be written directly                                                              
        ------+-------------+--------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMC_REF_CSR']='''

    0x0700:    VMC_REF_CSR - Control of the Refresh interval

        Manipulates the DDR3 SODIMM refresh request circuitry. This is for characterization only.

        ------+-----------------+--------------------------------------------------------------------------------------------------------
          Bit | Name            | Description                                                                                            
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           30 | MAX_CNT_REACHED | Error in refresh logic, Pending requests increment to max and the priority of REFRESH                  
              |                 | increased to maintain correct refresh operation. This may result in incorrect pattern execution, while 
              |                 | preserving the integrity of the SODIMM contents.                                                       
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           29 | REF_MAX_CNT_WE  |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
        28:21 | REF_MAX_CNT     | The number of delayed refresh cycles allowed to  accumulate.  When REF_MAX_CNT delayed                 
              |                 | refresh cycles is reached, refresh requests will have priority over all other memory request sources   
              |                 | until the number of delayed refresh cycles outstanding is reduced to zero.                             
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           20 | PHASE_WE        |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
        19:08 | PHASE           | If MODE==1 this value is loaded into the timer on Pattern_start                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           04 | TIMER_WE        |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
        03:02 | TIMER           | 1: refresh interval timer is standard 1400 @ clock200                                                  
              |                 | 2: refresh interval time is 2x ( may cause loss of data)                                               
              |                 | 3: refresh interval timer is 1/2x ( increase collisions and bandwidth requirement)                     
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           01 | MODE_WE         |                                                                                                        
        ------+-----------------+--------------------------------------------------------------------------------------------------------
           00 | MODE            | 0: normal   1: execute refresh and reload timer at Pattern_start                                       
        ------+-----------------+-------------------------------------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMEM_DAT']='''

    0x055C:    VMEM_DAT - SODIMM Vector memory

        The main vector memory. Before reading or writing data VMEM_DAT_P MUST be written to fetch the data block from the memory into the VLC cache.
        Failure to write the pointer before using this register will result in a bus timeout, due to flow control waiting for a valid cache indicator..
        AFTCH will auto fetch as the pointer is incremented and AFLSH will flush the newly written data into the memory. When the write is concluded a
        manual VLC_CSR.FLUSH is required to flush the last block into memory. A VLC cache block is 64 vectors, or 512x 32bit words.

        ------+-------+--------------
          Bit | Name  | Description  
        ------+-------+--------------
        31:00 | DAT   | Memory data  
        ------+-------+-------------- 
'''

#################################################################################
registry['help']['reg']['VMEM_DAT_P']='''

    0x0560:    VMEM_DAT_P - SODIMM Vector memory pointer

        Pointer to raw memory access to VMEM. Writing to this pointer generates a memory fetch into the VLC cache blocks, if AFTCH is true in VLC_CSR.
        This pointer MUST be written before accessing the memory using VMEM_DAT to avoid a bus timeout.

        ------+-------+---------------------------------------------------------------------
          Bit | Name  | Description                                                         
        ------+-------+---------------------------------------------------------------------
        31:00 | ADR   | VMEM address to SODIMM                                              
              |       | 16 GB maximum, for access to more this amount VMEM_PAGE is required 
        ------+-------+--------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VMEM_PAGE']='''

    0x0564:    VMEM_PAGE - SODIMM Vector memory page

        Pointer to raw memory access to VMEM.

        ------+-------+------------------------------------------------------
          Bit | Name  | Description                                          
        ------+-------+------------------------------------------------------
        02:00 | ADR   | VMEM address SODIMM BYTE Count/16GB                  
              |       | Divides the SODIMM into 8 x 16GB pages               
              |       | Increments when VMEM_DAT_P rolls over maximum value. 
        ------+-------+------------------------------------------------------ 
'''

#################################################################################
registry['help']['reg']['VTERM']='''

    0x0198:    VTERM - Drive termination level

        This register specifies the Driver VTT Termination Voltage level. The DAC offset setting can be used to shift the voltage range up and down.
        This register cannot be read back inverted.

        ------+-------+--------------------------------------------
          Bit | Name  | Description                                
        ------+-------+--------------------------------------------
        15:00 | VAL   | Drive Termination Voltage reference value. 
              |       | FFFFh = -1.1V nominal                      
              |       | 0000h = 6.4V nominal                       
        ------+-------+-------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VTERM_COR']='''

    0x0E28:    VTERM_COR - Drive Termination Voltage Corrected

        This register reads back the Drive Termination Voltage Corrected level (after applying lookup table ) as applied to the hardware.  It reflects
        the actual state of the hardware. To support Spear first silicon the VAL data is inverted when transmitted to the PE.VTERM register
        The MSB of this register will indicate if the user value is realized by the hardware.

        ------+---------+--------------------------------------------------------------------------
          Bit | Name    | Description                                                              
        ------+---------+--------------------------------------------------------------------------
           31 | DAC_ERR | This bit indicates the DAC cal cannot find the optimal DAC               
              |         | source selection                                                         
        ------+---------+--------------------------------------------------------------------------
        15:00 | VAL     | Drive Termination Voltage corrected value. Bits have index of            
              |         | Control bits - 15:10                                                     
              |         | matching current source, bits[9:0] have DAC_cal as per LVL_CAL equation. 
              |         | 0x0000 = -1.4V, 0xffff = +6.0V                                           
        ------+---------+-------------------------------------------------------------------------- 
'''

#################################################################################
registry['help']['reg']['VTERM_REF']='''

    0x0E08:    VTERM_REF - Drive Termination Voltage reference

        This register specifies the user Driver Termination level.  In order to establish the desired drive termination voltage at the DUT pin, the
        reference level provided by this register is calibrated using data provided via the LVL_CAL coefficients. The result from the calibration
        process is then converted by the PE 16-bit DAC to the voltage presented at the PE's VTERM input.
        In the case of DUT Output pins, user VTERM value is used by the hardware.
        See VTERM_COR register for the corrected value realized by the hardware.

        ------+-------+-----------------------------------
          Bit | Name  | Description                       
        ------+-------+-----------------------------------
        15:00 | VAL   | Drive Termination reference value 
              |       | 0x0000 = -1.4V, 0xffff = +6.0V    
        ------+-------+----------------------------------- 
'''
#################################################################################
registry['help']['regs']='''
Name                 |  Address | Description                                                                      
---------------------+ ---------+----------------------------------------------------------------------------------
ADCBUS_SEL           |  0x0018  | Channel selection control for ADC_MH and ADC_ML bus.                             
ADCBUS_XCTRL         |  0x0014  | ADC Bus Cross Connect Control                                                    
ADC_CAL_MODE         |  0x0d50  | ADC calibration mode select                                                      
ADC_MEAS             |  0x0d10  | ADC Raw Measure RAM                                                              
ADC_MEAS_P           |  0x0d14  | ADC Raw Measure RAM Index                                                        
ADC_MEAS_STIME       |  0x0d1c  | ADC Measure Settling Time                                                        
ANA_MISC             |  0x01bc  | Miscellaneous Analog Control Bits                                                
CALBUS_FRC           |  0x0010  | Cal Bus Force control                                                            
CAP_VERN             |  0x0024  | Vernier Offset for Capture waveform                                              
CGEN_ARM_ADR         |  0x1014  | Capture ARM Address                                                              
CGEN_CSR             |  0x1000  | Capture Data Generation Control/Status                                           
CGEN_CYC_CNT         |  0x1004  | Capture Cycle Count                                                              
CGEN_INPUT_FILT_CSR  |  0x1010  | Capture Input Filter CSR                                                         
CGEN_LEN             |  0x100c  | Capture Length                                                                   
CGEN_TRIG_CNT        |  0x1008  | Capture Trigger Count Value                                                      
CHAN_BUS             |  0x01a4  | Per channel control for ADC_MH, ADC_ML and ADC_FH  analog cal                    
CLC_CSR              |  0x1020  | Capture Load Control/Status Register                                             
CLC_DAT              |  0x1024  | Capture Load Cache Data                                                          
CLC_DAT_P            |  0x1028  | Capture Load Pointer                                                             
CLC_MAP              |  0x102c  | Capture Load data Map                                                            
CLC_MAP_P            |  0x1030  | Capture Load data Map pointer                                                    
CLC_PSERIAL          |  0x1034  | Capture Load Post capture Serial data mode                                       
CMPH                 |  0x019c  | Comparator High threshold level, 16 bit                                          
CMPH_TH_COR          |  0x0e2c  | Compare High Threshold Voltage                                                   
CMPH_TH_REF          |  0x0e0c  | Compare High Threshold Voltage                                                   
CMPL                 |  0x01a0  | Comparator low threshold level, 16 bit                                           
CMPL_TH_COR          |  0x0e30  | Compare Low Threshold Voltage                                                    
CMPL_TH_REF          |  0x0e10  | Compare Low Threshold Voltage                                                    
CMP_CFG              |  0x01a8  | Comparator configuration and control                                             
CMP_DIAG             |  0x01ac  | Comparator diagnostic control                                                    
CM_BIST_CSR          |  0x1038  | Capture Memory Built In Self Test Control and Status                             
CM_BIST_DPTH         |  0x103c  | Capture Memory Built In Self Test Depth                                          
CM_BIST_EADR         |  0x1040  | Capture Memory Built In Self Test Error Address                                  
CM_BIST_EDAT         |  0x1044  | Capture Memory Built In Self Test Error Bits                                     
CM_ERR               |  0x1048  | Capture Memory Error Register                                                    
CSC_CSR              |  0x101c  | Capture Store Control/Status Register                                            
CSC_PTR              |  0x1018  | Capture Store Pointer                                                            
DAC_CTRL             |  0x01b8  | DAC configuration setting register                                               
DAC_PWRCTL           |  0x0104  | DAC Power control setting register                                               
DAT_SEL_CFG          |  0x0508  | Data Source Selection                                                            
DCMP_CSR             |  0x05e0  | Control and status bits for decompression                                        
DCMP_DAT             |  0x05e4  | Compressed Pattern Data Port                                                     
DDSCSR               |  0x0300  | DDS CSR                                                                          
DDSDAT0              |  0x0308  | DDS Data0                                                                        
DDSDAT1              |  0x030c  | DDS Data1                                                                        
DDSINST              |  0x0304  | DDS INST                                                                         
DEV_ID               |  0x000c  | Manufacturers Device Identification                                              
DEV_REV              |  0x00fc  | Device Revision                                                                  
DIAG                 |  0x00f8  | Diagnostic data                                                                  
DMA_CPUL             |  0x0024  | Current DMA Cpu address (lower).                                                 
DMA_CPUU             |  0x0028  | Current DMA Cpu address (upper)                                                  
DMA_CSR              |  0x0020  | None                                                                             
DMUX0                |  0x0028  | Digital mux output 0                                                             
DMUX1                |  0x002c  | Digital mux output 1                                                             
DRH_COR              |  0x0e20  | Drive High Voltage Corrected value                                               
DRH_REF              |  0x0e00  | Drive High Voltage reference value                                               
DRL_COR              |  0x0e24  | Drive Low Voltage Corrected value                                                
DRL_REF              |  0x0e04  | Drive Low Voltage reference value                                                
DRVH                 |  0x0190  | Drive high voltage Level, 16 bit                                                 
DRVL                 |  0x0194  | Drive low voltage level, 16 bit                                                  
DRVR_MODE            |  0x0e48  | Driver HV/HS and Slew Mode                                                       
DRVR_PWRCTL          |  0x0e4c  | Driver Mode Spear PWR Control table                                              
DRV_ROUT             |  0x018c  | Adjust Driver output impedance                                                   
DRV_TGMSK            |  0x0128  | Mask memory for TGDRV marker                                                     
DSPSOT_LEN           |  0x0410  | SDRAM DSP Segment order table length                                             
DSPSOT_PTR           |  0x040c  | SDRAM DSP Segment order table start address                                      
DSP_CEN_CFG          |  0x0510  | DSP central configuration                                                        
DSP_CHN_CFG          |  0x0514  | DSP channel configuration                                                        
DSP_IPTR             |  0x0498  | DSP current vector address                                                       
DSP_ISEG             |  0x049c  | DSP current segment                                                              
DSP_MEM              |  0x0580  | DSP vector memory                                                                
DSP_MEM_P            |  0x0584  | DSP vector memory pointer                                                        
DSP_SOC              |  0x0590  | DSP Segment order cache                                                          
DSP_SOC_P            |  0x0594  | DSP Segment order cache pointer                                                  
DSP_STPC             |  0x04a0  | DSP Test Counter                                                                 
DSQ_BASE             |  0x0038  | None                                                                             
DSQ_CTL              |  0x0030  | Control and Sequencer debug info                                                 
DSQ_MCTR             |  0x003c  | Count of 64bit words sent to measure Fifo.                                       
DSQ_MEM              |  0x0048  | Data sequencer instruction memory is 1Meg deep (minimum)                         
DSQ_MEM_P            |  0x004c  | None                                                                             
DSQ_MFIFO            |  0x0040  | None                                                                             
DSQ_MFIFO_P          |  0x0044  | None                                                                             
DSQ_STAT             |  0x0034  | Status and Error flags                                                           
DUT_CONNECT          |  0x0d68  | PE DCL/PMU  connection to DUT                                                    
EVDSQ                |  0x00d0  | Data Sequencer Flag map                                                          
EVGEN                |  0x00d8  | Event Generator                                                                  
EVMAP                |  0x00d4  | Segment Event to Link Map                                                        
EVRDBG               |  0x00e4  | Remote Event Debug                                                               
EVRGEN               |  0x00e0  | Remote Event Generator                                                           
EVTRG_DLY            |  0x00dc  | Event Alignment Delay                                                            
EXTPLL_CSR           |  0x031c  | PLL Control and Status                                                           
EXT_TREF_CSR         |  0x0320  | Instrument TREF Control and Status                                               
FCC_CSR              |  0x0464  | FCC Control Register                                                             
FCC_IFC              |  0x046c  | Ignore Fail Cycle Count                                                          
FCC_SOC              |  0x0468  | Stop on Count value                                                              
FCC_TRC              |  0x0470  | Trigger Cycle Count                                                              
FCC_TSTCA            |  0x0474  | Test Cycle Counter A                                                             
FCC_TSTCB            |  0x0478  | Test Cycle Counter B                                                             
FEATURE              |  0x0108  | Optional Feature present                                                         
FI                   |  0x017c  | PMU force Current level, 16 bit                                                  
FPGA_DIAG            |  0x00f8  | FieldNames: B0, B1, B2, B3                                                       
FPGA_REV             |  0x00fc  | FPGA Revision                                                                    
FV                   |  0x0178  | PMU force voltage level, 16 bit                                                  
GFC_FAIL_CNT         |  0x048c  | Global Pin Fail Counter                                                          
GLBL_CTRL            |  0x0004  | Top Control Register                                                             
GLBL_STAT            |  0x0000  | Top Status Register                                                              
GPIO                 |  0x007c  | General Purpose IOs                                                              
GWID_DAT             |  0x05f0  | Data for Parallel GWID table                                                     
GWID_P               |  0x05ec  | Pointer to GWID table                                                            
GWID_SCAN_DAT        |  0x05f4  | Data for Scan GWID table                                                         
HIST_ARM_CTR         |  0x0788  | History Ram ARM counter                                                          
HIST_CHI_CLO         |  0x07a0  | History Ram high and low comparator state                                        
HIST_CHI_CLO_P       |  0x079c  | History Ram high and low comparator pointer                                      
HIST_CSR             |  0x0780  | Control of History Ram                                                           
HIST_DSPGCNT         |  0x07c8  | History Ram DSPG current Counter                                                 
HIST_DSPGCNT_P       |  0x07c4  | History Ram DSPG Counter Pointer                                                 
HIST_DSPG_RSPG_ADR   |  0x07c0  | History Ram DSPG and RSPG current address                                        
HIST_DSPG_RSPG_ADR_P |  0x07bc  | History Ram DSPG and RSPG address pointer                                        
HIST_FAILDAT         |  0x0798  | History Ram Fail data                                                            
HIST_FAILDAT_P       |  0x0794  | History Ram Fail data pointer                                                    
HIST_FAILS           |  0x07d0  | History Ram Fail flags state and fail count enable                               
HIST_FAILS_P         |  0x07cc  | History Ram Fail flags state and fail count enable pointer                       
HIST_MSPGADR         |  0x07b8  | History Ram MSPG current address                                                 
HIST_MSPGADR_P       |  0x07b4  | History Ram MSPG address pointer                                                 
HIST_PATDAT          |  0x0790  | History Ram Final pattern data                                                   
HIST_PATDAT_P        |  0x078c  | History Ram Pattern data pointer                                                 
HIST_PVPGADR         |  0x07a8  | History Ram PVPG address  and DC state                                           
HIST_PVPGADR_P       |  0x07a4  | History Ram PVPG address and DC state pointer                                    
HIST_TCI_MSP         |  0x07d8  | History Ram TCI  and  MSP enable  states                                         
HIST_TCI_MSP_P       |  0x07d4  | History Ram TCI  and  MSP enable  pointer                                        
HIST_TSADR           |  0x07e0  | History Ram Time Set Address                                                     
HIST_TSADR_P         |  0x07dc  | History Ram TSA  pointer                                                         
HIST_TSTC            |  0x07b0  | History Ram Test cycle counter                                                   
HIST_TSTC_P          |  0x07ac  | History Ram Test cycle counter pointer                                           
HIST_WADR            |  0x0784  | Current Write Address of History Ram                                             
HS_MODE              |  0x0e34  | High Speed Mode Level calibration                                                
I2C_CSR              |  0x0070  | I2C Config, Control, and Status                                                  
I2C_RD               |  0x0078  | I2C Read                                                                         
I2C_WR               |  0x0074  | I2C Write                                                                        
IOE_TGMSK            |  0x012c  | Mask memory for the TGIOE marker                                                 
ITRG_CSR             |  0x1fd8  | Input triggers control hydrant                                                   
ITRG_CSR_P           |  0x1fdc  | Input trigger pointer                                                            
JTAG_CSR             |  0x0060  | Jtag Config, Control, and Status                                                 
JTAG_RD0             |  0x0068  | JTAG read shifted in data (port 0)                                               
JTAG_RD1             |  0x006c  | JTAG read shifted in data (port 1)                                               
JTAG_WR              |  0x0064  | JTAG write                                                                       
KAPVEC_LEN           |  0x0430  | SDRAM KAP pattern length                                                         
KAPVEC_PTR           |  0x042c  | SDRAM KAP pattern start address                                                  
KAP_IPTR             |  0x04b4  | KAP current vector address                                                       
KAP_MEM              |  0x0578  | KAP vector memory                                                                
KAP_MEM_P            |  0x057c  | KAP vector memory pointer                                                        
LFSR                 |  0x00f4  | Diagnostic LFSR                                                                  
LST_XFER             |  0x00ec  | Last Host Transaction                                                            
LVL_CAL              |  0x0e18  | Levels Calibration Ram                                                           
LVL_CAL_P            |  0x0e1c  | Levels Calibration Pointer                                                       
LVL_CAL_SS           |  0x0e50  | Levels Calibration Ram (Super Speed                                              
LVL_CAL_SS_P         |  0x0e54  | Levels Calibration Pointer                                                       
LVL_STATUS           |  0x0d58  | ADC/DAC/PE Busy status                                                           
MOON_REF50_CNT       |  0x05b0  | REF50 Moon Count                                                                 
MSPVEC_LEN           |  0x0428  | SDRAM MSP pattern length                                                         
MSPVEC_PTR           |  0x0424  | SDRAM MSP pattern start address                                                  
MSP_CHN_CFG          |  0x0520  | MSP channel configuration                                                        
MSP_FRAME            |  0x04c0  | MSP Subroutine Frame Length                                                      
MSP_IPTR             |  0x04b0  | MSP current vector address                                                       
MSP_MEM              |  0x0570  | MSP vector memory                                                                
MSP_MEM_P            |  0x0574  | MSP vector memory pointer                                                        
MSP_STAT             |  0x04bc  | MSP Pattern Flag Status                                                          
MSYNC_DLY            |  0x05c4  | Moon Delay of lclMsync                                                           
PAT_RST              |  0x0104  | Local Reset control                                                              
PAT_SEL              |  0x0500  | Pattern Select Ram                                                               
PAT_SEL_CFG          |  0x05d8  | Pattern Select Control                                                           
PAT_SEL_P            |  0x0504  | Pattern Select Ram pointer                                                       
PAT_START_CLK_CNT    |  0x05c8  | Clk Count from Moon to pattern start                                             
PAT_START_CSR        |  0x05bc  | Pattern Start Control                                                            
PAT_START_INST_T0    |  0x05c0  | Instrument Coarse Offset                                                         
PAT_START_MOON_CNT   |  0x05b8  | Pattern start moon count status                                                  
PAT_START_PM         |  0x05b4  | Pre Moon delay register for Pattern start                                        
PAT_TRG_DLY          |  0x04cc  | Pattern Trigger Delay alignment                                                  
PE_C2_INVERT         |  0x08d8  | PE clk200 Invert Enable                                                          
PE_C2_RSLT           |  0x08d4  | PE Channel Group result                                                          
PE_C2_TRAIN_CSR      |  0x08d0  | PE  Channel Group Training                                                       
PE_LPBK_PHASE        |  0x08e4  | PE transmit loop back phase                                                      
PE_LPBK_RSLT         |  0x08dc  | PE transmit loop back delay                                                      
PE_RX_BIT_SHIFT      |  0x08cc  | PE RX UI Bit shift value                                                         
PE_RX_PHASE          |  0x08c8  | PE RX calculated phase value                                                     
PE_RX_PHASE_MEAS     |  0x08c4  | PE RX phase measure results                                                      
PE_RX_RB             |  0x0888  | PE Receive Read Back Data                                                        
PE_RX_SWP_LTCH_L     |  0x08bc  | PE RX Sweep Latch lower bits                                                     
PE_RX_SWP_LTCH_U     |  0x08c0  | PE RX Sweep Latch upper bits                                                     
PE_RX_SWP_VAL_L      |  0x08b4  | PE RX Sweep Value lower bits                                                     
PE_RX_SWP_VAL_U      |  0x08b8  | PE RX Sweep Value upper bits                                                     
PE_RX_TRAIN_CSR      |  0x08b0  | PE RX Training Control and                                                       
PE_TRAIN_EN          |  0x088c  | PE Training Compare Enable                                                       
PE_TX_BIT_SHIFT      |  0x08ac  | PE TX UI Bit shift value                                                         
PE_TX_FRC            |  0x0880  | PE Transmit Force Data                                                           
PE_TX_FRC_MODE       |  0x0884  | PE Transmit Force Data Mode                                                      
PE_TX_PHASE          |  0x08a8  | PE TX calculated phase value                                                     
PE_TX_PHASE_MEAS     |  0x08a4  | PE TX phase measure results                                                      
PE_TX_SWP_LTCH_L     |  0x089c  | PE TX Sweep Latch lower bits                                                     
PE_TX_SWP_LTCH_U     |  0x08a0  | PE TX Sweep Latch upper bits                                                     
PE_TX_SWP_VAL_L      |  0x0894  | PE TX Sweep Value lower bits                                                     
PE_TX_SWP_VAL_U      |  0x0898  | PE TX Sweep Value upper bits                                                     
PE_TX_TRAIN_CSR      |  0x0890  | PE TX Training Control and                                                       
PFC_DEAD_DUT         |  0x0488  | MSPG Dead Dut                                                                    
PFC_FAIL             |  0x047c  | Pin Fail                                                                         
PFC_FAIL_CNTA        |  0x0480  | Pin Fail Counter A                                                               
PFC_FAIL_CNTB        |  0x0484  | Pin Fail Counter B                                                               
PMU_ADC              |  0x0d04  | PMU ADC readback                                                                 
PMU_ADC_CAL          |  0x0d08  | PMU ADC Calibration value                                                        
PMU_ADC_CAL_P        |  0x0d0c  | PMU ADC Calibration pointer                                                      
PMU_ADC_CSR          |  0x0d00  | PMU ADC control                                                                  
PMU_CAL              |  0x0d34  | PMU Levels Calibration co-efficient Ram                                          
PMU_CAL_P            |  0x0d38  | PMU Levels Calibration co-efficient Ram Pointer                                  
PMU_CFG              |  0x016c  | PMU Configuration and Control                                                    
PMU_CFGN             |  0x0d54  | PMU Configuration                                                                
PMU_FI_COR           |  0x0d40  | PMU Force Current Corrected value                                                
PMU_FI_REF           |  0x0d24  | PMU Force Current reference value                                                
PMU_FI_VCH           |  0x0180  | PMU Voltage Clamp high and low levels, 7 bit plus disable.                       
PMU_FI_VCL           |  0x0184  | PMU Voltage Clamp high and low levels, 7 bit plus disable.                       
PMU_FV_COR           |  0x0d3c  | PMU Force Voltage Corrected value                                                
PMU_FV_ICLMP         |  0x0188  | PMU Current Clamp Level, 8 bit plus disable                                      
PMU_FV_REF           |  0x0d20  | PMU Force Voltage reference value                                                
PMU_IC_COR           |  0x0d4c  | PMU  Current Clamp Corrected value                                               
PMU_IRNG             |  0x0170  | PMU Current Range and Compensation Control                                       
PMU_TERM             |  0x0174  | PMU  load resistor control                                                       
PMU_VCH_COR          |  0x0d44  | PMU  Voltage Clamp High Corrected value                                          
PMU_VCH_REF          |  0x0d28  | PMU FI mode Voltage Clamp High reference value                                   
PMU_VCL_COR          |  0x0d48  | PMU  Voltage Clamp LOW Corrected value                                           
PMU_VCL_REF          |  0x0d2c  | PMU FI mode Voltage Clamp Low reference value                                    
PSR_MODE_STB         |  0x0d6c  | Timing generator strobe mode                                                     
PVPC_MEM             |  0x05a8  | PVPC cache memory                                                                
PVPC_MEM_P           |  0x05ac  | PVPC cache memory pointer                                                        
PVP_IPTR             |  0x0490  | Sequencer Current Instruction Pointer                                            
PVP_ISEG             |  0x0494  | Sequencer Current Segment Pointer                                                
PVSOT_LEN            |  0x0408  | SDRAM PVG Segment order table length                                             
PVSOT_PTR            |  0x0404  | SDRAM PVG Segment order table start address                                      
PV_SOC               |  0x0588  | PVG Segment order cache                                                          
PV_SOC_P             |  0x058c  | PVG Segment order cache pointer                                                  
PWRCTL               |  0x0100  | Per channel power control                                                        
RESUME_CSR           |  0x05cc  | Resume Event control                                                             
RES_LATENCY_CNT      |  0x05d0  | Resume Event latency Control                                                     
RES_LATENCY_MEAS     |  0x05d4  | Resume Event latency Measure                                                     
RLOAD_CAL            |  0x0e3c  | Rload calibration values                                                         
RLOAD_CAL_P          |  0x0e38  | Rload calibration table pointer                                                  
RLOAD_VAL            |  0x0e44  | Rload resistance selection                                                       
RLYCTRL0             |  0x0310  | Relay Control word 0                                                             
RLYCTRL1             |  0x0314  | Relay Control word 1                                                             
RLYCTRL_RB           |  0x0318  | Relay Control word readback                                                      
ROUT_CAL             |  0x0e40  | Rout calibration values                                                          
ROUT_CAL_SS          |  0x0e58  | Rout calibration values                                                          
RPTI_MEM             |  0x05a0  | RPTI lookup table                                                                
RPTI_MEM_P           |  0x05a4  | RPTI lookup table pointer                                                        
RSP_CEN_CFG          |  0x0518  | RSP central configuration                                                        
RSP_CHN_CFG          |  0x051c  | RSP channel configuration                                                        
RSP_IPTR             |  0x04a4  | RSP current vector address                                                       
RSP_MEM              |  0x0568  | RSP vector memory                                                                
RSP_MEM_P            |  0x056c  | RSP vector memory pointer                                                        
RSP_SOC              |  0x0598  | RSP Segment order cache                                                          
RSP_STPC             |  0x04ac  | RSP Test Counter                                                                 
RSRC                 |  0x00f0  | Resource register                                                                
RSRC_MSK             |  0x00f0  | Resource Mask hydrant                                                            
RSRC_MSK_P           |  0x00f4  | Resource Mask Hydrant pointer                                                    
SBSLV_REV            |  0x1ffc  | Seg Bus Slave Revision number                                                    
SBUS_CTL             |  0x0010  | SegBus Interface: ResourceSize, Timeout value, LinkCal.                          
SBUS_LFSR            |  0x00e8  | Segbus LFSR test register                                                        
SBUS_LFSRU           |  0x00ec  | Segbus LFSR upper test register                                                  
SBUS_STAT            |  0x0014  | SegBus Interface Information, Speed readback                                     
SEG_DIAG             |  0x0000  | FieldNames: B0, B1, B2, B3                                                       
SEG_LFSR             |  0x0018  | Segment Linear Feedback Shift Register                                           
SEG_LFSRU            |  0x001c  | Segment LFSR Upper (logically mapped to SEG_LFSR)                                
SEG_STATL            |  0x0008  | Segment Status (lower 32-bits)                                                   
SEG_STATU            |  0x000c  | Segment Status (upper 32-bits)                                                   
SEQ_GOTO_PTR         |  0x0444  | Jump Target Cache Goto Pointer                                                   
SEQ_GOTO_PTR_P       |  0x044c  | Pointer for SEQ_GOTO_PTR                                                         
SEQ_JSRI             |  0x0440  | Indirect subroutine target                                                       
SEQ_STAT_FLG         |  0x0450  | Sequencer Status Flags                                                           
SEQ_STAT_FLG_CLR     |  0x0458  | Sequencer Status Flags clear controls                                            
SEQ_STAT_FLG_SET     |  0x0454  | Sequencer Status Flags set controls                                              
SIG_ID               |  0x05e8  | Maps channel to virtual channel number                                           
SPI_CSR              |  0x0080  | SPI Control, Config and Status                                                   
SPI_RD               |  0x008c  | SPI Read port. Performs 1, 2 or 3 byte shifts in as a result of the SPI_WR       
SPI_RD_DMA           |  0x0088  | SPI DMA Read port. Performs 32-bit shift and returns data. Can transfer 512 bytes
SPI_WR               |  0x0084  | SPI Wr port. Performs 0 ... 3 byte writes per access. Input data is shifted in   
STATUS               |  0x0100  | Status readback                                                                  
STB_TGMSK            |  0x0130  | Mask memory for the TGSTB marker                                                 
STP_CSR              |  0x0058  | StatusPoller control/status register                                             
STP_INSTR            |  0x0050  | None                                                                             
STP_INSTR_P          |  0x0054  | None                                                                             
TAGDELAY             |  0x0004  | Tag and Delay Accum value                                                        
TESTMEM_D            |  0x003c  | Test mode memory for TGDR and TGDAT                                              
TESTMEM_I            |  0x0040  | Test mode memory for TGIO and TGIOE                                              
TESTMEM_P            |  0x0038  | Test mode memory pointer                                                         
TESTMEM_S            |  0x0044  | Test mode memory for TGSTB, BOCS, BOCD and TSA                                   
TEST_CFG             |  0x0030  | Test Mode Configuration                                                          
TGCAL_DAT0           |  0x0134  | Calibration data for TGDRV 0                                                     
TGCAL_DAT1           |  0x0138  | Calibration data for TGDRV 1                                                     
TGCAL_IOD0           |  0x0140  | Calibration data for TGIOE 0 in clock mode                                       
TGCAL_IOD1           |  0x0148  | Calibration data for TGIOE 1 in clock mode                                       
TGCAL_IOE0           |  0x013c  | Calibration data for TGIOE 0                                                     
TGCAL_IOE1           |  0x0144  | Calibration data for TGIOE 1                                                     
TGCAL_STB0A          |  0x014c  | Calibration data for TGSTB0A                                                     
TGCAL_STB0B          |  0x0150  | Calibration data for TGSTB0B                                                     
TGCAL_STB1A          |  0x0154  | Calibration data for TGSTB 1A                                                    
TGCAL_STB1B          |  0x0158  | Calibration data for TGSTB1B                                                     
TGDRV                |  0x011c  | TG Drive Data Marker Memory                                                      
TGFMT                |  0x0114  | TG Format                                                                        
TGIOE                |  0x0120  | TG I/O Marker Memory                                                             
TGMODE_DRV           |  0x0108  | TG mode control Drive                                                            
TGMODE_STB           |  0x010c  | TG mode control  Strobe                                                          
TGMODE_TST           |  0x0110  | TG mode control Test                                                             
TGMSK                |  0x0118  | TG Mask                                                                          
TGOVR_DAT            |  0x015c  | Override data for TGDRV0 and TGDRV1                                              
TGOVR_IOE            |  0x0160  | Override data for TGIOE0 and TGIOE1                                              
TGOVR_STB0           |  0x0164  | Override data for TGSTB0A and TGSTB0B                                            
TGOVR_STB1           |  0x0168  | Override data for TGSTB1A and TGSTB1B                                            
TGPERIOD             |  0x00d8  | TG Period Memory                                                                 
TGPERIOD_P           |  0x00dc  | TG Period Memory Ptr                                                             
TGPTR                |  0x00d4  | Memory Ptr for: TGDRV. TGIOE, TGSTB, DRV_TGMSK, IOE_TGMSK, STB_TGMSK             
TGSTB                |  0x0124  | TG Strobe Marker Memory                                                          
TG_COMP_TRIG         |  0x0864  | Comparator Trigger event                                                         
TG_CSR               |  0x0838  | Tgen Control and Status                                                          
TG_DAC_PWRCTL        |  0x0d64  | DAC Power control setting register                                               
TG_DRV               |  0x0818  | data timing                                                                      
TG_DRVDAT_T0         |  0x0854  | TGDR T0 coarse offset                                                            
TG_FMT               |  0x0848  | Tgen channel Format                                                              
TG_FMT_P             |  0x084c  | Format Memory ptr                                                                
TG_IOCK_T0           |  0x08e0  | TGIO clk mode T0 coarse offset                                                   
TG_IOE               |  0x0820  | IO enable timing                                                                 
TG_IOEN_T0           |  0x0858  | TGIO T0 coarse offset                                                            
TG_LJC_DIV           |  0x0834  | LJC Divider                                                                      
TG_LTSA              |  0x0800  | Local Timeset Address                                                            
TG_LTSA_P            |  0x0804  | LTSA pointer                                                                     
TG_MASK              |  0x0828  | All Marker Mask                                                                  
TG_MODE_DRV          |  0x083c  | Tgen Driver Mode of Opertation                                                   
TG_MODE_STB          |  0x0840  | Tgen Strobe Mode of Opertation                                                   
TG_PEFMT             |  0x08e8  | TG Format                                                                        
TG_PERIOD            |  0x0808  | Tester Period                                                                    
TG_PERIOD_P          |  0x080c  | pointer                                                                          
TG_PMU_CFG           |  0x0d60  | PMU Configuration and Control                                                    
TG_PMU_IRNG          |  0x0d5c  | PMU Current Range and Compensation Control                                       
TG_RTDFF             |  0x0860  | Round Trip Delay                                                                 
TG_STB               |  0x0824  | Strobe Timing                                                                    
TG_STROBE_T0         |  0x085c  | TGST T0 coarse offset                                                            
TG_TIMESET_P         |  0x081c  | pointer                                                                          
TG_WFCAP             |  0x0868  | Waveform Capture Phase                                                           
TM_FREQ_CSR          |  0x0900  | Frequency measurement control                                                    
TM_FREQ_CTR          |  0x0908  | Frequency counter channel result                                                 
TM_FREQ_GATE         |  0x0904  | Frequency measurement gate                                                       
TM_GATE_DLY          |  0x090c  | Gate Delay to Channel                                                            
TM_SAMPL_CSR         |  0x0920  | Sample clock control                                                             
TM_TSU_CSR           |  0x0910  | Time Stamp control                                                               
TM_TSU_MEM           |  0x0918  | Time stamp results memory                                                        
TM_TSU_MODE          |  0x091c  | Time stamp channel mode                                                          
TM_TSU_STMP          |  0x0914  | Time Stamp counter                                                               
TRIG_FLG_EN          |  0x045c  | Sequencer Trigger Flag enables                                                   
TRIG_FLG_GEN         |  0x0460  | Sequencer Trigger Flag manual generation                                         
TXRX_ALIGN           |  0x0020  | TX and RX digital pins alignment                                                 
VDAT                 |  0x01c0  | Vernier data diagnostic read back                                                
VDATPTR              |  0x00d0  | Pointer for diagnostic vernier data read back from register VDAT                 
VERN_FIX_SPAN        |  0x01b4  | Vernier span calibration setting. Span control is for fixed                      
VERN_FIX_SPAN_P      |  0x00cc  | Pointer for Channel based VERN_FIX_SPAN                                          
VERN_SPAN            |  0x01b0  | Vernier span calibration setting 10 bit plus control. Span                       
VERN_SPAN_P          |  0x00c8  | Pointer for Channel based VERN_SPAN                                              
VGEN_CACHE_LOG       |  0x04c8  | Cache fetch history log                                                          
VGEN_CACHE_LOG_P     |  0x04c4  | Cache fetch log pointer                                                          
VGEN_CACHE_STAT      |  0x0434  | Sequencer Cache status                                                           
VGEN_CACHE_STAT_P    |  0x0438  | Sequencer Cache status pointer                                                   
VGEN_CSR             |  0x0400  | Vector Sequencer CSR                                                             
VGEN_FRAME           |  0x04b8  | Pattern Frame length                                                             
VGEN_STAT            |  0x043c  | Vector Sequencer Status                                                          
VLC_CSR              |  0x054c  | Vector Load Cache Control/Status Register                                        
VLD_CNT_ACT          |  0x0544  | Vector Load Actual Vector Block Count                                            
VLD_CNT_EXP          |  0x0540  | Vector Load Expected Vector Block Count                                          
VLD_CSR              |  0x052c  | Pattern Vector load control and status                                           
VLD_DSP_BIT          |  0x053c  | Vector Load DSP Bit Map                                                          
VLD_DSP_CSR          |  0x0538  | Vector Load DSP configuration                                                    
VLD_FINAL_CRC32      |  0x0548  | Vector Load Final CRC32                                                          
VLD_PTR              |  0x0524  | Vector Load Address                                                              
VLD_SCAN_ID          |  0x0534  | Scan Vector Chain ID per DSP channel                                             
VLD_SCAP             |  0x0550  | Vector load stream capture memory                                                
VLD_SCAP_P           |  0x0558  | Vector load stream capture memory pointer                                        
VLD_SIGNAL_ID        |  0x0530  | Parallel Vector Signal ID per channel                                            
VLD_STREAM           |  0x0528  | Pattern vector load stream                                                       
VMC_BIST_CSR         |  0x070c  | Vector Memory Built In Self Test Control and Status                              
VMC_BIST_DPTH        |  0x0710  | Vector Memory Built In Self Test Depth                                           
VMC_BIST_EADR        |  0x0714  | Vector Memory Built In Self Test Error Address                                   
VMC_BIST_EDAT        |  0x0718  | Vector Memory Built In Self Test Error Bits                                      
VMC_BIST_EXP_DAT     |  0x073c  | Expected value of first BIST failure                                             
VMC_BIST_PAT_DAT     |  0x0740  | BIST custom output pattern data registers                                        
VMC_BIST_RDMSK_H     |  0x0734  | BIST input data mask (upper 32-bits)                                             
VMC_BIST_RDMSK_L     |  0x0738  | BIST input data mask (lower 32-bits)                                             
VMC_BIST_WRMSK_H     |  0x071c  | BIST output data mask (upper 32-bits)                                            
VMC_BIST_WRMSK_L     |  0x072c  | BIST output data mask (lower 32-bits)                                            
VMC_DBG_IPTR_CRC     |  0x0724  | Checksum for current Address                                                     
VMC_DBG_PCHK_CSR     |  0x0744  | Debug Parity Checker Control Status                                              
VMC_DBG_PCHK_RSLT    |  0x0748  | debug Parity Checker Results                                                     
VMC_DBG_VD_CRC       |  0x0728  | Checksum for Pattern Data                                                        
VMC_DBG_VD_CRC_P     |  0x0730  | Pointer for pattern checksum                                                     
VMC_GSF_CSR          |  0x0704  | Control the delay of Global SF                                                   
VMC_PI_FRC           |  0x0720  | Debug Phaser Shift Control                                                       
VMC_PRIME_DBG        |  0x0708  | Control the Pattern Prime actions                                                
VMC_REF_CSR          |  0x0700  | Control of the Refresh interval                                                  
VMEM_DAT             |  0x055c  | SODIMM Vector memory                                                             
VMEM_DAT_P           |  0x0560  | SODIMM Vector memory pointer                                                     
VMEM_PAGE            |  0x0564  | SODIMM Vector memory page                                                        
VTERM                |  0x0198  | Drive termination level                                                          
VTERM_COR            |  0x0e28  | Drive Termination Voltage Corrected                                              
VTERM_REF            |  0x0e08  | Drive Termination Voltage reference                                              
'''

def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_GX1/index.htm")

registry['commands']['regs'] = reghelp, 'HTML register help'
