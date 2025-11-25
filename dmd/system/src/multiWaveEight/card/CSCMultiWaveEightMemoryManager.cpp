#include "CSCMultiWaveEightMemoryManager.h"

#include "CSCMultiWaveDLog.h"  

using namespace std;
using namespace multiwave;
using namespace multiwave::extended;

/** 
******************************************************************************

@brief CSCMultiWaveMemoryManager
       
@param unsigned int size

@return

*****************************************************************************/ 

CSCMultiWaveMemoryManager::CSCMultiWaveMemoryManager(unsigned int size)
{
	MW_LOG << "CSCMultiWaveMemoryManager::CSCMultiWaveMemoryManager(" << size << ")" << MW_LOG_END;
	m_maxMem	= size;
}

/** 
******************************************************************************

@brief ~CSCMultiWaveMemoryManager
       
@param 

@return

*****************************************************************************/ 

CSCMultiWaveMemoryManager::~CSCMultiWaveMemoryManager()
{
	MW_LOG << "CSCMultiWaveMemoryManager::~CSCMultiWaveMemoryManager()" << MW_LOG_END;
}

/** 
******************************************************************************

@brief getSizeOfMemory
       
@param 

@return sizeof mem

*****************************************************************************/ 

unsigned int CSCMultiWaveMemoryManager::getSizeOfMemory()
{
	return m_maxMem;
}

/** 
******************************************************************************

@brief alloc
       
@param unsigned int size

@return void *

*****************************************************************************/ 

void *CSCMultiWaveMemoryManager::alloc(unsigned int size)
{
	MW_LOG << "CSCMultiWaveMemoryManager::alloc(" << size << ")" << MW_LOG_END;

	if(m_maxMem < size)	// out of mem ?
	{
		std::ostringstream message;

		message << "CSCMultiWaveMemoryManager::alloc: out of Memory!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	// init values 
	
	uintptr_t adr;
	auto allocCount = m_mem.size(); 
	
	// check pre leak
	
	if(allocCount >= 1)
	{
		memIt_t it = m_mem.begin();
		memInfo &infoF = *it;
		
		if(infoF.getAdr() >= size) // insert if enough space at front
		{
			adr = 0;
			
			MW_LOG << "CSCMultiWaveMemoryManager::alloc: Insert in front at " << adr << "(len = " << size << ")" << MW_LOG_END;
			
			memInfo infoN(adr,size);
			m_mem.insert(it,infoN);	
			return (void *) adr;
		} 
	}
	
	// insert or append
	
	if(allocCount >= 2 && allocCount != 0)
	{
		// check leaks
	
		for(memIt_t it = m_mem.begin();it != m_mem.end()-1;++it)
		{
			memInfo &infoF = *it;		// this
			memInfo &infoN = *(it+1); // next
			
			signed int leekSize = infoN.getAdr() - (infoF.getLen() + infoF.getAdr());
			
			if(leekSize<0)
			{			
				fprintf(stderr,"CSCMultiWaveMemoryManager: Internal Error (leaksize = %d F(%zu,%zu) N(%zu,%zu)\n",leekSize,infoF.getAdr(),infoF.getLen(),infoN.getAdr(),infoN.getLen());
				throw("CSCMultiWaveMemoryManager: Internal Error\n");
			}
			
			
			if(leekSize>=(signed int)size) 	// insert
			{
				adr = infoF.getLen() + infoF.getAdr();	// get start adr
				
				MW_LOG << "CSCMultiWaveMemoryManager::alloc: Insert at " << adr << "(len = " << size << ")" << MW_LOG_END;
				
				memInfo infoNew(adr,size);	// new block
				m_mem.insert(it+1,infoNew);
				
				return (void *) adr;
			}
		}
	}
	  
	// append
	
	if(allocCount == 0) 
	{
		adr = 0;
	}
	else
	{
		memInfo &infoL = m_mem.back();
		adr = infoL.getLen() + infoL.getAdr();
	}
		
	if(adr + size > m_maxMem)
	{
		std::ostringstream message;

		message << "CSCMultiWaveMemoryManager::alloc: out of Memory!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
		
	MW_LOG << "CSCMultiWaveMemoryManager::alloc: Append at " << adr << "(len = " << size << ")" << MW_LOG_END;
	
	memInfo infoN(adr,size);
	
	m_mem.push_back(infoN);	
	return (void *) adr;
}

/** 
******************************************************************************

@brief free
       
@param unsigned char *adrB

@return bool (false if fail)

*****************************************************************************/ 

bool CSCMultiWaveMemoryManager::free(void *adrB)
{
	MW_LOG << "CSCMultiWaveMemoryManager::free(" << adrB << ")" << MW_LOG_END;

	memSize_t adr 		= reinterpret_cast<memSize_t>(adrB);
	
	for(memIt_t it = m_mem.begin();it != m_mem.end();++it)
	{
		memInfo &infoF = *it;	// this
		
		if(adr == infoF.getAdr())	// found
		{
			MW_LOG << "CSCMultiWaveMemoryManager::free: Free at " << adr << "" << MW_LOG_END;
		
			m_mem.erase(it);
			return true;
		}
	}
	
	return false;
}
/** 
******************************************************************************

@brief alloc
       
@param std::string name,unsigned int size

@return 

*****************************************************************************/ 

void *CSCMultiWaveMemoryManager::alloc(std::string name,unsigned int size)
{
	MW_LOG << "CSCMultiWaveMemoryManager::alloc(" << name.c_str() << "," << size << ");" << MW_LOG_END;

	void *memoryAddress = NULL;
	
	nameMemRefIt_t nameIt = m_nameMemRef.find(name);
	
	if(nameIt != m_nameMemRef.end())
	{
		// there is a memory with this name
		// - if the size is equal then we use the same pointer
		// - if the size is not equal then we free and alloc with new size
		
		memoryAddress = nameIt->second;	// adr of current named memory
		
		bool realoc = true;
		
		for(unsigned int i=0;i<m_mem.size();i++)	// search memobject
		{
			memInfo &info = m_mem[i];		
			if(info.getAdr() == (memSize_t) memoryAddress)
			{
				unsigned int currentSize = info.getLen();
			
				if(currentSize == size)
				{
					MW_LOG << "CSCMultiWaveMemoryManager::alloc: name (memory = " << memoryAddress << ") is used with same size "<< size <<" so nothing is to do." << MW_LOG_END; 
					
					realoc = false; 	// same length so nothing is to do
				}
				else
				{
					MW_LOG << "CSCMultiWaveMemoryManager::alloc: name (memory = " << memoryAddress << ") is used with a other size " << currentSize <<" != "<< size <<" so realocate." << MW_LOG_END; 
					
					realoc = true;		// other length so realoc (no memcopy)
				}
				
				break;
			}
		}
		
		if(realoc == true)
		{
			free(memoryAddress);
			memoryAddress = alloc(size);
		}
	}
	else
	{
		// this name is new so only allocate new memory 
	
		MW_LOG << "CSCMultiWaveMemoryManager::alloc: name is new, allocate now with size "<< size <<"." << MW_LOG_END; 
		
		memoryAddress = alloc(size);
	}
	
	//set name to address
	
	m_nameMemRef[name] = memoryAddress; 
	
	MW_LOG << "CSCMultiWaveMemoryManager::alloc: Name = '" << name.c_str() << "' is located now at " << memoryAddress << MW_LOG_END;
	
	return memoryAddress; 
}

/**
 * getLengthByName
 *
 * @param name 	memory hunk name
 * @param isSet if ptr not zero the content will be set to true if a name is found
 *
 * @return length of hunk (see is Set)
 *
 */

unsigned int CSCMultiWaveMemoryManager::getLengthByName(std::string name,bool *isOk)
{
	unsigned int dataLength = 0;

	if(isOk)
	{
		*isOk = false;
	}
	
	nameMemRefIt_t nameIt = m_nameMemRef.find(name);
	
	if(nameIt != m_nameMemRef.end())
	{
		memSize_t memoryAddress = (memSize_t) nameIt->second;	// adr of current named memory
	
		for(unsigned int i=0;i<m_mem.size();i++)	// search memobject
		{
			memInfo &info = m_mem[i];		
			if(info.getAdr() == (memSize_t) memoryAddress)
			{
				if(isOk)
				{
					*isOk = true;
				}
				
				dataLength = info.getLen();
				
				break; 
			}
		}
	}
	
	return dataLength;
}

/**
 * getHashByName
 *
 * @param name 	memory hunk name
 * @param isSet if ptr not zero the content will be set to true if a valid hash string is set
 *
 * @return hash string (see is Set)
 *
 */

std::string CSCMultiWaveMemoryManager::getHashByName(std::string name,bool *isSet)
{
	std::string hashString = "";
	
	if(isSet)
	{
		*isSet = false;
	}
	
	nameMemRefIt_t nameIt = m_nameMemRef.find(name);
	
	if(nameIt != m_nameMemRef.end())
	{
		memSize_t memoryAddress = (memSize_t) nameIt->second;	// adr of current named memory
	
		for(unsigned int i=0;i<m_mem.size();i++)	// search memobject
		{
			memInfo &info = m_mem[i];		
			if(info.getAdr() == (memSize_t) memoryAddress)
			{
				if(isSet)
				{
					*isSet = info.isHashSet();
				}
				
				hashString = info.getHash();
				break; 
			}
		}
	}
	else
	{
		// name not found
		std::ostringstream message;

		message << "CSCMultiWaveMemoryManager::getHashByName: Error, cant find memory with this name '" + name + "'";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	return hashString;
}

/** 
******************************************************************************

@brief free
       
@param std::string name

@return 

*****************************************************************************/ 

bool CSCMultiWaveMemoryManager::free(std::string name)
{
	MW_LOG << "CSCMultiWaveMemoryManager::free(" << name.c_str() << ");" << MW_LOG_END;

	nameMemRefIt_t it = m_nameMemRef.find(name);
	
	if(m_nameMemRef.find(name) == m_nameMemRef.end())
	{
		std::ostringstream message;

		message << "CSCMultiWaveMemoryManager::free: Error, cant free, name doesnt exists '" + name + "'";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	} 
	
	bool freeResult = free(it->second);
	if(freeResult == true)
	{
		m_nameMemRef.erase(name);
	}
	
	return freeResult;
}

/** 
******************************************************************************

@brief waveExists
       
@param std::string name

@return 

*****************************************************************************/ 

bool CSCMultiWaveMemoryManager::waveExists(std::string name){
	MW_LOG << "CSCMultiWaveMemoryManager::waveExists(" << name.c_str() << ");" << MW_LOG_END;
    return m_nameMemRef.find(name) != m_nameMemRef.end();
}

/** 
******************************************************************************

@brief adrByName
       
@param std::string name

@return adr

*****************************************************************************/ 

void *CSCMultiWaveMemoryManager::adrByName(std::string name)
{
	MW_LOG << "CSCMultiWaveMemoryManager::adrByName(" << name.c_str() << ")" << MW_LOG_END;

	nameMemRefIt_t it = m_nameMemRef.find(name);
	
	if(m_nameMemRef.find(name) == m_nameMemRef.end())
	{
		std::ostringstream message;

		message << "CSCMultiWaveMemoryManager::adrByName: Error, invalid name!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	MW_LOG << "CSCMultiWaveMemoryManager::adrByName: Adr = " << (void*)it->second << MW_LOG_END;
	
	return (void *)it->second;
}	

void CSCMultiWaveMemoryManager::setHashByName(std::string name,std::string hash)
{
	MW_LOG << "CSCMultiWaveMemoryManager::setHashByName(" << name.c_str() << hash.c_str() << ")" << MW_LOG_END;

	nameMemRefIt_t it = m_nameMemRef.find(name);
	
	if(m_nameMemRef.find(name) == m_nameMemRef.end())
	{
		std::ostringstream message;

		message << "CSCMultiWaveMemoryManager::setHashByName: Error, invalid name!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}	
		
	for(unsigned int i=0;i<m_mem.size();i++)
	{
		memInfo &info = m_mem[i];
		if(info.getAdr() == (memSize_t) it->second)
		{
			info.setHash(hash);
			break;
		}
	}
	
}
