#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightMemory.h"
#include "CSCMultiWaveDLog.h"
 
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;
using namespace multiwave;

/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp
       
@return

*****************************************************************************/ 

CSCMultiWaveEightCardMemory::CSCMultiWaveEightCardMemory(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{	        
	MW_LOG << "CSCMultiWaveEightCardMemory::CSCMultiWaveEightCardMemory" << (void*) p << MW_LOG_END;
     
	reset();
}
	
/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp
       
@param 

@return

*****************************************************************************/ 

CSCMultiWaveEightCardMemory::~CSCMultiWaveEightCardMemory()
{	
	MW_LOG << "CSCMultiWaveEightCardMemory::~CSCMultiWaveEightCardMemory" << MW_LOG_END;

	void reset();
}

/** 
******************************************************************************

@brief CSCMultiWaveCardMemoryImp
       
@param 

@return

*****************************************************************************/ 

void CSCMultiWaveEightCardMemory::reset()
{      
}

/** 
******************************************************************************

@brief initRegister
       
@param 

@return

*****************************************************************************/ 
	
void CSCMultiWaveEightCardMemory::initRegister()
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

@brief init
       
@param 

@return

*****************************************************************************/ 
   
void CSCMultiWaveEightCardMemory::init()
{
	if(m_card->isOnline() == false)
	{
		// memory will not store anything in simulation mode
	
		normalMemoryLogic<csc::UINT32> 		*normalLogic = m_card->getLogic()->getNormal();
		
		((validRegister*)m_register->ADC_MEM_BASE)->setMemoryLogic(normalLogic);
		((validRegister*)m_register->DAC_MEM_BASE)->setMemoryLogic(normalLogic);
		((validRegister*)m_register->MEAS_RAM_DATA_CLK_DAC)->setMemoryLogic(normalLogic);
		((validRegister*)m_register->MEAS_RAM_DATA_CLK_ADC)->setMemoryLogic(normalLogic);
	
		fixedValueMemoryLogic<csc::UINT32> 	*fixedLogic  = m_card->getLogic()->getFixedValue(0x0);  
	
		((validRegister*)m_register->MEM_OFFSET.MEM_ADDR_BUS_W)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_ADDR_BUS_R)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_DATA)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_SYNC)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_DATA_R)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_SYNC_R)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_BLOCK_XFER_CSR)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->MEM_OFFSET.MEM_ADDR_BLOCK_COUNT)->setMemoryLogic(fixedLogic);
	}
}

/** 
******************************************************************************

@brief alloc
       
@param csc::UINT32 signalId,unsigned int size,std::string name

@return unsigned int

*****************************************************************************/ 
         
unsigned int CSCMultiWaveEightCardMemory::alloc(csc::UINT32 signalId,unsigned int size,std::string name)
{
    csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
	
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			m_card->getMemoryManager(channel)->alloc(name,size);
		}
	}    

	return 0;
}

/** 
******************************************************************************

@brief free
       
@param csc::UINT32 signalId,std::string name

@return bool

*****************************************************************************/ 

bool CSCMultiWaveEightCardMemory::free(csc::UINT32 signalId,std::string name)
{
    csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
	
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)	
    {
		if(channelMask & 1)
		{
			// SPR 134724
			// free memory only if waveform exists for selected channel
			if(m_card->getMemoryManager(channel)->waveExists(name)){
				m_card->getMemoryManager(channel)->free(name);
			}
		}
	}    

	return true;
}

unsigned int CSCMultiWaveEightCardMemory::getSizeOfMemory(csc::UINT32 channel)
{
	return  m_card->getMemoryManager(channel)->getSizeOfMemory();
}

/** 
******************************************************************************

@brief memTrace
       
@param 

@return 

*****************************************************************************/ 

#define C_BLUE    "\033[39;34;1m"
#define C_YELLOW  "\033[39;33;1m"
#define C_GREEN   "\033[39;32;1m"
#define C_RED     "\033[39;31;1m"
#define C_OFF     "\033[0m"


/** 
******************************************************************************

@brief download
       
@param csc::UINT32 signalId,unsigned int *data,unsigned char *sync,std::string name,csc::UINT32 length

@return 

*****************************************************************************/ 

 void CSCMultiWaveEightCardMemory::download(csc::UINT32 signalId,csc::UINT32 *data,unsigned char *sync,std::string name,csc::UINT32 length,uintptr_t address)
{
	MW_LOG << "CSCMultiWaveMemoryManager::download(" <<signalId << (void*)data << (void*)sync << name.c_str() << length << ")" << MW_LOG_END;

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
	
	for(unsigned int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelAddress = m_card->getChannelAddressBy8Channel(channel); 			// get channel address
			csc::UINT32 memoryAddress;
			
			MW_LOG << "CSCMultiWaveMemoryManager::download: for Channel " << channel << MW_LOG_END;
			
			// search by name in this channel generate crc
			
			CSCMultiWaveMemoryManager *memoryManager = m_card->getMemoryManager(channel);
			
			bool 			hashSet;
			std::string 	hashValue;
			
			// get hash from current allocated memory
			
			if(address == ULONG_MAX)	// auto load
			{
				hashValue = memoryManager->getHashByName(name,&hashSet);
			}
			else
			{
				hashValue = "";
			}
			
			// get hash from this data
			
			unsigned int dataLength = length * sizeof(unsigned int);
			unsigned int syncLength = length * sizeof(unsigned char) / 2; 
			
			std::string dataHash = secure::calculate((unsigned char*)data,dataLength,secure::MD5);	// calculate md5 hash
			std::string syncHash = secure::calculate((unsigned char*)sync,syncLength,secure::MD5);	// calculate md5 hash

			std::string dataSyncHash = dataHash + syncHash; 
			
			if((dataSyncHash != hashValue) || hashSet == false)	// if hashes not equal download data
			{ 
				MW_LOG << "CSCMultiWaveMemoryManager::download: hashs are not equal (Memoryhash = '" << hashValue.c_str() << "' Datahash = '"  << dataHash.c_str() << "' Memoryhashset = " << hashSet << ")" <<  MW_LOG_END;
			
				void *allocatedMem;
				
				// set new hash to memory, get address of memory
				
				if(address == ULONG_MAX)	// auto load
				{
					memoryManager->setHashByName(name,dataSyncHash);
					allocatedMem = memoryManager->adrByName(name);	
				}
				else
				{
					allocatedMem = (void*) address;
				}
				
				// get address offset
				
				if(m_card->isChannelAdc(channel)==true)
				{
					memoryAddress = m_register->ADC_MEM_BASE; 
				}
				else
				{
					memoryAddress = m_register->DAC_MEM_BASE; 
				}
				
				// 32_to_64_porting
				/*
				allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
				This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
				*/
				m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_ADDR_BUS_W,reinterpret_cast<uintptr_t>(allocatedMem),0.0);	// write adress // 32_to_64_porting
		
				for(csc::UINT32 i=0;i<length;i++)
				{
					unsigned int sync32 = 0;
					unsigned int data32 = data[i];
				
					if(sync)
					{
						sync32 = (unsigned int) sync[i/2] ;
						sync32 = ((i&1) == 0)?((sync32 >> 4)&0xf):sync32 & 0xf; 	// nibble
					}
					
					//m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_ADDR_BUS_W,(csc::UINT32) allocatedMem + i,0.0);	// write adress
		
					m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_SYNC,sync32,0.0);
					m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_DATA,data32,0.0);
				}
			}
			else
			{
				MW_LOG << "CSCMultiWaveMemoryManager::download: hashs are equal (Memoryhash = '" << hashValue.c_str() << "' Datahash = '"  << dataHash.c_str() << "' Memoryhashset = " << hashSet << "), so do nothing." <<  MW_LOG_END;
			}
		}
	}	
}

csc::UINT32 CSCMultiWaveEightCardMemory::getLengthOfWave(csc::UINT32 channel,std::string name)
{
	bool lengthFound;
	
	unsigned int length = m_card->getMemoryManager(channel)->getLengthByName(name,&lengthFound);
	
	if(lengthFound == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardMemory::getLengthOfWave: Unknown Wave Named '" + name + "' in Memory";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	return length;
}

/** 
******************************************************************************

@brief upload
       
@param csc::UINT32 channel,unsigned int *data,unsigned char *sync,std::string name,csc::UINT32 length

@return 

*****************************************************************************/ 

void CSCMultiWaveEightCardMemory::upload(csc::UINT32 channel,uint32_t* data,unsigned char *sync,std::string name,csc::UINT32 length,uintptr_t address)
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

	// 32_to_64_porting
	/*
	allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
	This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
	*/
	m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_ADDR_BUS_R,reinterpret_cast<uintptr_t>(allocatedMem),0.0);	// write adress // 32_to_64_porting

    // upload
	
	for(csc::UINT32 i=0;i<length;i++)
	{
		csc::UINT32  data32;
		csc::UINT32  sync32;
		
		//m_card->writeReg(channelAddress + memoryAddress + m_register->MEM_OFFSET.MEM_ADDR_BUS_R,(csc::UINT32) allocatedMem + i,0.0);	// write adress
		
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

/**
 * measRamDataClk
 *
 * @param channel 	channel
 * @param f 		frequency
 *
 */

void CSCMultiWaveEightCardMemory::measRamDataClk(csc::UINT32 channel,double &f)
{
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->MEAS_RAM_DATA_CLK_ADC,value,0.0);
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->MEAS_RAM_DATA_CLK_DAC,value,0.0);
	}
		
	f = value;
}

/**
 * setMeasRamDataClk
 *
 * @param signalId 	signalId
 * @param f 		frequency
 *
 */

void CSCMultiWaveEightCardMemory::setMeasRamDataClk(csc::UINT32 signalId,double f)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
    csc::UINT32 value = (csc::UINT32) (f * 1E+8);
	
	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->MEAS_RAM_DATA_CLK_ADC,value,0.0);
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{    
		m_card->writeReg(channelBaseAddress + m_register->MEAS_RAM_DATA_CLK_DAC,value,0.0);
	}
}
