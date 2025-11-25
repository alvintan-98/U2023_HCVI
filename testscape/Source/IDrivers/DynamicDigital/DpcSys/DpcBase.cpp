//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.    
//            All Rights Reserved
//*****************************************************************************
#include "DpcBase.h"
#include "../../StepBusIo.h"

//**************************************************************************
//
// PROJECT:     
// PROGRAM:     
// FILE:			DpcBase.cpp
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
//
// POSTCONDITIONS:      
//              
//
// PURPOSE:
//              
//
//**************************************************************************



//**************************************************************************
//
// FUNCTION:		DPCBase:
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              
//
//**************************************************************************

static BoardRegDef DPCRegDefTbl[] = {
	
	{DPC_SBI_BDID,					DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_BDID		},	
	{DPC_SBI_PPROM,					DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_PPROM	},	
	{DPC_SBI_IRQ_EN,				DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_IRQ_EN	},	
	{DPC_SBI_IRQ,					DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_IRQ		},
	
	{DPC2_SBI_BBR,					DPC2_PAGE_DIRECT,	DPC2_OFFSET_SBI_BBR		},
	{DPC_SBI_CSR,					DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_CSR		},			
	{DPC_SBI_LCR,					DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_LCR		},	
	{DPC_SBI_PCR,					DPC_PAGE_DIRECT,	DPC_OFFSET_SBI_PCR		},	

// SVM reg's
	{DPC_SVM_ADDR_LO,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_ADDR_LO				},
    {DPC_SVM_DATA_0,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_DATA_0				},	
    {DPC_SVM_DATA_1,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_DATA_1				},
    {DPC_SVM_DATA_2,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_DATA_2				},
    {DPC_SVM_DATA_3,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_DATA_3				},
    {DPC_SVM_DATA_4,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_DATA_4				},
    {DPC_SVM_STATUS,				DPC_PAGE_ID_SVM,			DPC_OFFSET_SVM_STATUS				},
// LVM reg's
	{DPC_LVM_ADDR_LO,				DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_ADDR_LO				},
    {DPC_LVM_ADDR_HI,				DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_ADDR_HI				},
    {DPC_LVM_DATA_0,				DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_DATA_0				},
    {DPC_LVM_DATA_1,				DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_DATA_1				},
    {DPC_LVM_DATA_2,				DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_DATA_2				},
    {DPC_LVM_DATA_3,				DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_DATA_3				},	
    {DPC_LVM_CONTROL,               DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_CONTROL				},
    {DPC_LVM_STATUS,                DPC_PAGE_ID_LVM,			DPC_OFFSET_LVM_STATUS				},
// History RAM Reg's 

	{DPC_HRAM_ADDR,					DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_ADDR				},
    {DPC_HRAM_DATA_0,				DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_DATA_0				},
    {DPC_HRAM_DATA_1,				DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_DATA_1				},
    {DPC_HRAM_DATA_2,				DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_DATA_2				},
    {DPC_HRAM_DATA_3,				DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_DATA_3				},
    {DPC_HRAM_AFR,					DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_AFR					},
	{DPC_HRAM_CONTROL,				DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_CONTROL				},
	{DPC_HRAM_STATUS,				DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_STATUS				},
	{DPC_HRAM_FCOUNTER_ADDR,		DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_FCOUNTER_ADDR		},
	{DPC_HRAM_FCOUNTER_LO,			DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_FCOUNTER_LO			},
	{DPC_HRAM_FCOUNTER_HI,			DPC_PAGE_ID_HRAM,			DPC_OFFSET_HRAM_FCOUNTER_HI			},

// Receive Memory Reg's


    {DPC_RRAM_ADDR_LO,				DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_ADDR_LO				},
    {DPC_RRAM_ADDR_HI,				DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_ADDR_HI				},
    {DPC_RRAM_DATA,					DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_DATA				},
    {DPC_RRAM_VEC_LO,				DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_VEC_LO				},
    {DPC_RRAM_VEC_HI,				DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_VEC_HI				},
    {DPC_RRAM_ADDR_COUNTER_LO,		DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_ADDR_COUNTER_LO		},
    {DPC_RRAM_ADDR_COUNTER_HI,		DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_ADDR_COUNTER_HI		},
    {DPC_RRAM_VEC_COUNTER_LO,		DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_VEC_COUNTER_LO		},
    {DPC_RRAM_VEC_COUNTER_HI,		DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_VEC_COUNTER_HI		},
    {DPC_RRAM_STATUS,				DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_STATUS				},
    {DPC_RRAM_CONTROL_SELECT,		DPC_PAGE_ID_RCVM,			DPC_OFFSET_RRAM_CONTROL_SELECT		},

// Send Memory Reg's

	{DPC_SRAM_NEXT_ADDR_LO,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_NEXT_ADDR_LO				},
    {DPC_SRAM_NEXT_ADDR_HI,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_NEXT_ADDR_HI				},
    {DPC_SRAM_DATA,				    DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_DATA					},
    {DPC_SRAM_NEXT_VEC_LO,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_NEXT_VEC_LO				},
    {DPC_SRAM_NEXT_VEC_HI,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_NEXT_VEC_HI				},	
    {DPC_SRAM_CURR_ADDR_LO,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_CURR_ADDR_LO				},		
    {DPC_SRAM_CURR_ADDR_HI,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_CURR_ADDR_HI				},		
    {DPC_SRAM_CURR_VEC_LO,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_CURR_VEC_LO				},	
    {DPC_SRAM_CURR_VEC_HI,			DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_CURR_VEC_HI				},
    {DPC_SRAM_ADDR_COUNTER_LO,		DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_ADDR_COUNTER_LO		},
    {DPC_SRAM_ADDR_COUNTER_HI,		DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_ADDR_COUNTER_HI		},
    {DPC_SRAM_VEC_COUNTER_LO,		DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_VEC_COUNTER_LO			},
    {DPC_SRAM_VEC_COUNTER_HI,		DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_VEC_COUNTER_HI			},
    {DPC_SRAM_TRIG,					DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_TRIG					},
    {DPC_SRAM_SHIFT_CONTROL,		DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_SHIFT_CONTROL		},
	{DPC_SRAM_SERIAL_CHAN_SELECT,	DPC_PAGE_ID_SNDM,			DPC_OFFSET_SRAM_SERIAL_CHAN_SELECT	},
	
// Asynchronous Receive Reg's

	{DPC_ARAM_ADDR_LO,				DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_ADDR_LO				},
	{DPC_ARAM_ADDR_HI,				DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_ADDR_HI				},
    {DPC_ARAM_DATA,					DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_DATA				},
    {DPC_ARAM_STATUS,				DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_STATUS				},
    {DPC_ARAM_CONTROL,				DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_CONTROL				},
    {DPC_ARAM_ADDR_COUNTER_LO,		DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_ADDR_COUNTER_LO		},
    {DPC_ARAM_ADDR_COUNTER_HI,		DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_ADDR_COUNTER_HI		},
    {DPC_ARAM_DATA_REG,				DPC_PAGE_ID_ARCV,			DPC_OFFSET_ARAM_DATA_REG			},

// Pin Electronics Control Reg's

	{DPC_PE_CONTROL_0,				DPC_PAGE_ID_PE_CONTROL,		DPC_OFFSET_PE_CONTROL_0					}, 
    {DPC_PE_CONTROL_1,				DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_CONTROL_1					},
    {DPC_PE_COMPARATOR_LO,			DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_COMPARATOR_LO				},
    {DPC_PE_COMPARATOR_HI,			DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_COMPARATOR_HI				},
    {DPC_PE_RELAY_CONTROL_0,		DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_RELAY_CONTROL_0			},
    {DPC_PE_RELAY_CONTROL_1,		DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_RELAY_CONTROL_1			},
    {DPC_PE_RELAY_CONTROL_2,		DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_RELAY_CONTROL_2			},
    {DPC_PE_RELAY_CONTROL_3,		DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_RELAY_CONTROL_3			},
    {DPC_PE_RELAY_CONTROL_4,		DPC_PAGE_ID_PE_CONTROL, 	DPC_OFFSET_PE_RELAY_CONTROL_4			},

// Pin Electronics Measurement Reg's

    {DPC_PMU_DATA,					DPC_PAGE_ID_PE_MEASURE, 	DPC_OFFSET_PMU_DATA						},
    {DPC_PMU_STATUS,				DPC_PAGE_ID_PE_MEASURE, 	DPC_OFFSET_PMU_STATUS					},  
    {DPC_PMU_CONTROL,				DPC_PAGE_ID_PE_MEASURE, 	DPC_OFFSET_PMU_CONTROL					}, 
    {DPC_PMU_FV_LEVEL,				DPC_PAGE_ID_PE_MEASURE, 	DPC_OFFSET_PMU_FV_LEVEL					}, 
    {DPC_PMU_FI_LEVEL,				DPC_PAGE_ID_PE_MEASURE, 	DPC_OFFSET_PMU_FI_LEVEL					}, 
    {DPC_PE_VS,						DPC_PAGE_ID_PE_MEASURE,		DPC_OFFSET_PE_VS						},			

//DPC2 PMU control
/*
	{DPC2_PPMU_C0NTROL_CHAN,		DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_PPMU_C0NTROL_CHAN			},
	{DPC2_PPMU_GONOGO_HI,			DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_PPMU_GONOGO_HI				},
	{DPC2_PPMU_GONOGO_LO,			DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_PPMU_GONOGO_LO				},
	{DPC2_ADC_CHAN_CONTROL,			DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_ADC_CHAN_CONTROL			},
	{DPC2_ADC_DATA_CHAN,			DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_ADC_DATA_CHAN				},
	{DPC2_ADC_BOARD_CONTROL,		DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_ADC_BOARD_CONTROL			},
	{DPC2_ADC_DATA_DEV,				DPC_PAGE_ID_PE_MEASURE,		DPC2_OFFSET_ADC_DATA_DEV				},
*/
// TMU & SyncBUS Reg's
    
	{DPC_TMU_ENABLE	,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_TMU_ENABLE		},
	{DPC_TMU_SELECT,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_TMU_SELECT		},
	{DPC_SYNC_ENABLE,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_ENABLE		},		
	{DPC_SYNC_POLAR,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_POLAR		},		
	{DPC_SYNC_SELECT_0,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_SELECT_0	},
	{DPC_SYNC_SELECT_1,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_SELECT_1	},
	{DPC_SYNC_SELECT_2,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_SELECT_2	},
	{DPC_SYNC_SELECT_3,				DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_SELECT_3	},
	{DPC_SYNC_READ,					DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_SYNC_READ		},	
	{DPC_TMU_READ,					DPC_PAGE_ID_TMU_SYNC,		DPC_OFFSET_TMU_READ			},
	{DPC_TMU_SYNC_STATUS,			DPC_PAGE_ID_TMU_SYNC, 		DPC_OFFSET_TMU_SYNC_STATUS	},

	{DPC_ADS_ADDR,					DPC_PAGE_ID_ADS,			DPC_OFFSET_ADS_ADDR				},
	{DPC_ADS_DATA_0,				DPC_PAGE_ID_ADS,			DPC_OFFSET_ADS_DATA_0			},
	{DPC_ADS_DATA_1,				DPC_PAGE_ID_ADS,			DPC_OFFSET_ADS_DATA_1			},
	{DPC_ADS_CONTROL,				DPC_PAGE_ID_ADS,			DPC_OFFSET_ADS_CONTROL			},
	{DPC_ADS_STATUS,				DPC_PAGE_ID_ADS,			DPC_OFFSET_ADS_STATUS			},

};

	

static DDP_DPC_PIN_REG_DEF PinRegDefTbl[] = {

	{DPC_CHAN_VIH,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_VIH						},
    {DPC_CHAN_VIL,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_VIL						},			
    {DPC_CHAN_VOH,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_VOH						},		
    {DPC_CHAN_VOL,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_VOL						},		
    {DPC_CHAN_IOH,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_IOH						},		
    {DPC_CHAN_IOL,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_IOL						},		
    {DPC_CHAN_VC,					DPC_PAGE_ID_PE_REFS,			DPC_OFFSET_CHAN_VC						},		
	{DPC_CHAN_VS,					DPC_PAGE_ID_PE_CONTROL,			DPC_OFFSET_PE_VS						},		    
	{DPC_CHAN_SH_CONTROL,			DPC_PAGE_ID_PE_REFS,            DPC_OFFSET_SH_CONTROL					},

	{DPC2_CHAN_VIH,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_VIH					},
    {DPC2_CHAN_VIL,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_VIL					},			
	{DPC2_CHAN_VTT,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_VTT					},		
	{DPC2_CHAN_VOH,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_VOH					},		
    {DPC2_CHAN_VOL,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_VOL					},		
	{DPC2_CHAN_CLH,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_CLH					},		    
	{DPC2_CHAN_CLL,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_CLL					},		    
	{DPC2_CHAN_IOH,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_IOH					},		
	{DPC2_CHAN_IOL,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_IOL					},		
	{DPC2_CHAN_VC,					DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_VC						},		
	{DPC2_CHAN_VS,					DPC2_PAGE_ID_PE_CONTROL,		DPC_OFFSET_PE_VS						},		    
    {DPC2_CHAN_PPMU_FV_FI,			DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_PPMU_FV_FI				},		
	{DPC2_CHAN_PPMU_CLH,			DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_PPMU_CLH				},		    
	{DPC2_CHAN_PPMU_CLL,			DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_PPMU_CLL				},		    

	{DPC2_CHAN_PPMU_TH_MAX,			DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_PPMU_TH_MAX			},		
	{DPC2_CHAN_PPMU_TH_MIN,			DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_PPMU_TH_MIN			},		    
	{DPC2_CHAN_PPMU_VIOS,			DPC2_PAGE_ID_PE_REFS,			DPC2_OFFSET_CHAN_PPMU_VIOS				},		    

	{DPC2_DCL_CONTROL,				DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_DCL_CONTROL				},
	{DPC2_PPMU_C0NTROL,				DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_PPMU_CONTROL			},
	{DPC2_PPMU_GONOGO_HI,			DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_PPMU_GONOGO_HI			},
	{DPC2_PPMU_GONOGO_LO,			DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_PPMU_GONOGO_LO			},
	{DPC2_ADC_CHAN_CONTROL,			DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_ADC_CHAN_CONTROL		},
	{DPC2_ADC_CHAN_DATA,			DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_ADC_CHAN_DATA			},
	{DPC2_ADC_BOARD_CONTROL,		DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_ADC_BOARD_CONTROL		},
	{DPC2_ADC_DATA_DEV,				DPC2_PAGE_ID_PE_CONTROL,		DPC2_OFFSET_ADC_DATA_DEV			},


    {DPC_DRV_START_RISING_CNT_DELAY,	DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_START_RISING_CNT_DELAY	},
    {DPC_DRV_START_RISING_VER_DELAY,	DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_START_RISING_VER_DELAY	},
    {DPC_DRV_START_FALLING_CNT_DELAY,	DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_START_FALLING_CNT_DELAY	},
    {DPC_DRV_START_FALLING_VER_DELAY,	DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_START_FALLING_VER_DELAY	},
    {DPC_DRV_ENABLE_CNT_DELAY,			DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_ENABLE_CNT_DELAY			},
    {DPC_DRV_ENABLE_VER_DELAY,			DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_ENABLE_VER_DELAY			},
    {DPC_CMP_START_CNT_DELAY,			DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_CMP_START_CNT_DELAY			},
    {DPC_CMP_START_VER_DELAY,			DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_CMP_START_VER_DELAY			},

    {DPC_DRV_END_RISING_CNT_DELAY,		DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_END_RISING_CNT_DELAY		},
    {DPC_DRV_END_RISING_VER_DELAY,		DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_END_RISING_VER_DELAY		},
    {DPC_DRV_END_FALLING_CNT_DELAY,		DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_END_FALLING_CNT_DELAY	},
    {DPC_DRV_END_FALLING_VER_DELAY,		DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_END_FALLING_VER_DELAY	},
    {DPC_DRV_DISABLE_CNT_DELAY,			DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_DISABLE_CNT_DELAY		},
    {DPC_DRV_DISABLE_VER_DELAY,			DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_DRV_DISABLE_VER_DELAY		},
    {DPC_CMP_END_CNT_DELAY,				DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_CMP_END_CNT_DELAY			},
    {DPC_CMP_END_VER_DELAY,				DPC_PAGE_ID_FEDEX_TIMING,		DPC_OFFSET_CMP_END_VER_DELAY			},

    {DPC_CHAN_CONTROL,			    	DPC_PAGE_ID_FEDEX_CONTROL,		DPC_OFFSET_CHAN_CONTROL		    		},
    {DPC_CHAN_SCAN,	    				DPC_PAGE_ID_FEDEX_CONTROL,		DPC_OFFSET_CHAN_SCAN					},
    {DPC_TIMING_SET_MEM_ADDR,			DPC_PAGE_ID_FEDEX_CONTROL,		DPC_OFFSET_TIMING_SET_MEM_ADDR			},
    {DPC_DELAY_LOCKED_LOOP_MIN,			DPC_PAGE_ID_FEDEX_CONTROL,		DPC_OFFSET_DELAY_LOCKED_LOOP_MIN		},
    {DPC_DELAY_LOCKED_LOOP_MAX,			DPC_PAGE_ID_FEDEX_CONTROL,		DPC_OFFSET_DELAY_LOCKED_LOOP_MAX		},


} ;	


// Environmental

DPCBase::DPCBase ( )
{
	m_slotNum = 1;
}

int DPCBase::GetSlotNum (void )
{
	return m_slotNum;
}

BOOL DPCBase::IsDPC2 (void )
{
	if ( StiGetBoardType(m_slotNum) == TH_SLOT_DPC2 ) 
		return TRUE;
	else
		return FALSE;
	
}

DPCBase::DPCBase ( unsigned short slot )
{
	m_slotNum = slot;
}

const PBoardRegDef DPCBase::RegisterTable ( void )
{
	return DPCRegDefTbl;
}

	
const unsigned short DPCBase::PageShift ( void )
{
	return DPC_REG_PAGE_SHIFT;
}

const unsigned short DPCBase::PinShift ( void )
{
	return DPC_REG_PIN_SHIFT;
}

const unsigned short DPCBase::PageOffset ( void )
{
	return DPC_OFFSET_PAGE_REG;
}

// Low Level Register Control: basic register access

STEPREG DPCBase::GetPageNumber ()
{
    return GetTestHeadBoard(m_slotNum)->GetPageNumber();
}

const register_t DPCBase::GetReg ( int reg, BOOL doPreRead )
{
	PBoardRegDef regDef;
	unsigned short pageVal;
	unsigned short regVal;

	regDef = &((RegisterTable())[reg]);
	
    if (regDef->page) {
    	pageVal = (regDef->page);
        if (pageVal != GetPageNumber())
            if (pageVal)
    			WriteRegister (m_slotNum, PageOffset(), pageVal);
    }
	if (doPreRead)
		regVal = GetShadowedRegister (m_slotNum,regDef->offset);
	else
		ReadRegister (m_slotNum,regDef->offset, &regVal, doPreRead);
	return (regVal);
}
//clear pipe line, does one read in the old hss and nothing in the new one
void DPCBase::ClearReg (int reg)
{
	PBoardRegDef regDef;
	unsigned short pageVal;

	regDef = &((RegisterTable())[reg]);
	
    if (regDef->page) {
    	pageVal = (regDef->page);
        if (pageVal != GetPageNumber())
            if (pageVal)
    			WriteRegister (m_slotNum, PageOffset(), pageVal);
    }

	ClearPipeLine (m_slotNum,regDef->offset);
}

void DPCBase::SetReg ( int reg, register_t val)
{
	PBoardRegDef regDef;
	unsigned short pageVal;

	regDef = &((RegisterTable())[reg]);
	
    if (regDef->page) {
    	pageVal = (regDef->page);
        if (pageVal != GetPageNumber())
            if (pageVal)
    			WriteRegister (m_slotNum, PageOffset(), pageVal);
    }
	WriteRegister (m_slotNum,regDef->offset, val);

	return;
}

void DPCBase::SetMaskedReg ( int reg, register_t val, register_t mask)
{
	PBoardRegDef regDef;
	unsigned short pageVal;
	unsigned short regVal;
	unsigned short newVal;

	regDef = &((RegisterTable())[reg]);

    if (regDef->page) {
    	pageVal = (regDef->page);
        if (pageVal != GetPageNumber())
            if (pageVal)
    			WriteRegister (m_slotNum, PageOffset(), pageVal);
    }
    regVal = GetShadowedRegister(m_slotNum, regDef->offset);
	newVal = (regVal & ~mask) | (val & mask);
	WriteRegister (m_slotNum,regDef->offset, newVal);
}



//**************************************************************************
//
// FUNCTION:		DPCBase::GetPinReg
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              
// Pin Card page/pin addressing is different from the sequencer
// Pin (subpage) occupies bits 4-15, while page is in bits 0-3
// It is opposite to the sequencer addressing
//
//**************************************************************************


const register_t DPCBase::GetPinReg ( int pin, int reg)
{
	DDP_DPC_PIN_REG_DEF	  *regDef;
	unsigned short pageVal;
	unsigned short regVal;
	unsigned short regOffset;
	
	regDef = &PinRegDefTbl[reg];
//    if (GetExecMode()) {
//    	return card.pin_regs[pin][reg];
//    }
	pageVal   = (regDef->page);
	regOffset = (pin << PinShift() ) + (regDef->offset);

	if (pageVal != GetPageNumber())
		if (pageVal)
			WriteRegister(m_slotNum, PageOffset(), pageVal);
	regVal = GetShadowedRegister (m_slotNum, regOffset);
	return (regVal);
}

//**************************************************************************
//
// FUNCTION:		DPCBase::SetPinReg
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              
//
//**************************************************************************

void DPCBase::SetPinReg ( int pin, int reg, register_t val)
{
	DDP_DPC_PIN_REG_DEF *regDef;
	unsigned short pageVal;
	unsigned short regOffset;

	regDef = &PinRegDefTbl[reg];

	pageVal   = (regDef->page);
	regOffset = (pin << PinShift() ) + (regDef->offset);

	if (pageVal != GetPageNumber())
		if (pageVal)
			WriteRegister (m_slotNum, PageOffset(), pageVal);
	WriteRegister(m_slotNum, regOffset, val);
}

//**************************************************************************
//
// FUNCTION:		DPCBase::SetMaskedPinReg
//
// PARAMETERS:
//              
//
// RETURN VALUE:
//              
//
// PURPOSE:
//              
//
//**************************************************************************

void DPCBase::SetMaskedPinReg ( int pin, int reg, register_t val, register_t mask)
{
	DDP_DPC_PIN_REG_DEF *regDef;
	unsigned short pageVal;
	unsigned short regVal;
	unsigned short newVal;
	unsigned short regOffset;

	regDef = &PinRegDefTbl[reg];

	pageVal   = (regDef->page);
	regOffset = (pin << PinShift() ) + (regDef->offset);
    if (pageVal != GetPageNumber())
        if (pageVal)
    		WriteRegister (m_slotNum, PageOffset(), pageVal);
    regVal = GetShadowedRegister(m_slotNum, regOffset);
	newVal = (regVal & ~mask) | (val & mask);
	WriteRegister(m_slotNum, regOffset, newVal);
}

		
