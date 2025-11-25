//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************
//Dec 18, 2000
//TMU Select Register : _SHIFT fixes
//**************************************************************************
//
// PROJECT:     Dynamic Digital Pattern
// PROGRAM:     
// FILE:        DpcBrd.h
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//            
//
// PRECONDITIONS:      
//
// POSTCONDITIONS:     
//
// PURPOSE:
//           
//
//**************************************************************************

#ifndef INC_DPCBRD
#define INC_DPCBRD


#define NUM_PINS_PER_BOARD			16

#define DPC_REG_PAGE_SHIFT			0
#define DPC_REG_PIN_SHIFT			4
#define DPC_OFFSET_PAGE_REG			0xF

//  real Pin Card registers: they are accessed directly

// direct access Pin card registers

// group 1: basic boards regs, offsets 0x00 - 0x0F

#define DPC_OFFSET_SBI_BDID			0x0
#define DPC_OFFSET_SBI_PPROM		0x1
#define DPC_OFFSET_SBI_IRQ_EN		0x2
#define DPC_OFFSET_SBI_IRQ			0x3

#define DPC2_OFFSET_SBI_BBR		  	0xC
#define DPC_OFFSET_SBI_CSR		  	0xD
#define DPC_OFFSET_SBI_LCR      	0xE
#define DPC_OFFSET_SBI_PCR  		0xF

// group 2: page specific registers, offsets 0x100 - 0x1ff

#define DPC_OFFSET_PAGE_REG_0		0x100
#define DPC_OFFSET_PAGE_REG_1		0x101
#define DPC_OFFSET_PAGE_REG_2		0x102
#define DPC_OFFSET_PAGE_REG_3		0x103
#define DPC_OFFSET_PAGE_REG_4		0x104
#define DPC_OFFSET_PAGE_REG_5		0x105
#define DPC_OFFSET_PAGE_REG_6		0x106
#define DPC_OFFSET_PAGE_REG_7		0x107
#define DPC_OFFSET_PAGE_REG_8		0x108
#define DPC_OFFSET_PAGE_REG_9		0x109
#define DPC_OFFSET_PAGE_REG_10		0x110
#define DPC_OFFSET_PAGE_REG_11		0x111
#define DPC_OFFSET_PAGE_REG_12		0x112
#define DPC_OFFSET_PAGE_REG_13		0x113
#define DPC_OFFSET_PAGE_REG_14		0x113
#define DPC_OFFSET_PAGE_REG_15		0x115

// Generic memory access registers

#define DPC_OFFSET_MEM_ADDR_LO		DPC_OFFSET_PAGE_REG_0
#define DPC_OFFSET_MEM_ADDR_HI		DPC_OFFSET_PAGE_REG_1
#define DPC_OFFSET_MEM_DATA_0		DPC_OFFSET_PAGE_REG_2
#define DPC_OFFSET_MEM_DATA_1		DPC_OFFSET_PAGE_REG_3
#define DPC_OFFSET_MEM_DATA_2		DPC_OFFSET_PAGE_REG_4
#define DPC_OFFSET_MEM_DATA_3		DPC_OFFSET_PAGE_REG_5


// Pin Card Page Id defs

#define	DPC_PAGE_DIRECT				0x0
#define	DPC_PAGE_ID_SVM				0x1
#define	DPC_PAGE_ID_LVM				0x2
#define	DPC_PAGE_ID_HRAM			0x3
#define	DPC_PAGE_ID_RCVM			0x4
#define	DPC_PAGE_ID_SNDM			0x5
#define	DPC_PAGE_ID_ARCV			0x6
#define	DPC_PAGE_ID_PE_CONTROL		0x7
#define	DPC_PAGE_ID_PE_MEASURE		0x7
#define	DPC_PAGE_ID_TMU_SYNC		0x8
#define	DPC_PAGE_ID_PE_REFS			0x9
#define	DPC_PAGE_ID_FEDEX_TIMING	0xA
#define	DPC_PAGE_ID_FEDEX_CONTROL	0xB
#define	DPC_PAGE_ID_ADS				0xC

#define	DPC2_PAGE_DIRECT			0x0
#define	DPC2_PAGE_ID_PE_MEASURE		0x7
#define	DPC2_PAGE_ID_PE_CONTROL		0x7
#define	DPC2_PAGE_ID_PE_REFS		0x9


// Page 1: SVM Memory Address Map

#define DPC_OFFSET_SVM_ADDR_LO 					0x100
#define DPC_OFFSET_SVM_DATA_0					0x102
#define DPC_OFFSET_SVM_DATA_1					0x103
#define DPC_OFFSET_SVM_DATA_2					0x104
#define DPC_OFFSET_SVM_DATA_3					0x105
#define DPC_OFFSET_SVM_DATA_4					0x106
#define DPC_OFFSET_SVM_STATUS					0x107

// Register definitions

// SVM_DATA_4: Extended ucode

#define DPC_SVM_ARAM_NOP		(0x0 << 5)
#define DPC_SVM_ARAM_TRIG		(0x1 << 5)

#define DPC_SVM_RRAM_HOLD		(0x0 << 3)
#define DPC_SVM_RRAM_SHIFT		(0x1 << 3)
#define DPC_SVM_RRAM_STORE		(0x2 << 3)
#define DPC_SVM_RRAM_SHIFTHOLD	(0x3 << 3)

#define DPC_SVM_SRAM_HOLD		0x0000
#define DPC_SVM_SRAM_SHIFT		0x0001
#define DPC_SVM_SRAM_NEXT		0x0002
#define DPC_SVM_SRAM_START		0x0003
#define DPC_SVM_SRAM_ADDR_LO		0x0004
#define DPC_SVM_SRAM_ADDR_HI		0x0005
#define DPC_SVM_SRAM_CNT_LO		0x0006
#define DPC_SVM_SRAM_CNT_HI		0x0007

#define DPC_SVM_RRAM_MASK        0x0018
#define DPC_SVM_SRAM_MASK        0x0007
#define DPC_SVM_ARAM_MASK       0x0020

#define DPC_XCODE_DEF     (DPC_SVM_SRAM_HOLD |  DPC_SVM_RRAM_HOLD | DPC_SVM_ARAM_NOP)    

#define DPC_PIN_DRV_LO          0x0
#define DPC_PIN_DRV_HI          0x1
#define DPC_PIN_CMP_LO          0x2
#define DPC_PIN_CMP_HI          0x3
#define DPC_PIN_CMP_TRI         0x4
#define DPC_PIN_CMP_MASK        0x5
#define DPC_PIN_CMP_VALID       0x6
#define DPC_PIN_SRC_PREV        0x7
#define DPC_PIN_WAV_SND         0x8
#define DPC_PIN_SRC_SCAN        0x9
#define DPC_PIN_SRC_ALT         0xA
#define DPC_PIN_ILLEGAL         0xF

#define DPC_PINS_DEFAULTS       (DPC_PIN_CMP_MASK|(DPC_PIN_CMP_MASK<<4)|(DPC_PIN_CMP_MASK<<8)|(DPC_PIN_CMP_MASK<<12))





// Page 2: LVM Memory Address Map

#define DPC_OFFSET_LVM_ADDR_LO					0x100
#define DPC_OFFSET_LVM_ADDR_HI					0x101
#define DPC_OFFSET_LVM_DATA_0					0x102
#define DPC_OFFSET_LVM_DATA_1					0x103
#define DPC_OFFSET_LVM_DATA_2					0x104
#define DPC_OFFSET_LVM_DATA_3					0x105
#define DPC_OFFSET_LVM_CONTROL					0x106
#define DPC_OFFSET_LVM_STATUS					0x107

// Page 3: History RAM Address Map 

#define DPC_OFFSET_HRAM_ADDR					0x100
#define DPC_OFFSET_HRAM_DATA_0					0x102
#define DPC_OFFSET_HRAM_DATA_1					0x103
#define DPC_OFFSET_HRAM_DATA_2					0x104
#define DPC_OFFSET_HRAM_DATA_3					0x105
#define DPC_OFFSET_HRAM_AFR						0x106
#define DPC_OFFSET_HRAM_CONTROL					0x107
#define	DPC_OFFSET_HRAM_STATUS					0x108			
#define	DPC_OFFSET_HRAM_FCOUNTER_ADDR			0x109			
#define	DPC_OFFSET_HRAM_FCOUNTER_LO				0x10A			
#define	DPC_OFFSET_HRAM_FCOUNTER_HI				0x10B			

// Page 4: Receive Memory Address Map


#define DPC_OFFSET_RRAM_ADDR_LO				0x100
#define DPC_OFFSET_RRAM_ADDR_HI				0x101
#define DPC_OFFSET_RRAM_DATA				0x102
#define DPC_OFFSET_RRAM_VEC_LO				0x103
#define DPC_OFFSET_RRAM_VEC_HI				0x104
#define DPC_OFFSET_RRAM_ADDR_COUNTER_LO		0x105
#define DPC_OFFSET_RRAM_ADDR_COUNTER_HI		0x106
#define DPC_OFFSET_RRAM_VEC_COUNTER_LO		0x107
#define DPC_OFFSET_RRAM_VEC_COUNTER_HI		0x108
#define DPC_OFFSET_RRAM_STATUS				0x109
#define DPC_OFFSET_RRAM_CONTROL_SELECT		0x10A

// Page 5: Send Memory Address Map

#define DPC_OFFSET_SRAM_NEXT_ADDR_LO		0x100
#define DPC_OFFSET_SRAM_NEXT_ADDR_HI		0x101
#define DPC_OFFSET_SRAM_DATA				0x102
#define DPC_OFFSET_SRAM_NEXT_VEC_LO			0x103
#define DPC_OFFSET_SRAM_NEXT_VEC_HI			0x104
#define DPC_OFFSET_SRAM_CURR_ADDR_LO		0x105
#define DPC_OFFSET_SRAM_CURR_ADDR_HI		0x106
#define DPC_OFFSET_SRAM_CURR_VEC_LO			0x107
#define DPC_OFFSET_SRAM_CURR_VEC_HI			0x108
#define DPC_OFFSET_SRAM_ADDR_COUNTER_LO	    0x109
#define DPC_OFFSET_SRAM_ADDR_COUNTER_HI	    0x10A
#define DPC_OFFSET_SRAM_VEC_COUNTER_LO		0x10B
#define DPC_OFFSET_SRAM_VEC_COUNTER_HI		0x10C
#define DPC_OFFSET_SRAM_TRIG				0x10D
#define DPC_OFFSET_SRAM_SHIFT_CONTROL	    0x10E
#define DPC_OFFSET_SRAM_SERIAL_CHAN_SELECT	0x10F

// Page 0x6: Asynchronous Receive RAM Address Map 

#define DPC_OFFSET_ARAM_ADDR_LO				0x100
#define DPC_OFFSET_ARAM_ADDR_HI				0x101
#define DPC_OFFSET_ARAM_DATA				0x102
#define DPC_OFFSET_ARAM_STATUS				0x103
#define DPC_OFFSET_ARAM_CONTROL				0x104
#define DPC_OFFSET_ARAM_ADDR_COUNTER_LO		0x105
#define DPC_OFFSET_ARAM_ADDR_COUNTER_HI		0x106
#define DPC_OFFSET_ARAM_DATA_REG			0x107


// Page 0x7: Pin Electronics Control Address Map

#define DPC_OFFSET_PE_CONTROL_0				0x100
#define DPC_OFFSET_PE_CONTROL_1				0x101
#define DPC_OFFSET_PE_COMPARATOR_LO			0x102
#define DPC_OFFSET_PE_COMPARATOR_HI			0x103
#define DPC_OFFSET_PE_RELAY_CONTROL_0		0x104
#define DPC_OFFSET_PE_RELAY_CONTROL_1		0x105
#define DPC_OFFSET_PE_RELAY_CONTROL_2		0x106
#define DPC_OFFSET_PE_RELAY_CONTROL_3		0x107
#define DPC_OFFSET_PE_RELAY_CONTROL_4		0x108

// Page 0x7: Pin Electronics Measure Address Map

#define DPC_OFFSET_PMU_DATA					0x109
#define DPC_OFFSET_PMU_STATUS				0x10A
#define DPC_OFFSET_PMU_CONTROL				0x10B
#define DPC_OFFSET_PMU_FV_LEVEL				0x10C
#define DPC_OFFSET_PMU_FI_LEVEL				0x10D
#define DPC_OFFSET_PE_VS					0x10E

// Page 0x8: TMU &SyncBus Address Map

#define DPC_OFFSET_TMU_ENABLE				0x100
#define DPC_OFFSET_TMU_SELECT				0x101
#define DPC_OFFSET_SYNC_ENABLE				0x102
#define DPC_OFFSET_SYNC_POLAR				0x103
#define DPC_OFFSET_SYNC_SELECT_0			0x104
#define DPC_OFFSET_SYNC_SELECT_1			0x105
#define DPC_OFFSET_SYNC_SELECT_2			0x106	
#define DPC_OFFSET_SYNC_SELECT_3			0x107
#define DPC_OFFSET_SYNC_READ				0x108
#define DPC_OFFSET_TMU_READ					0x109
#define DPC_OFFSET_TMU_SYNC_STATUS			0x10A

// Page 0x9: Sample and Hold Address Map

#define DPC_OFFSET_CHAN_VIH					0x100
#define DPC_OFFSET_CHAN_VIL					0x101
#define DPC_OFFSET_CHAN_VOH					0x102
#define DPC_OFFSET_CHAN_VOL					0x103
#define DPC_OFFSET_CHAN_IOL					0x104
#define DPC_OFFSET_CHAN_IOH					0x105
#define DPC_OFFSET_CHAN_VC					0x106
#define DPC_OFFSET_SH_CONTROL               0x1F8

// Page 0xA: Fedex Timing Address Map

#define DPC_OFFSET_DRV_START_RISING_CNT_DELAY		0x100
#define DPC_OFFSET_DRV_START_RISING_VER_DELAY		0x101
#define DPC_OFFSET_DRV_START_FALLING_CNT_DELAY		0x102
#define DPC_OFFSET_DRV_START_FALLING_VER_DELAY		0x103
#define DPC_OFFSET_DRV_ENABLE_CNT_DELAY				0x104
#define DPC_OFFSET_DRV_ENABLE_VER_DELAY				0x105
#define DPC_OFFSET_CMP_START_CNT_DELAY				0x106
#define DPC_OFFSET_CMP_START_VER_DELAY				0x107
#define DPC_OFFSET_DRV_END_RISING_CNT_DELAY			0x108
#define DPC_OFFSET_DRV_END_RISING_VER_DELAY			0x109
#define DPC_OFFSET_DRV_END_FALLING_CNT_DELAY		0x10A
#define DPC_OFFSET_DRV_END_FALLING_VER_DELAY		0x10B
#define DPC_OFFSET_DRV_DISABLE_CNT_DELAY			0x10C
#define DPC_OFFSET_DRV_DISABLE_VER_DELAY			0x10D
#define DPC_OFFSET_CMP_END_CNT_DELAY				0x10E
#define DPC_OFFSET_CMP_END_VER_DELAY				0x10F

// Page 0xB: Fedex Control Address Map 

#define DPC_OFFSET_CHAN_CONTROL		    			0x100
#define DPC_OFFSET_CHAN_SCAN	    				0x101
#define DPC_OFFSET_TIMING_SET_MEM_ADDR				0x102
#define DPC_OFFSET_DELAY_LOCKED_LOOP_MIN			0x103
#define DPC_OFFSET_DELAY_LOCKED_LOOP_MAX			0x104

// Page 0xC: ADS Address Map 

#define DPC_OFFSET_ADS_ADDR			    			0x100
#define DPC_OFFSET_ADS_DATA_0	    				0x102
#define DPC_OFFSET_ADS_DATA_1	    				0x103
#define DPC_OFFSET_ADS_CONTROL	    				0x104
#define DPC_OFFSET_ADS_STATUS	    				0x105

//DPC2 pages

#define DPC2_OFFSET_DCL_CONTROL						0x100
// Page 0x7 PPMU control register  0x1X1 X - chan number
#define DPC2_OFFSET_PPMU_CONTROL					0x101
// Page 0x7 PPMU GoNoGo
#define DPC2_OFFSET_PPMU_GONOGO_HI					0x109
#define DPC2_OFFSET_PPMU_GONOGO_LO					0x10A

// Page 0x7 PPMU ADC Chanel Control
#define DPC2_OFFSET_ADC_CHAN_CONTROL				0x10B

// Page 0x7 PPMU ADC Chanel Data 
#define DPC2_OFFSET_ADC_CHAN_DATA					0x10C
// Page 0x7 PPMU ADC Board Control
#define DPC2_OFFSET_ADC_BOARD_CONTROL				0x10D

// Page 0x7 PPMU ADC Device Data 
#define DPC2_OFFSET_ADC_DATA_DEV					0x10E

// Page 0x9: Sample and Hold Address Map

#define DPC2_OFFSET_CHAN_VIH					0x100
#define DPC2_OFFSET_CHAN_VIL					0x101
#define DPC2_OFFSET_CHAN_VTT					0x102
#define DPC2_OFFSET_CHAN_VOH					0x103
#define DPC2_OFFSET_CHAN_VOL					0x104
#define DPC2_OFFSET_CHAN_CLH					0x105
#define DPC2_OFFSET_CHAN_CLL					0x106
#define DPC2_OFFSET_CHAN_IOH					0x107
#define DPC2_OFFSET_CHAN_IOL					0x108
#define DPC2_OFFSET_CHAN_VC						0x109

#define DPC2_OFFSET_CHAN_PPMU_FV_FI				0x10A
#define DPC2_OFFSET_CHAN_PPMU_CLH				0x10B
#define DPC2_OFFSET_CHAN_PPMU_CLL				0x10C

#define DPC2_OFFSET_CHAN_PPMU_TH_MAX			0x10D
#define DPC2_OFFSET_CHAN_PPMU_TH_MIN			0x10E
#define DPC2_OFFSET_CHAN_PPMU_VIOS				0x10F


///////////////////////////////////////////////////////////////
// Register Description
///////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////
// Direct Access Registers
///////////////////////////////////////////////////////////////

//DPC2, direct adress
//board busy
#define DPC2_BOARD_BUSY_SHARC		0x8000
#define DPC2_BOARD_BUSY_ADC			0x0020
#define DPC2_BOARD_BUSY_RELAY		0x0010
#define DPC2_BOARD_BUSY_DCL			0x0008
#define DPC2_BOARD_BUSY_PPMU		0x0004
#define DPC2_BOARD_BUSY_LEVELS		0x0002
#define DPC2_BOARD_BUSY_DUT_ON		0x0001


#define DPC_REG_CLEAR_ALL					0x0000

// DPC_SBI_BDID: Board ID

#define DPC_SBI_BDID_ID_MASK                0x3fff
#define DPC_SBI_BDID_MANUF	                0x4000

//    DPC_SBI_CSR

#define DPC_SBI_CSR_WAIT_MASK				0x000f

//    DPC_SBI_GSID

#define DPC_SBI_GSID_SLOT                   0x001f
#define DPC_SBI_GSID_ENABLE                 0x8000

//    DPC_SBI_CSR

#define DPC_SBI_CSR_WAIT_MASK				0x000f
#define DPC_SBI_CSR_SWRST                   0x0010
#define DPC_SBI_CSR_JTAGEN                  0x0001
#define DPC_SBI_CSR_SEQTMS                  0x0002
#define DPC_SBI_CSR_SEQTCK                  0x0004
#define DPC_SBI_CSR_SEQTDI                  0x0080
#define DPC_SBI_CSR_SEQTDO                  0x0100
#define DPC_SBI_CSR_SEQCFG                  0x0020
#define DPC_SBI_CSR_SEQDONE                 0x0040

//    DPC_SBI_LCR

#define DPC_SBI_CR_SVM_WRITE_ALL            0x0001
#define DPC_SBI_CR_SVM_INCR                 0x0002
#define DPC_SBI_CR_LVM_WRITE_ALL            0x0004
#define DPC_SBI_CR_LVM_INCR                 0x0008
#define DPC_SBI_CR_SVM_ACCESS               0x0100
#define DPC_SBI_CR_SVM_MODE                 0x0200
#define DPC_SBI_CR_LVM_ACCESS               0x0400
#define DPC_SBI_CR_LVM_MODE                 0x0800

#define DPC_SBI_CR_SVM_ACCESS_CPU          DPC_SBI_CR_SVM_ACCESS  
#define DPC_SBI_CR_SVM_ACCESS_SBI          0
#define DPC_SBI_CR_SVM_MODE_READ            0
#define DPC_SBI_CR_SVM_MODE_WRITE           DPC_SBI_CR_SVM_MODE

#define DPC_SBI_CR_LVM_ACCESS_SBI          0
#define DPC_SBI_CR_LVM_ACCESS_CPU          DPC_SBI_CR_LVM_ACCESS  
#define DPC_SBI_CR_LVM_MODE_READ            0
#define DPC_SBI_CR_LVM_MODE_WRITE           DPC_SBI_CR_LVM_MODE

//    DPC_SBI_PCR

#define DPC_SBI_PCR_PAGE_MASK               0x000f

// DPC_LVM_CONTROL register

#define DPC_LVM_SDRAM_INIT						0x0001
#define DPC_LVM_RF_DISABLE						0x0002
#define DPC_LVM_CLR_CONFLICT					0x0004
#define DPC_LVM_CNTRL_RESET						0x0008

// DPC_LVM_STATUS register

#define DPC_LVM_CNTRL_BUSY						0x0001
#define DPC_LVM_INIT_CONFLICT					0x0002
#define DPC_LVM_RF_CONFLICT						0x0004
#define DPC_LVM_WR_CONFLICT						0x0008
#define DPC_LVM_RD_CONFLICT						0x0010

// Async Receive memory
// AREC Status Register

#define DPC_ARAM_STATUS_START                   0x0001
#define DPC_ARAM_STATUS_STOP                    0x0002

// AREC Control Register

#define DPC_ARAM_CONTROL_TRIGGER_MASK                   0x0007

#define DPC_ARAM_CONTROL_CPU_TRIGGER                    0x0001
#define DPC_ARAM_CONTROL_DUT_TRIGGER                    0x0002
#define DPC_ARAM_CONTROL_PATTERN_TRIGGER                0x0004
#define DPC_ARAM_CONTROL_STROBE_INVERT                  0x0008
#define DPC_ARAM_CONTROL_DUT_TRIGGER_INVERT             0x0010
#define DPC_ARAM_CONTROL_ACQUIRE_ENABLE                 0x0020
#define DPC_ARAM_CONTROL_CPU_WRITE_ENABLE               0x0040
#define DPC_ARAM_AREC_ACQUIRE_RESET						0x0080
#define DPC_ARAM_CONTROL_STROBE_SELECT                  0x0f00
#define DPC_ARAM_CONTROL_TRIG_CHAN_SELECT               0xf000

#define DPC_ARAM_CONTROL_STROBE_SHIFT                   8
#define DPC_ARAM_CONTROL_TRIG_CHAN_SHIFT               12


// Sync Bus

//0x102
#define DPC_SYNC_BUS_ENABLE_LINE1				0x0001
#define DPC_SYNC_BUS_ENABLE_LINE2				0x0002
#define DPC_SYNC_BUS_ENABLE_LINE3				0x0004
#define DPC_SYNC_BUS_ENABLE_LINE4				0x0008
#define DPC_SYNC_BUS_ENABLE_LINE5				0x0010
#define DPC_SYNC_BUS_ENABLE_LINE6				0x0020
#define DPC_SYNC_BUS_ENABLE_LINE7				0x0040
#define DPC_SYNC_BUS_ENABLE_LINE8				0x0080

#define DPC_SYNC_DUT_ENABLE_LINE1				0x0100
#define DPC_SYNC_DUT_ENABLE_LINE2				0x0200
#define DPC_SYNC_DUT_ENABLE_LINE3				0x0400
#define DPC_SYNC_DUT_ENABLE_LINE4				0x0800
#define DPC_SYNC_DUT_ENABLE_LINE5				0x1000
#define DPC_SYNC_DUT_ENABLE_LINE6				0x2000
#define DPC_SYNC_DUT_ENABLE_LINE7				0x4000
#define DPC_SYNC_DUT_ENABLE_LINE8				0x8000

//0x103
#define DPC_SYNC_BUS_CLOCK_1_POS				0x0001
#define DPC_SYNC_BUS_TRIG_1_POS					0x0100
#define DPC_SYNC_BUS_CLOCK_2_POS				0x0002
#define DPC_SYNC_BUS_TRIG_2_POS					0x0200
#define DPC_SYNC_BUS_CLOCK_3_POS				0x0004
#define DPC_SYNC_BUS_TRIG_3_POS					0x0400
#define DPC_SYNC_BUS_CLOCK_4_POS				0x0008
#define DPC_SYNC_BUS_TRIG_4_POS					0x0800
#define DPC_SYNC_BUS_CLOCK_5_POS				0x0010
#define DPC_SYNC_BUS_TRIG_5_POS					0x1000
#define DPC_SYNC_BUS_CLOCK_6_POS				0x0020
#define DPC_SYNC_BUS_TRIG_6_POS					0x2000
#define DPC_SYNC_BUS_CLOCK_7_POS				0x0040
#define DPC_SYNC_BUS_TRIG_7_POS					0x4000
#define DPC_SYNC_BUS_CLOCK_8_POS				0x0080
#define DPC_SYNC_BUS_TRIG_8_POS					0x8000

//0x104
#define DPC_SYNC_CLOCK_MASK_LINE1				0x000f
#define DPC_SYNC_TRIGG_MASK_LINE1				0x00f0
#define DPC_SYNC_CLOCK_MASK_LINE2				0x0f00
#define DPC_SYNC_TRIGG_MASK_LINE2				0xf000
//0x105
#define DPC_SYNC_CLOCK_MASK_LINE3				0x000f
#define DPC_SYNC_TRIGG_MASK_LINE3				0x00f0
#define DPC_SYNC_CLOCK_MASK_LINE4				0x0f00
#define DPC_SYNC_TRIGG_MASK_LINE4				0xf000
//0x106
#define DPC_SYNC_CLOCK_MASK_LINE5				0x000f
#define DPC_SYNC_TRIGG_MASK_LINE5				0x00f0
#define DPC_SYNC_CLOCK_MASK_LINE6				0x0f00
#define DPC_SYNC_TRIGG_MASK_LINE6				0xf000
//0x107
#define DPC_SYNC_CLOCK_MASK_LINE7				0x000f
#define DPC_SYNC_TRIGG_MASK_LINE7				0x00f0
#define DPC_SYNC_CLOCK_MASK_LINE8				0x0f00
#define DPC_SYNC_TRIGG_MASK_LINE8				0xf000


// TMU Select Register

#define DPC_TMU_STOP_2_CHAN_MASK     					0x7c00
#define DPC_TMU_STOP_2_CHAN_SHIFT     					11
#define DPC_TMU_STOP_2_COMP_SHIFT     					10
#define DPC_TMU_STOP_1_CHAN_MASK     					0x03e0
#define DPC_TMU_STOP_1_CHAN_SHIFT     					6
#define DPC_TMU_STOP_1_COMP_SHIFT     					5
#define DPC_TMU_START_CHAN_MASK     					0x001f
#define DPC_TMU_START_CHAN_SHIFT     					1
#define DPC_TMU_START_COMP_SHIFT     					0

// TMU Enable Register

#define DPC_TMU_START_ENABLE							0x0001
#define DPC_TMU_STOP_1_ENABLE							0x0002
#define DPC_TMU_STOP_2_ENABLE							0x0004

// Waveform Receive, Receive Memory Address Low Register

#define DPC_RRAM_VEC_ADDR_LO_MASK				    	0xffff

// Waveform Receive, Receive Memory Address High Register

#define DPC_RRAM_VEC_ADDR_HI_MASK					    0x0003

// Waveform Receive, Receive Memory Data Register

#define DPC_RRAM_VEC_DATA_MASK					    	0xffff

// Waveform Receive, Receive Serial Channel Select Register

#define DPC_RRAM_SERIAL_CHAN_SELECT_MSB_FIRST	    	0x8000
#define DPC_RRAM_SERIAL_CHAN_SELECT_ADDR_INC			0x4000
#define DPC_RRAM_SERIAL_CHAN_SELECT_LSB_SHIFT_MASK  	0x1E00
#define DPC_RRAM_SERIAL_CHAN_SELECT_MSB_SHIFT_MASK  	0x01F0
#define DPC_RRAM_SERIAL_CHAN_SELECT_MASK				0x000F

// Waveform Receive, Receive Status Register

#define DPC_RRAM_STATUS_RECECEIVE_STOP					0x0002
#define DPC_RRAM_STATUS_RECEIVE START					0x0001
#define DPC_RRAM_STATUS_ACQUIRE IN PROCESS_MASK			0z0001

// Waveform Send, Send Memory Address Low Register

#define DPC_SRAM_VEC_ADDR_LO_MASK					0xffff

// Waveform Send, Send Memory Address High Register

#define DPC_SRAM_VEC_ADDR_HI_MASK					0x0003

// Waveform Send, Send Memory Data Register

#define DPC_SRAM_VEC_DATA_MASK			        	0xffff

// Waveform Send, Send Serial Channel Control Register

#define DPC_SRAM_VEC_CHAN_SELECT_MASK				0xffff

// Waveform Send, Send Serial Channel Control Register

#define DPC_SRAM_SERIAL_CHAN_SELECT_LSB_FIRST		0x8000
#define DPC_SRAM_SERIAL_CHAN_SELECT_ADDR_INC		0x4000
#define DPC_SRAM_SERIAL_CHAN_SELECT_LOAD_WAIT		0x0040
#define DPC_SRAM_SERIAL_CHAN_SELECT_LOAD_AFTER		0x0020
#define DPC_SRAM_SERIAL_CHAN_SELECT_LOAD_IMMED		0x0010
#define DPC_SRAM_SERIAL_CHAN_SHIFT_COUNTER_MASK		0x000F

// Waveform Send, Shift Control Register
#define DPC_SRAM_AUTOINCREMENT			0x8000
#define DPC_SRAM_LSBMODE				0x2000
#define DPC_SRAM_CPUACCESS				0x4000
#define DPC_SRAM_CPUMUXACCESS			0x1000
#define DPC_SRAM_CPUMEMACCESS			0x0800
#define DPC_SRAM_SHIFTCONTROL			0x000f


// Expect Logic, History Memory Data Registers

#define DPC_HRAM_EXPECT_DRVL						0x0
#define DPC_HRAM_EXPECT_DRVH						0x1
#define DPC_HRAM_EXPECT_EXPL						0x2
#define DPC_HRAM_EXPECT_EXPH						0x3
#define DPC_HRAM_EXPECT_EXPM						0x4
#define DPC_HRAM_EXPECT_EXP_MASK					0x5
#define DPC_HRAM_EXPECT_EXP_VALID					0x6
#define DPC_HRAM_PIN_FAIL							0x8

// Expect Logic, History Memory Control Register

#define DPC_HRAM_CPU_ENABLE								0x0001
#define DPC_HRAM_AUTOINCREMENT							0x0002

// Pin Electronics, PE Control Registers 

#define DPC_PE_DRV_PWR_DOWN								0x0001
#define DPC_PE_CMP_PWR_DOWN								0x0002

// Pin Electronics, PE Relay Control Registers 
#define DPC_PE_NUM_RELAY_REGS                           5
#define DPC_PE_RELAY_CLEAR_ALL                          0x0000
#define DPC_PE_RELAY_DRV								0x0001
#define DPC_PE_RELAY_DUT								0x0002
#define DPC_PE_RELAY_BUS								0x0004
#define DPC_PE_RELAY_MASK                               0x0007

// DPC2 Pin Electronics, PE Relay Control Registers 
#define DPC2_PE_NUM_RELAY_REGS                           5
#define DPC2_PE_RELAY_CLEAR_ALL                         0x0000
#define DPC2_PE_RELAY_PE								0x0001
#define DPC2_PE_RELAY_MEAS								0x0002
#define DPC2_PE_RELAY_BUS								0x0004
#define DPC2_PE_RELAY_PPMU								0x0008
#define DPC2_PE_RELAY_MASK                              0x000f


// Pin Electronics, PE Bus Connect Relay Register 
#define DPC_PE_RELAY_BUS_PMU							0x0001
#define DPC_PE_RELAY_BUS_ABUS1							0x0002
#define DPC_PE_RELAY_BUS_ABUS3							0x0004
#define DPC_PE_RELAY_BUS_CAL_BUS_HI						0x0008
#define DPC_PE_RELAY_BUS_CAL_BUS_LO						0x0010
#define DPC_PE_BUS_RELAY_MASK                           0x001f

//DPC2 Pin Electronics, PE Bus Connect Relay Register  (Relay Control Register 4, 0x108)
#define DPC2_PE_RELAY_BUS_ABUS1							0x0001
#define DPC2_PE_RELAY_BUS_ABUS3							0x0002
#define DPC2_PE_RELAY_BUS_CAL_BUS_HI					0x0004
#define DPC2_PE_RELAY_BUS_CAL_BUS_LO					0x0008
#define DPC2_PE_RELAY_BUS_CAL_20UA						0x0010
#define DPC2_PE_RELAY_BUS_CAL_2UA						0x0020
#define DPC2_PE_BUS_RELAY_MASK                          0x003f


// Pin Electronics, PMU Status Register 

#define DPC_PMU_START_CONVERT							0x0001
#define DPC_PMU_MEASURE_BUSY							0x0001

// Pin Electronics, PMU Control Register 

#define DPC_PMU_MEASURE_SELECT_MASK                     0x01c0
#define DPC_PMU_MEASURE_SELECT_SHIFT                    6
#define DPC_PMU_MEAS_OUT                                0x0
#define DPC_PMU_DLL_VOLT_CH0T3                          0x1
#define DPC_PMU_DLL_VOLT_CH4T7                          0x2
#define DPC_PMU_DLL_VOLT_CH8T11                         0x3
#define DPC_PMU_DLL_VOLT_CH12T15                        0x4
#define DPC_PMU_FORCE_VALUE                             0x5
#define DPC_PMU_REF_8P5V                                0x6
#define DPC_PMU_GROUND                                  0x7

#define DPC_PMU_UPDATE_RELAYS							0x0020
#define DPC_PMU_ENABLE									0x0010

#define DPC_PMU_RANGE_SHIFT                             2
#define DPC_PMU_RANGE_MASK                              0x000c
#define DPC_PMU_RANGE_10UA								0x0000
#define DPC_PMU_RANGE_100UA								0x0004
#define DPC_PMU_RANGE_1MA								0x000C
#define DPC_PMU_RANGE_40MA								0x0008
#define DPC_RANGE_VOLTS									0xFFFF

#define DPC2_PPMU_RANGE_SHIFT                             4
#define DPC2_PPMU_RANGE_2UA								0x0000
#define DPC2_PPMU_RANGE_20UA							0x0020
#define DPC2_PPMU_RANGE_200UA							0x0030
#define DPC2_PPMU_RANGE_2MA								0x0040
#define DPC2_PPMU_RANGE_25MA							0x0050
#define DPC2_PPMU_RANGE_MASK                            0x0070

#define DPC_PMU_FORCE_MASK                              0x0002
#define DPC_PMU_FORCE_I									0x0002
#define DPC_PMU_FORCE_V									0x0000
#define DPC_PMU_FORCE_MASK								0x0002
#define DPC_PMU_HiZ										0x0001




// Fedex Registers

// Fedex Channel Control Register: DPC_CHAN_CONTROL

// Format select data 

#define DPC_CHAN_CONTROL_FORMAT_MASK				0x0F00
#define DPC_CHAN_CONTROL_FORMAT_SHIFT               8

#define DPC_CHAN_CONTROL_FORMAT_NRZ				    0x0000
#define DPC_CHAN_CONTROL_FORMAT_RZ					0x0100
#define DPC_CHAN_CONTROL_FORMAT_R0					0x0200
#define DPC_CHAN_CONTROL_FORMAT_CLK					0x0300
#define DPC_CHAN_CONTROL_FORMAT_HI					0x0400
#define DPC_CHAN_CONTROL_FORMAT_MANC				0x0500
#define DPC_CHAN_CONTROL_FORMAT_CLKE				0x0600
#define DPC_CHAN_CONTROL_FORMAT_OFF					0x0700
#define DPC_CHAN_CONTROL_FORMAT_NRZC				0x0800
#define DPC_CHAN_CONTROL_FORMAT_RZC					0x0900
#define DPC_CHAN_CONTROL_FORMAT_ROC					0x0A00
#define DPC_CHAN_CONTROL_FORMAT_CLKC			    0x0B00
#define DPC_CHAN_CONTROL_FORMAT_LO				    0x0C00
#define DPC_CHAN_CONTROL_FORMAT_MAN				    0x0D00
#define DPC_CHAN_CONTROL_FORMAT_CLKEC			    0x0E00
#define DPC_CHAN_CONTROL_FORMAT_SPARE			    0x0F00

//

#define DPC_CHAN_CONTROL_MULTIPLEX_ENABLE			0x0040
#define DPC_CHAN_CONTROL_FAIL_DISABLE				0x0020
#define DPC_CHAN_CONTROL_FAIL_ENABLE				0x0000
#define DPC_CHAN_CONTROL_FAIL_MASK  				0x0020

#define DPC_CHAN_CONTROL_SELECT_T0					0x0000
#define DPC_CHAN_CONTROL_SELECT_C0					0x0010
#define DPC_CHAN_CONTROL_SELECT_CLK_MASK			0x0010

#define DPC_CHAN_CONTROL_KA_ENABLE		        	0x0008
#define DPC_CHAN_CONTROL_KA_DISABLE		        	0x0000
#define DPC_CHAN_CONTROL_KA_ENABLE_MASK	        	0x0008

// Keep alive data

#define DPC_CHAN_CONTROL_KA_MASK                    0x0007
#define DPC_CHAN_CONTROL_KA_SHIFT                      0

#define DPC_CHAN_CONTROL_KA_0			        	0x0000
#define DPC_CHAN_CONTROL_KA_1			         	0x0001
#define DPC_CHAN_CONTROL_KA_L		        		0x0002
#define DPC_CHAN_CONTROL_KA_H		        		0x0003
#define DPC_CHAN_CONTROL_KA_T	    	    		0x0004
#define DPC_CHAN_CONTROL_KA_M   		           	0x0005
#define DPC_CHAN_CONTROL_KA_V			    	    0x0006
#define DPC_CHAN_CONTROL_KA_PREV			    	0x0007

// Fedex Scan Select Register: DPC_CHAN_SCAN

#define DPC_CHAN_DATA_LOW                      0x0800
#define DPC_CHAN_DATA_HIGH                     0x0400
#define DPC_CHAN_DRIVER_OFF                    0x0200
#define DPC_CHAN_DRIVER_ON                     0x0100
#define DPC_CHAN_LOAD_OFF                      0x0080
#define DPC_CHAN_LOAD_ON                       0x0040
#define DPC_CHAN_MODE_MASK                     0x0030
#define DPC_CHAN_SCAN_PATH_MASK                     0x000f
#define DPC_CHAN_SCAN_MODE_SBIT_DRV          0
#define DPC_CHAN_SCAN_MODE_DBIT_DRV          1
#define DPC_CHAN_SCAN_MODE_SBIT_CMP          2
#define DPC_CHAN_SCAN_MODE_DBIT_CMP          3


// DPC2
//DCL Control Register, Page 0x7, 0x1X0
#define DPC2_DCL_CONTROL_LDCAL				0x0001
#define DPC2_DCL_CONTROL_LDDIS				0x0002
#define DPC2_DCL_CONTROL_SC					0x000C //2 bits
#define DPC2_DCL_CONTROL_TMSEL				0x0010
#define DPC2_DCL_CONTROL_LLEAK				0x0020

//PPMU Control Register, Page 0x7, 0x1X1
#define DPC2_PPMU_CONTROL_DISABLE_N			0x0001
#define DPC2_PPMU_CONTROL_HI_ZMSR_N			0x0002
#define DPC2_PPMU_CONTROL_HI_ZFORCE_N		0x0004
#define DPC2_PPMU_CONTROL_CLENABLE			0x0008
#define DPC2_PPMU_CONTROL_RS0				0x0010
#define DPC2_PPMU_CONTROL_RS1				0x0020
#define DPC2_PPMU_CONTROL_RS2				0x0040
#define DPC2_PPMU_CONTROL_MMODE				0x0080
#define DPC2_PPMU_CONTROL_FMODE				0x0100
#define DPC2_PPMU_CONTROL_INMODE			0x0200
/*
//PPMU Go, NoGo High Register, Page 0x7, 0x109
#define DPC2_PPMU_GONOGO_HI		0x0001

//PPMU Go, NoGo Low Register, Page 0x7, 0x10A
#define DPC2_PPMU_GONOGO_LO		0x0001

//ADC Channel Control Register, Page 0x7, 0x10B
#define DPC2_ADC_CHAN_CONTROL	0x0001

//ADC Channel Data Register, Page 0x7, 0x1XC
#define DPC2_ADC_CHAN_DATA				0xffff
*/
//ADC Board Control Register, Page 0x7, 0x10D
//#define unused							0x0001
#define DPC2_ADC_BOARD_CONTROL_DDL_V0		0x0002
#define DPC2_ADC_BOARD_CONTROL_DDL_V1		0x0004
#define DPC2_ADC_BOARD_CONTROL_DDL_V2		0x0008
#define DPC2_ADC_BOARD_CONTROL_DDL_V3		0x0010
#define DPC2_ADC_BOARD_CONTROL_CHAN_8		0x0020
//#define unused							0x0040
#define DPC2_ADC_BOARD_CONTROL_GND			0x0080
#define DPC2_ADC_BOARD_CONTROL_DCL_T0		0x0100
#define DPC2_ADC_BOARD_CONTROL_DCL_T1		0x0200
#define DPC2_ADC_BOARD_CONTROL_DCL_T2		0x0400
#define DPC2_ADC_BOARD_CONTROL_DCL_T3		0x0800
#define DPC2_ADC_BOARD_CONTROL_DCL_T4		0x1000
#define DPC2_ADC_BOARD_CONTROL_DCL_T5		0x2000
#define DPC2_ADC_BOARD_CONTROL_DCL_T6		0x4000
#define DPC2_ADC_BOARD_CONTROL_DCL_T7		0x8000

//ADC Board Data Register, Page 0x7, 0x1XE
#define DPC2_ADC_BOARD_DATA					0xffff






///////////////////////////////////////////////////////////////
// Reg's names to build register access table
///////////////////////////////////////////////////////////////

typedef enum {
// general direct reg's

	DPC_SBI_BDID,
	DPC_SBI_PPROM,
	DPC_SBI_IRQ_EN,		
	DPC_SBI_IRQ,	
	
	DPC2_SBI_BBR,
	DPC_SBI_CSR,
	DPC_SBI_LCR, 
	DPC_SBI_PCR, 

// SVM reg's
    DPC_SVM_ADDR_LO,
    DPC_SVM_DATA_0,
    DPC_SVM_DATA_1,
    DPC_SVM_DATA_2,
    DPC_SVM_DATA_3,
    DPC_SVM_DATA_4,
	DPC_SVM_STATUS,

// LVM reg's
    DPC_LVM_ADDR_LO,
    DPC_LVM_ADDR_HI,
    DPC_LVM_DATA_0,
    DPC_LVM_DATA_1,
    DPC_LVM_DATA_2,
    DPC_LVM_DATA_3,
    DPC_LVM_CONTROL,
    DPC_LVM_STATUS,

// History RAM Reg's 

    DPC_HRAM_ADDR,
    DPC_HRAM_DATA_0,
    DPC_HRAM_DATA_1,
    DPC_HRAM_DATA_2,
    DPC_HRAM_DATA_3,
    DPC_HRAM_AFR,
    DPC_HRAM_CONTROL,
	DPC_HRAM_STATUS,
	DPC_HRAM_FCOUNTER_ADDR,
	DPC_HRAM_FCOUNTER_LO,	
	DPC_HRAM_FCOUNTER_HI,

    DPC_RRAM_ADDR_LO,
    DPC_RRAM_ADDR_HI,
    DPC_RRAM_DATA,
    DPC_RRAM_VEC_LO,
    DPC_RRAM_VEC_HI,
    DPC_RRAM_ADDR_COUNTER_LO,
    DPC_RRAM_ADDR_COUNTER_HI,
    DPC_RRAM_VEC_COUNTER_LO,
    DPC_RRAM_VEC_COUNTER_HI,
    DPC_RRAM_STATUS,
    DPC_RRAM_CONTROL_SELECT,

// Send Memory Reg's

    DPC_SRAM_NEXT_ADDR_LO,
    DPC_SRAM_NEXT_ADDR_HI,
    DPC_SRAM_DATA,
    DPC_SRAM_NEXT_VEC_LO,
    DPC_SRAM_NEXT_VEC_HI,		
    DPC_SRAM_CURR_ADDR_LO,			
    DPC_SRAM_CURR_ADDR_HI,			
    DPC_SRAM_CURR_VEC_LO,		
    DPC_SRAM_CURR_VEC_HI,
    DPC_SRAM_ADDR_COUNTER_LO,
    DPC_SRAM_ADDR_COUNTER_HI,	
    DPC_SRAM_VEC_COUNTER_LO,		
    DPC_SRAM_VEC_COUNTER_HI,		
    DPC_SRAM_TRIG,		
    DPC_SRAM_SHIFT_CONTROL,	
	DPC_SRAM_SERIAL_CHAN_SELECT,	

// Asynchronous Receive Reg's

    DPC_ARAM_ADDR_LO,
    DPC_ARAM_ADDR_HI,
    DPC_ARAM_DATA,
    DPC_ARAM_STATUS,
    DPC_ARAM_CONTROL,
	DPC_ARAM_ADDR_COUNTER_LO,
	DPC_ARAM_ADDR_COUNTER_HI,
	DPC_ARAM_DATA_REG,

// Pin Electronics Control Reg's

    DPC_PE_CONTROL_0,
    DPC_PE_CONTROL_1,
    DPC_PE_COMPARATOR_LO,
    DPC_PE_COMPARATOR_HI,
    DPC_PE_RELAY_CONTROL_0,
    DPC_PE_RELAY_CONTROL_1,
    DPC_PE_RELAY_CONTROL_2,
    DPC_PE_RELAY_CONTROL_3,
    DPC_PE_RELAY_CONTROL_4,

// Pin Electronics Measurement Reg's

    DPC_PMU_DATA,
    DPC_PMU_STATUS,
    DPC_PMU_CONTROL,
    DPC_PMU_FV_LEVEL,
    DPC_PMU_FI_LEVEL,
	DPC_PE_VS,
//DPC2 PMU control
/*
	DPC2_PPMU_C0NTROL_CHAN,	
	DPC2_PPMU_GONOGO_HI,
	DPC2_PPMU_GONOGO_LO,		
	DPC2_ADC_CHAN_CONTROL,
	DPC2_ADC_DATA_CHAN,	
	DPC2_ADC_BOARD_CONTROL,
	DPC2_ADC_DATA_DEV,	
*/
// TMY &SyncBus Control

    DPC_TMU_ENABLE,
    DPC_TMU_SELECT,
	DPC_SYNC_ENABLE,
	DPC_SYNC_POLAR,
	DPC_SYNC_SELECT_0,
	DPC_SYNC_SELECT_1,
	DPC_SYNC_SELECT_2,
	DPC_SYNC_SELECT_3,
	DPC_SYNC_READ,
	DPC_TMU_READ,
	DPC_TMU_SYNC_STATUS,

	DPC_ADS_ADDR,	
	DPC_ADS_DATA_0,
	DPC_ADS_DATA_1,
	DPC_ADS_CONTROL,
	DPC_ADS_STATUS,
	
	DPC_NUM_REGS			// MUST BE LAST
} DpcReg;

typedef enum {
    DPC_CHAN_VIH,
    DPC_CHAN_VIL,
    DPC_CHAN_VOH,
    DPC_CHAN_VOL,
    DPC_CHAN_IOH,
    DPC_CHAN_IOL,
    DPC_CHAN_VC,
	DPC_CHAN_VS,
	DPC_CHAN_SH_CONTROL,

    DPC2_CHAN_VIH,
    DPC2_CHAN_VIL,
	DPC2_CHAN_VTT,
    DPC2_CHAN_VOH,
    DPC2_CHAN_VOL,
	DPC2_CHAN_CLH,
	DPC2_CHAN_CLL,
	DPC2_CHAN_IOH,
    DPC2_CHAN_IOL,
    DPC2_CHAN_VC,
	DPC2_CHAN_VS,
	DPC2_CHAN_PPMU_FV_FI,	
	DPC2_CHAN_PPMU_CLH,		
	DPC2_CHAN_PPMU_CLL,	
	DPC2_CHAN_PPMU_TH_MAX,	
	DPC2_CHAN_PPMU_TH_MIN,	
	DPC2_CHAN_PPMU_VIOS,		

	DPC2_DCL_CONTROL,
	DPC2_PPMU_C0NTROL,	
	DPC2_PPMU_GONOGO_HI,
	DPC2_PPMU_GONOGO_LO,		
	DPC2_ADC_CHAN_CONTROL,
	DPC2_ADC_CHAN_DATA,	
	DPC2_ADC_BOARD_CONTROL,
	DPC2_ADC_DATA_DEV,	


    DPC_DRV_START_RISING_CNT_DELAY,		
    DPC_DRV_START_RISING_VER_DELAY,		
    DPC_DRV_START_FALLING_CNT_DELAY,		
    DPC_DRV_START_FALLING_VER_DELAY,	
    DPC_DRV_ENABLE_CNT_DELAY,	
    DPC_DRV_ENABLE_VER_DELAY,			
    DPC_CMP_START_CNT_DELAY,			
    DPC_CMP_START_VER_DELAY,			

    DPC_DRV_END_RISING_CNT_DELAY,		
    DPC_DRV_END_RISING_VER_DELAY,		
    DPC_DRV_END_FALLING_CNT_DELAY,		
    DPC_DRV_END_FALLING_VER_DELAY,		
    DPC_DRV_DISABLE_CNT_DELAY,		
    DPC_DRV_DISABLE_VER_DELAY,			
    DPC_CMP_END_CNT_DELAY,
    DPC_CMP_END_VER_DELAY,

    DPC_CHAN_CONTROL,
    DPC_CHAN_SCAN,
    DPC_TIMING_SET_MEM_ADDR,
    DPC_DELAY_LOCKED_LOOP_MIN,
    DPC_DELAY_LOCKED_LOOP_MAX,

	DPC_NUM_PIN_REGS			// MUST BE LAST

} DpcPinReg;

#endif // INC_DPCBRD
