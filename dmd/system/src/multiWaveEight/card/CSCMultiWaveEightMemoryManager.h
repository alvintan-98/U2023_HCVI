/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveMemoryManager.h
\par        Project:
               Multiwave
\brief      imp
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_MEMORY_MANAGER_H
#define CSC_MULTIWAVE_MEMORY_MANAGER_H

#include <CInstrumentException.h>

#include <vector>
#include <map> 
#include <iostream> 
#include <sstream>
#include <string>


class CSCMultiWaveMemoryManager
{
	public:	  	CSCMultiWaveMemoryManager(unsigned int size = 1048576);
				~CSCMultiWaveMemoryManager();
				
				unsigned int getSizeOfMemory();
				
				void *alloc(unsigned int size);
				bool free(void *);
				
				void *alloc(std::string name,unsigned int size);
				bool free(std::string name);
				
				bool waveExists(std::string name);
				
				void setHashByName(std::string name,std::string hash);
				void *adrByName(std::string name);
				std::string getHashByName(std::string name,bool *isSet = NULL);
				unsigned int getLengthByName(std::string name,bool *isOk = NULL);
				
	private:	typedef uintptr_t memSize_t;
					
				class memInfo
				{
					public:	  	memInfo(memSize_t adr,memSize_t len,std::string hash = "",bool hashSet = false)
								{
									m_hashSet = hashSet;
									m_hash	  = hash;
									m_adr	  = adr;
									m_len 	  = len;
								}
								
								memInfo()
								{
									m_hashSet = false;
									m_hash	  = "";
									m_adr	  = 0;
									m_len 	  = 0;
								}
								
								memSize_t getAdr()
								{
									return m_adr;
								}
								
								memSize_t getLen()
								{
									return m_len;
								}
								
								std::string getHash()
								{
									return m_hash;
								}
								
								bool isHashSet()
								{
									return m_hashSet;
								}
								
								void setHash(std::string hash)
								{
									m_hashSet = true;
									m_hash	  = hash;
								}
				
					private:
								
					bool			m_hashSet;
					std::string 	m_hash;
					memSize_t 		m_adr;
					memSize_t 		m_len;
					
				};
				typedef std::vector<memInfo> 	mem_t;
				typedef mem_t::iterator			memIt_t;
				
				typedef std::map<std::string,void*>		nameMemRef_t;
				typedef nameMemRef_t::iterator			nameMemRefIt_t;
				
				mem_t m_mem;
				memSize_t m_maxMem;
				
				nameMemRef_t m_nameMemRef;

};

#endif
