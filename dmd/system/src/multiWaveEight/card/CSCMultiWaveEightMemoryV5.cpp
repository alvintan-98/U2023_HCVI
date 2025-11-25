#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightMemoryV5.h"
#include "CSCMultiWaveDLog.h"
 
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;
using namespace multiwave;

/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp

@return

*****************************************************************************/ 

CSCMultiWaveEightCardMemoryV5::CSCMultiWaveEightCardMemoryV5(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardMemoryV4(p)
{	        
	MW_LOG << "CSCMultiWaveEightCardMemoryV5::CSCMultiWaveEightCardMemoryV5" << (void*) p << MW_LOG_END;
     
	reset();

	// enable blocktransfer for this version
	m_card->enableBlockTransfer();
}
	
/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp
       
@param 

@return

*****************************************************************************/ 

CSCMultiWaveEightCardMemoryV5::~CSCMultiWaveEightCardMemoryV5()
{	
	MW_LOG << "CSCMultiWaveEightCardMemoryV5::~CSCMultiWaveEightCardMemoryV5" << MW_LOG_END;

	void reset();
}

/** 
******************************************************************************

@brief initRegister
       
@param 

@return

*****************************************************************************/ 
	
void CSCMultiWaveEightCardMemoryV5::initRegister()
{
	m_register->ADC_MEM_BASE							= 0x500;
	m_register->DAC_MEM_BASE							= 0x700;
	
	m_register->MEM_OFFSET.MEM_ADDR_BUS_W				= 0;
	m_register->MEM_OFFSET.MEM_ADDR_BUS_R				= 4;
	m_register->MEM_OFFSET.MEM_DATA						= 8;
	m_register->MEM_OFFSET.MEM_SYNC						= 12;
	m_register->MEM_OFFSET.MEM_DATA_R					= 16;
	m_register->MEM_OFFSET.MEM_SYNC_R					= 20;
	m_register->MEM_OFFSET.MEM_BLOCK_XFER_CSR			= 0x1c;
	m_register->MEM_OFFSET.MEM_ADDR_BLOCK_COUNT			= 0x18;
	
	m_register->MEAS_RAM_DATA_CLK_DAC					= 0x390;    // DAC
	m_register->MEAS_RAM_DATA_CLK_ADC					= 0x398;
}

