#include "CSCMultiWaveEightCardMuxV5.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardMux::Mux

@param CSCMultiWaveEightCardMux:: *card

@return 

*****************************************************************************/

 CSCMultiWaveEightCardMuxV5::CSCMultiWaveEightCardMuxV5(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardMux(p)
{
	MW_LOG << "CSCMultiWaveEightCardMuxV5::CSCMultiWaveEightCardMuxV5" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardMux

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardMuxV5::~CSCMultiWaveEightCardMuxV5()
{
	MW_LOG << "CSCMultiWaveEightCardMuxV5::~CSCMultiWaveEightCardMuxV5" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardMuxV5::initRegister()
{
	m_register->IO_MUX_RELAYS1	= 0x200;
	
	m_register->RELAYS1_BITS.ADC_CH				=	1<<0;
	m_register->RELAYS1_BITS.DAC_P_LOOP			=	1<<1;
	m_register->RELAYS1_BITS.DAC_HF_HI			=	1<<2;
	m_register->RELAYS1_BITS.DAC_LF_HI			=	1<<3;
	
	m_register->RELAYS1_BITS.DAC_LF_HS		=	1<<4;
	m_register->RELAYS1_BITS.PMU_S_DAC_P		=	1<<5;
	m_register->RELAYS1_BITS.PMU_F_DAC_P		=	1<<6;
	m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT	=	1<<7;
	
	m_register->RELAYS1_BITS.DAC_CH				=	1<<8;
	m_register->RELAYS1_BITS.DAC_HF_LO			=	1<<9;
	m_register->RELAYS1_BITS.DAC_N_LOOP			=	1<<10;
	m_register->RELAYS1_BITS.DAC_LF_LO			=	1<<11;
	
	m_register->RELAYS1_BITS.DAC_LF_LS			=	1<<12;
	m_register->RELAYS1_BITS.PMU_S_DAC_N		=	1<<13;
	m_register->RELAYS1_BITS.PMU_F_DAC_N		=	1<<14;
	m_register->RELAYS1_BITS.DAC_COMM			=	1<<15;    
	
	m_register->IO_MUX_RELAYS2	= 0x204;
	
	m_register->RELAYS2_BITS.PMU_S_ADC_P		=	1<<0;
	m_register->RELAYS2_BITS.PMU_F_ADC_P		=	1<<1;
	m_register->RELAYS2_BITS.ADC_P_LOOP			=	1<<2;
	m_register->RELAYS2_BITS.ADC_LF_HI			=	1<<3;
	
	m_register->RELAYS2_BITS.ADC_HF_HI			=	1<<4;
	m_register->RELAYS2_BITS.ADC_LF_LO			=	1<<5;
	m_register->RELAYS2_BITS.ADC_HF_LO			=	1<<6;
	m_register->RELAYS2_BITS.ADC_N_LOOP			=	1<<7;
	
	m_register->RELAYS2_BITS.PMU_F_ADC_N		=	1<<8;
	m_register->RELAYS2_BITS.PMU_S_ADC_N		=	1<<9;
	m_register->RELAYS2_BITS.CAL_P_LOOP			=	1<<10;
	m_register->RELAYS2_BITS.CAL_N_LOOP			=	1<<11;
	
	m_register->RELAYS2_BITS.ADC_HF_TERM_M		=	1<<12;
	m_register->RELAYS2_BITS.ADC_HF_HI_TERM	    =	1<<13;
	m_register->RELAYS2_BITS.ADC_HF_LO_TERM	    =	1<<14;   
	m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT	=	1<<15;	
}



/**
******************************************************************************

@brief initRelaySetups

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardMuxV5::initRelaySetups()
{
	// operation

	CSCMultiWaveRelayOptimizer *opv;
	                                                // m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH
 	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_DIFFERENTIAL];	//--------------------- MUX_DIFFERENTIAL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,true));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,true));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,true));		// ADC_MUX_LF_INPUT_SEL
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,true));			// ADC_MUX_LF_GND_SEL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_SINGLE_N];	//--------------------- MUX_SINGLE_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,true));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,true));			// ADC_MUX_LF_GND_SEL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,false));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,false));		// ADC_MUX_LF_INPUT_SEL

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_SINGLE_P];	//--------------------- MUX_SINGLE_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,true));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,true));		// ADC_MUX_LF_INPUT_SEL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,false));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,false));			// ADC_MUX_LF_GND_SEL

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_LOOP_BACK];	//--------------------- MUX_LOOP_BACK

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,true));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,true));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,true));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,true));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,true));		// ADC_MUX_LF_INPUT_SEL
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,true));			// ADC_MUX_LF_GND_SEL
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020
	
	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_LOOP_BACK_P];	//--------------------- MUX_LOOP_BACK_P
#if FALSE  // FXFXFX
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,true));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,true));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,true));		// ADC_MUX_LF_GND_SEL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,false));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,false));		// ADC_MUX_LF_INPUT_SEL
#endif
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,true));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,true));		// ADC_MUX_LF_INPUT_SEL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,true));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,false));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,false));			// ADC_MUX_LF_GND_SEL


	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_LOOP_BACK_N];	//--------------------- MUX_LOOP_BACK_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,true));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,true));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,true));		// ADC_MUX_LF_INPUT_SEL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,false));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,false));		// ADC_MUX_LF_GND_SEL
	
	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_LF][MUX_DISCONNECT];	//--------------------- MUX_DISCONNECT
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_LO,false));		// 003
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_LF_HI,false));		// 022
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL,false));		// ADC_MUX_LF_INPUT_SEL
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL,false));			// ADC_MUX_LF_GND_SEL

	// Relay Operations for SIGNAL_PATH_HF

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_DIFFERENTIAL];//--------------------- MUX_DIFFERENTIAL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,true));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,true));		// 004

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
//	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI_TERM,false));	// 007
//	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO_TERM,false));	// 038
	
	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_SINGLE_N];//--------------------- MUX_SINGLE_N
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,true));		// 004
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI_TERM,true));	// 007
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_TERM_M,true));	// 027

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,false));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
//	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO_TERM,false));	// 038
	
	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_SINGLE_P];//--------------------- MUX_SINGLE_P
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,true));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO_TERM,true));	// 038
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_TERM_M,true));	// 027

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,false));		// 004
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
//	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI_TERM,false));	// 007

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_LOOP_BACK];		//--------------------- MUX_LOOP_BACK

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,true));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,true));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,true));		// 004
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,true));		// 023

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_LOOP_BACK_P];	//--------------------- MUX_LOOP_BACK_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,true));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,true));		// 001
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_TERM_M,true));	// 027
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO_TERM,true));	// 038

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,false));		// 004
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_LOOP_BACK_N];	//--------------------- MUX_LOOP_BACK_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,true));		// 004
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,true));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI_TERM,true));	// 007
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_TERM_M,true));	// 027

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,false));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

	opv = &m_muxSingalPathOpMap[ADC_MUX][SIGNAL_PATH_HF][MUX_DISCONNECT];	//--------------------- MMUX_DISCONNECT

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_LO,false));		// 004
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_HF_HI,false));		// 021
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

	// Relay Operations for PMU

	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_SINGLE_P];			//--------------------- MUX_SINGLE_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,true));		// 021

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,false));		// 005
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,false));		// 024
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,false));		// 026
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_KELVIN_P];			//--------------------- MUX_KELVIN_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,true));		// 005
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,true));		// 002

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,false));		// 024
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,false));		// 026
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_SINGLE_N];			//--------------------- MUX_SINGLE_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,true));		// 024

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,false));		// 005
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,false));		// 002
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,false));		// 026
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_KELVIN_N];			//--------------------- MUX_KELVIN_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,true));			// 000 020
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,true));		// 024
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,true));		// 026

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,false));		// 005
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,false));		// 002

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_DISCONNECT];		//--------------------- MMUX_DISCONNECT

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,false));		// 024
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,false));		// 026
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,false));		// 005
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,false));		// 002
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 023
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 001

   	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_LOOP_BACK_P];	//--------------------- MUX_LOOP_BACK_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,true));		// 049
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,false));		// 035

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,false));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,false));		// 053

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,true));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,false));		// 051


	opv = &m_muxSingalPathOpMap[ADC_MUX][PMU_PATH][MUX_LOOP_BACK_N];	//--------------------- MUX_LOOP_BACK_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.ADC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_N,true));		// 053
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_N,false));		// 036

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_ADC_P,false));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_F_ADC_P,false));		// 049

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.ADC_N_LOOP,true));		// 051

   	// Relay Operations for CAL_BUS

	opv = &m_muxSingalPathOpMap[ADC_MUX][CAL_BUS][MUX_SINGLE_N];			//--------------------- MUX_SINGLE_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,true));		// 025
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,false));		// 006

	opv = &m_muxSingalPathOpMap[ADC_MUX][CAL_BUS][MUX_SINGLE_P];			//--------------------- MUX_SINGLE_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,true));		// 006
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,false));		// 025

	opv = &m_muxSingalPathOpMap[ADC_MUX][CAL_BUS][MUX_DIFFERENTIAL];		//--------------------- MUX_DIFFERENTIAL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,true));		// 006
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,true));		// 025

	opv = &m_muxSingalPathOpMap[ADC_MUX][CAL_BUS][MUX_DISCONNECT];		//--------------------- MMUX_DISCONNECT

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,false));		// 006
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,false));		// 025

	// Relay Operations for GND_SENSE

	opv = &m_muxSingalPathOpMap[ADC_MUX][GND_SENSE][MUX_INTERN];			//--------------------- MUX_SINGLE_N

	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_GND_S_SEL,false));		// ADC_MUX_GND_S_SEL
	
	opv = &m_muxSingalPathOpMap[ADC_MUX][GND_SENSE][MUX_EXTERN];			//--------------------- MUX_SINGLE_P
	
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_ADC,m_register->CTRL_REG_ADC_BITS.ADC_GND_S_SEL,true));		// ADC_MUX_GND_S_SEL
	
	// DAC_MUX
	// Relay Operations for SIGNAL_PATH_LF

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_DIFFERENTIAL];	//--------------------- MUX_DIFFERENTIAL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,true));		// 064
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,true));		// 066

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_SINGLE_N];	//--------------------- MUX_SINGLE_N
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,true));		// 066

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,false));		// 064

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_SINGLE_P];	//--------------------- MUX_SINGLE_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,true));		// 064

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,false));		// 066

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_KELVIN_N];	//--------------------- MUX_KELVIN_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,true));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,true));		// 066
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,true));

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,false));		// 064

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_KELVIN_P];	//--------------------- MUX_KELVIN_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,true));		// 064
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,true));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,true));

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,false));		// 066

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_KELVIN_DIFF];	//--------------------- MUX_KELVIN_DIFF

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,true));		// 066
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,true));		// 064
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,true));
    opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,true));
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,true));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,true));

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_LOOP_BACK];	//--------------------- MUX_LOOP_BACK

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,true));		// 064
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,true));		// 066
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,true));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,true));		// 051

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_LOOP_BACK_P];	//--------------------- MUX_LOOP_BACK_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,true));		// 064
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,true));		// 050

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_LOOP_BACK_N];	//--------------------- MUX_LOOP_BACK_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,true));		// 066
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,true));		// 051

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_DISCONNECT];	//--------------------- MMUX_DISCONNECT

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HI,false));		// 064
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LO,false));		// 066
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_HS,false));		// 052
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_LF_LS,false));		// 037
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,false));		
        opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,false));
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_VCM_SENSE_EXTERN];	//--------------------- MUX_VCM_SENSE_EXTERN

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_COMM,true));				// 068
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_PMU_CONVERT,m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_VCOM_SEL,true));	// DAC_MUX_LF_VCOM_SEL

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_LF][MUX_VCM_SENSE_INTERN];	//--------------------- MUX_VCM_SENSE_INTERN

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_COMM,false));			// 068
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_PMU_CONVERT,m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_VCOM_SEL,false));	// Bug board V5 : HF<->LF DAC_MUX_LF_VCOM_SEL

	// Relay Operations for SIGNAL_PATH_HF

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_DIFFERENTIAL];	//--------------------- MUX_DIFFERENTIAL

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,true));		// 065
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,true));		// 067
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_SINGLE_N];	//--------------------- MUX_SINGLE_N
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,true));		// 067
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,false));		// 065
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_SINGLE_P];	//--------------------- MUX_SINGLE_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,true));		// 065
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,false));		// 067
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_LOOP_BACK];	//--------------------- MUX_LOOP_BACK

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,true));		// 065
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,true));		// 067
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,true));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,true));		// 051
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_LOOP_BACK_P];	//--------------------- MUX_LOOP_BACK_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,true));		// 065
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,true));		// 050
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,false));		// 067
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_LOOP_BACK_N];	//--------------------- MUX_LOOP_BACK_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,true));		// 067
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,true));		// 051
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,false));		// 065
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_DISCONNECT];	//--------------------- MMUX_DISCONNECT

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_HI,false));		// 065
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_HF_LO,false));		// 067
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][MUX_VCM_SENSE_EXTERN];	//--------------------- MUX_VCM_SENSE_INTERN

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_COMM,true));				// 068
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_PMU_CONVERT,m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_VCOM_SEL,true));	// DAC_MUX_HF_VCOM_SELECT

	opv = &m_muxSingalPathOpMap[DAC_MUX][SIGNAL_PATH_HF][ MUX_VCM_SENSE_INTERN];	//--------------------- MUX_VCM_SENSE_EXTERN

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_COMM,false));			// 068
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_PMU_CONVERT,m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_VCOM_SEL,false));	// DAC_MUX_HF_VCOM_SELECT
	
	// Relay Operations for PMU
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_SINGLE_P];			//--------------------- MUX_SINGLE_P
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,true));		// 049

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,false));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,false));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,false));		// 053
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,false));		// FX
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,false));		// FX
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_KELVIN_P];			//--------------------- MUX_KELVIN_P
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,true));		// 049
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,true));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,true));		// FX
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,false));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,false));		// 053
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,false));		// FX
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_SINGLE_N];			//--------------------- MUX_SINGLE_N
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,true));		// 053

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,false));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,false));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,false));		// 049
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,false));		// FX
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,false));		// FX
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_KELVIN_N];			//--------------------- MUX_KELVIN_N
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,true));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,true));		// 053
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,true));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,true));		// FX

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,false));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,false));		// 049
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,false));		// FX
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_DISCONNECT];		//--------------------- MMUX_DISCONNECT
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,false));		// 053
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,false));		// 036	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,false));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,false));		// 049
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.PMU_S_DAC_N_EXT,false));		// FX
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P_EXT,false));		// FX
	
       
   	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_LOOP_BACK_P];	//--------------------- MUX_LOOP_BACK_P

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,true));		// 049
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,false));		// 035
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,false));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,false));		// 053

      	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,true));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,false));		// 051
	
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][PMU_PATH][MUX_LOOP_BACK_N];	//--------------------- MUX_LOOP_BACK_N

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_CH,false));			// 034 048
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_N,true));		// 053

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_P,false));		// 035
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_S_DAC_N,false));		// 036
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.PMU_F_DAC_P,false));		// 049

	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_P_LOOP,false));		// 050
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS1,m_register->RELAYS1_BITS.DAC_N_LOOP,true));		// 051

	// Relay Operations for Cal_Bus
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][CAL_BUS][MUX_SINGLE_N];			//--------------------- MUX_SINGLE_N
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,true));		// 025
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,false));		// 006
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][CAL_BUS][MUX_SINGLE_P];			//--------------------- MUX_SINGLE_P
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,true));		// 006
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,false));		// 025

	opv = &m_muxSingalPathOpMap[DAC_MUX][CAL_BUS][MUX_DIFFERENTIAL];		//--------------------- MUX_DIFFERENTIAL
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,true));		// 006
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,true));		// 025
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][CAL_BUS][MUX_DISCONNECT];		//--------------------- MMUX_DISCONNECT
	
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_P_LOOP,false));		// 006
	opv->insert(CSCMultiWaveRelayOp(m_register->IO_MUX_RELAYS2,m_register->RELAYS2_BITS.CAL_N_LOOP,false));		// 025
	
	// Relay Operations for Gnd_Sense
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][GND_SENSE][MUX_INTERN];		//--------------------- MMUX_INTERN
	
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_PMU_CONVERT,m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_GND_S_SEL,false));	// DAC_MUX_GND_S_SEL
	
	opv = &m_muxSingalPathOpMap[DAC_MUX][GND_SENSE][MUX_EXTERN];		//--------------------- MMUX_EXTERN
	
	opv->insert(CSCMultiWaveRelayOp(m_register->CTRL_REG_PMU_CONVERT,m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_GND_S_SEL,true));	// DAC_MUX_GND_S_SEL

}



