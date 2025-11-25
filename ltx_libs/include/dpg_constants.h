; 
; 
;              Copyright 1990, LTX Corporation, Westwood, MA
; 
;       dpg_constants.h    Constant definitions for DPAG
; 
;   Revision:   
;                   Ross    17-Apr-90   Created
; 

.define DPG_NO_REG_DATA             16#ffffffff

; Register addresses
.define DPG_CLR_FOR_START_REG       16#01       ;; /* Write Only */
.define DPG_RESET_REG               16#02       ;; /* Write Only */
.define DPG_SS_CLOCK_REG            16#03       ;; /* Write Only */
.define DPG_START_RUN_REG           16#04       ;; /* Write Only */
.define DPG_CLR_BURST_REG           16#07       ;; /* Write Only */
.define DPG_FORCE_REG               16#08
.define DPG_MISC_REG                16#09
.define DPG_DBG_MASK_REG            16#0f
.define DPG_READ_ADR1_UPPER_REG     16#10       ;; /* Read Only */
.define DPG_READ_ADR1_LOWER_REG     16#11       ;; /* Read Only */
.define DPG_READ_COUNTER_TC_REG     16#12       ;; /* Read Only */
.define DPG_READ_DPA_UPPER_REG      16#13       ;; /* Read Only */
.define DPG_READ_DPA_LOWER_REG      16#14       ;; /* Read Only */
.define DPG_READ_FAIL_COUNT_REG     16#15       ;; /* Read Only */
.define DPG_DPA_BOUND_LCLK_REG      16#18       ;; /* Write Only */
.define DPG_DPA_BOUND_UCLK_REG      16#19       ;; /* Write Only */
.define DPG_WORD1_REG               16#20
.define DPG_READ_BURST_REG          16#21       ;; /* Read Only */
.define DPG_WORD2_REG               16#24
.define DPG_WORD3_REG               16#25
.define DPG_SMA_CLEAR_REG           16#28
.define DPG_SMA_WORD1_REG           16#29
.define DPG_SMA_WORD2_REG           16#2a
.define DPG_SMA_WORD3_REG           16#2b
.define DPG_SMA_GLOBAL123_REG       16#2c
.define DPG_SMA_24_BIT_MODE_REG     16#2d
.define DPG_SMA_32_BIT_MODE_REG     16#2e
.define DPG_RESERVED_1_REG          16#2f
.define DPG_CLEAR_REG               16#30
.define DPG_FORCE_SMA_REG           16#31
.define DPG_FORCE_REG_REG           16#32
.define DPG_FORCE_REG_FAIL_REG      16#33
.define DPG_FORCE_299_REG           16#34
.define DPG_READ_SMA_REG            16#35
.define DPG_READ_REG_REG            16#36
.define DPG_READ_REG_FILE_REG       16#37
.define DPG_SMA_NEW_RHT_CLR_REG     16#a8
.define DPG_SMA_NEW_RHT_WRD1_REG    16#a9
.define DPG_SMA_NEW_RHT_WRD2_REG    16#aa
.define DPG_SMA_NEW_RHT_WRD3_REG    16#ab
.define DPG_SMA_NEW_RHT_GBL123_REG  16#ac
.define DPG_SMA_NEW_RHT_24_MODE_REG 16#ad
.define DPG_SMA_NEW_RHT_32_MODE_REG 16#ae
.define DPG_RESERVED_2_REG          16#af
.define DPG_NEW_LFT_CLR_REG         16#b8
.define DPG_SMA_NEW_LFT_WRD1_REG    16#b9
.define DPG_SMA_NEW_LFT_WRD2_REG    16#ba
.define DPG_SMA_NEW_LFT_WRD3_REG    16#bb
.define DPG_SMA_NEW_LFT_GBL12_REG   16#bc
.define DPG_SMA_NEW_LFT_24_MODE_REG 16#bd
.define DPG_SMA_NEW_LFT_32_MODE_REG 16#be
.define DPG_RESERVED_3_REG          16#bf
.define DPG_CLR_FOR_START_REG       16#01       ;; /* Write Only */
.define DPG_RESET_REG               16#02        ;; /* Write Only */
.define DPG_SS_CLOCK_REG            16#03        ;; /* Write Only */
.define DPG_START_RUN_REG           16#04        ;; /* Write Only */
.define DPG_CLR_BURST_REG           16#07        ;; /* Write Only */
.define DPG_FORCE_REG               16#08
.define DPG_MISC_REG                16#09
.define DPG_DBG_MASK_REG            16#0f
.define DPG_READ_ADR1_UPPER_REG     16#10        ;; /* Read Only */
.define DPG_READ_ADR1_LOWER_REG     16#11        ;; /* Read Only */
.define DPG_READ_COUNTER_TC_REG     16#12        ;; /* Read Only */
.define DPG_READ_DPA_UPPER_REG      16#13        ;; /* Read Only */
.define DPG_READ_DPA_LOWER_REG      16#14        ;; /* Read Only */
.define DPG_READ_FAIL_COUNT_REG     16#15        ;; /* Read Only */
.define DPG_DPA_BOUND_LCLK_REG      16#18        ;; /* Write Only */
.define DPG_DPA_BOUND_UCLK_REG      16#19        ;; /* Write Only */
.define DPG_WORD1_REG               16#20
.define DPG_READ_BURST_REG          16#21        ;; /* Read Only */
.define DPG_WORD2_REG               16#24
.define DPG_WORD3_REG               16#25
.define DPG_SMA_CLEAR_REG           16#28
.define DPG_SMA_WORD1_REG           16#29
.define DPG_SMA_WORD2_REG           16#2a
.define DPG_SMA_WORD3_REG           16#2b
.define DPG_SMA_GLOBAL123_REG       16#2c
.define DPG_SMA_24_BIT_MODE_REG     16#2d
.define DPG_SMA_32_BIT_MODE_REG     16#2e
.define DPG_RESERVED_1_REG          16#2f
.define DPG_CLEAR_REG               16#30
.define DPG_FORCE_SMA_REG           16#31
.define DPG_FORCE_REG_REG           16#32
.define DPG_FORCE_REG_FAIL_REG      16#33
.define DPG_FORCE_299_REG           16#34
.define DPG_READ_SMA_REG            16#35
.define DPG_READ_REG_REG            16#36
.define DPG_READ_REG_FILE_REG       16#37
.define DPG_SMA_NEW_RHT_CLR_REG     16#a8
.define DPG_SMA_NEW_RHT_WRD1_REG    16#a9
.define DPG_SMA_NEW_RHT_WRD2_REG    16#aa
.define DPG_SMA_NEW_RHT_WRD3_REG    16#ab
.define DPG_SMA_NEW_RHT_GBL123_REG  16#ac
.define DPG_SMA_NEW_RHT_24_MODE_REG 16#ad
.define DPG_SMA_NEW_RHT_32_MODE_REG 16#ae
.define DPG_RESERVED_2_REG          16#af
.define DPG_NEW_LFT_CLR_REG         16#b8
.define DPG_SMA_NEW_LFT_WRD1_REG    16#b9
.define DPG_SMA_NEW_LFT_WRD2_REG    16#ba
.define DPG_SMA_NEW_LFT_WRD3_REG    16#bb
.define DPG_SMA_NEW_LFT_GBL12_REG   16#bc
.define DPG_SMA_NEW_LFT_24_MODE_REG 16#bd
.define DPG_SMA_NEW_LFT_32_MODE_REG 16#be
.define DPG_RESERVED_3_REG          16#bf


.define RESET_REG                   16#ff

                    
; Register data
.define DPG_FORCE_FAIL_MEM          16#20
.define DPG_FORCE_WRD123_BURST_OFF  16#47
                                        
.define DPG_MISC_CLK_PG             16#11
.define DPG_MISC_CLK_XTAL           16#1 

.define DPG_SS_CLOCK_FAIL_MEM       16#02

.define DPG_START_RUN_GO            16#1
.define DPG_START_RUN_GO_256        16#21

.define DPG_WORD5_BASE_ADDR         16#2000
.define DPG_DPA_MASK                16#ff

                                     
;;;;;; Run mode constants used in startup ;;;;;
.define DPG_START_RUN_PG_MODE       1
.define DPG_START_RUN_XTAL_MODE     2
