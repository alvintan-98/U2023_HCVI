#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightMemoryV4.h"
#include "CSCMultiWaveDLog.h"
 
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;
using namespace multiwave;
using namespace LTXC;

/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp
       
@return

*****************************************************************************/ 

 CSCMultiWaveEightCardMemoryV4:: CSCMultiWaveEightCardMemoryV4(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardMemory(p)
{	        
	MW_LOG << " CSCMultiWaveEightCardMemoryV4:: CSCMultiWaveEightCardMemoryV4" << (void*) p << MW_LOG_END;
     
	reset();
	
	if( ((m_card->getInterfaceInformations(false).revision << 8) | m_card->getInterfaceInformations(false).version) >= 12)
	{
		// enable blocktransfer for this version
		m_card->enableBlockTransfer();
	}
}
	
/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp
       
@param 

@return

*****************************************************************************/ 

 CSCMultiWaveEightCardMemoryV4::~ CSCMultiWaveEightCardMemoryV4()
{	
	MW_LOG << " CSCMultiWaveEightCardMemoryV4::~ CSCMultiWaveEightCardMemoryV4" << MW_LOG_END;

	void reset();
}

/** 
******************************************************************************

@brief initRegister
       
@param 

@return

*****************************************************************************/ 
	
void  CSCMultiWaveEightCardMemoryV4::initRegister()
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

/** 
******************************************************************************

@brief upload
       
@param csc::UINT32 channel,unsigned int *data,unsigned char *sync,std::string name,csc::UINT32 length

@return 

*****************************************************************************/ 

void  CSCMultiWaveEightCardMemoryV4::upload(csc::UINT32 channel,csc::UINT32 *data,unsigned char *sync,std::string name,csc::UINT32 length,uintptr_t address)
{

	csc::UINT32 channelAddress = m_card->getChannelAddressBy8Channel(channel); 			// get channel address
	csc::UINT32 memoryAddress;
	
	if(m_card->isChannelAdc(channel)==true)
	{
		memoryAddress = m_register->ADC_MEM_BASE; 
	}
	else
	{
		memoryAddress = m_register->DAC_MEM_BASE; 
	}
		
	//
	
	void *allocatedMem;
	
	if(address == ULONG_MAX)
	{
		allocatedMem = m_card->getMemoryManager(channel)->adrByName(name);
	}
	else
	{
		allocatedMem = (void *)address;
	}

	//
	
	// 32_to_64_porting
	/*
	allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
	This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
	*/
	m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_ADDR_BUS_R,reinterpret_cast<uintptr_t>(allocatedMem),0.0);	// write adress for reading // 32_to_64_porting
	
	if( m_card->isBlockTransferEnabled() == true && m_card->isBlockTransferEnabledUser() == true)
	{
		// block xfer
		m_card->readBlock(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_DATA_R,data,length, 0.0);	// read block
	}
	else
	{
		for(csc::UINT32 i=0;i<length;i++)
		{
			csc::UINT32  data32;
			csc::UINT32  sync32;
				
			m_card->readReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_SYNC_R,sync32,0.0);
			m_card->readReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_DATA_R,data32,0.0);
		
			data[i] = data32;
		
			unsigned char tSync = sync[i/2];
		
			if((i&1)==0)
			{
				tSync &= 0x0f;
				tSync |= (sync32 & 0xf) << 4;
			}
			else
			{
				tSync &= 0xf0;
				tSync |= (sync32 & 0xf);
			}
		
			sync[i/2] = tSync;
		}
	}
	
}
