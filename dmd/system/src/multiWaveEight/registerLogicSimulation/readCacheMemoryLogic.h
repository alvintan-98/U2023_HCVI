/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       readCacheMemoryLogic.h
\par        Project:
               Multiwave ...
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-02-26 15:10:20 +0100 (Mon, 26 Feb 2007) $
\version    1.0
\par        $Revision: 1564 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MSIM_READCACHEMEMORYLOGIC_H 
#define MSIM_READCACHEMEMORYLOGIC_H 

#include "abstractMemoryAccess.h"


// GCC 4.4 throws deprecation error on hash_map and recommends to use
// unordered_map instead.
#include <tr1/unordered_map>


namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class readCacheMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:		/**
				* constructor
				*
				* @param left              read/write logic
				*
				*/
 
				readCacheMemoryLogic(abstractMemoryAccess<DATA_T> *left) : abstractMemoryAccess<DATA_T>(left,NULL)
				{
				}
				
				/**
				* destructor
				*
				*/
				
				virtual ~readCacheMemoryLogic()
				{
				}	

				const char *getMemoryAccessClassName() { return "readCacheMemoryLogic"; };
				
				/**
				* remove address from cache
				*
				* @param adr address    
				*
				*/
	
				void flush(unsigned int adr)
				{
					m_rCache.erase(adr);
				}
				
				/**
				* remove all address from cache    
				*
				*/
				
				void flush()
				{
					m_rCache.clear();
				}
				
				/**
				* read value from address (if cached from cache)
				*
				* @param adr address    
				* @param value value (return) 
				*
				*/
	
				virtual void read(unsigned int adr,DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left = abstractMemoryAccess<DATA_T>::getLeft();
				
					if(left)
					{
						rCacheIt_t it = m_rCache.find(adr);
						if(it == m_rCache.end())
						{
							left->read(adr,value);	// dont cache reads without write
						}
						else
						{
							value = it->second;
						}
					}
				}
				
				/**
				* write value to address (ever cached)
				*
				* @param adr address    
				* @param value value 
				*
				*/

				virtual void write(unsigned int adr,const DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left = abstractMemoryAccess<DATA_T>::getLeft();
				
					if(left)
					{
						left->write(adr,value);
						m_rCache[adr] = value;	// store written value
					}
				}
				
	private:	

typedef std::tr1::unordered_map<unsigned int,DATA_T>	rCache_t;


				typedef typename rCache_t::iterator							rCacheIt_t;
				
				rCache_t	m_rCache;
};

}
}

#endif
