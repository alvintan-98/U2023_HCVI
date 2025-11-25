 /******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEEPROMTools.h
\par        Project:
               Multiwave
\brief      tools
\author     Marten Wobst
\par        $Date: 2006-02-21 13:26:17 +0100 (Tue, 21 Feb 2006) $
\version    1.0
\par        $Revision: 508 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_EEPROM_TOOLS_H
#define CSC_MULTI_WAVE_8_EEPROM_TOOLS_H

#include <map>

namespace multiwave{
namespace eeprom{

template<typename C_ABSTRACT> class hardAccessAbstract
{
	public:
				virtual ~hardAccessAbstract()
				{
				}

				virtual bool hardRead(unsigned int adr,C_ABSTRACT &data) = 0;
				virtual bool hardWrite(unsigned int adr,C_ABSTRACT data) = 0;
				
};

template<typename C_ABSTRACT> class writeCache
{
	public:	writeCache(hardAccessAbstract<C_ABSTRACT> *hardAccess)
			{
				m_hardAccess 	= hardAccess;
			}
			
			~writeCache()
			{
			}
			
			bool isBufferUsed()
			{
				return m_bDataMap.size()?true:false; 
			}
			
			void flushBuffer()
			{  
				for(bDataMapIt_t it = m_bDataMap.begin();it != m_bDataMap.end();++it)
				{
					unsigned int address = it->first;
					C_ABSTRACT	  value   = it->second;
				
					m_hardAccess->hardWrite(address,value);
				}
				
				m_bDataMap.clear();
			}
			
			bool writeBufferd(unsigned int adr, unsigned int value)
			{
				m_bDataMap[adr] = value;
				return true;
			}
			
			bool read(unsigned int adr,C_ABSTRACT &value)
			{
				bDataMapIt_t it = m_bDataMap.find(adr);
				
				if(it != m_bDataMap.end())
				{
					value = it->second;
				}
				else
				{
					m_hardAccess->hardRead(adr,value);
				}
				
				return true;
			}
			
	private:
			
	
			typedef std::map<unsigned int,C_ABSTRACT>			bDataMap_t;
			typedef typename bDataMap_t::iterator			bDataMapIt_t;
			
			bDataMap_t 									m_bDataMap;
			hardAccessAbstract<C_ABSTRACT>				*m_hardAccess;
};

}} // namespaces

#endif
