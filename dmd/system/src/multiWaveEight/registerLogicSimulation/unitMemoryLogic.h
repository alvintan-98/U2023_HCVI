/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       abstractMemoryAccess.h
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

#ifndef MSIM_UNITMEMORYLOGIC_H 
#define MSIM_UNITMEMORYLOGIC_H 

#include "abstractMemoryAccess.h"

namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class unitMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:		/**
				* constructor
				*
				* @param sourceRegister	register that is based on a unit register
				* @param spreadWriteBase   base address for writing
				* @param spreadReadBase    base address for reading
				* @param spreadOffset      offset for a base
				* @param spreadCount		spread count
				* @param left              write logic
				* @param right				read logic
				*
				*/
	
				unitMemoryLogic(unsigned int sourceRegister,unsigned int spreadWriteBase,unsigned int spreadReadBase,unsigned int spreadOffset,unsigned int spreadCount,abstractMemoryAccess<DATA_T> *left,abstractMemoryAccess<DATA_T> *right) : abstractMemoryAccess<DATA_T>(left,right)
				{
					m_sourceRegister	= sourceRegister;
					m_spreadCount		= spreadCount;
					m_spreadOffset 		= spreadOffset;
					m_spreadReadBase	= spreadReadBase;
					m_spreadWriteBase	= spreadWriteBase;
				}
				
				/**
				* retrun SpreadCount
				*
				* @return SpreadCount
				*/
				
				unsigned int getSpreadCount()
				{
					return m_spreadCount;
				}
				
				/**
				* retrun SpreadOffset
				*
				* @return SpreadOffset
				*/
				
				unsigned int getSpreadOffset()
				{
					return m_spreadOffset;
				}
				
				/**
				* retrun SpreadReadBase
				*
				* @return SpreadReadBase
				*/
				
				unsigned int getSpreadReadBase()
				{
					return m_spreadReadBase;
				}
				
				/**
				* retrun SpreadWriteBase
				*
				* @return SpreadWriteBase
				*/
				
				unsigned int getSpreadWriteBase()
				{
					return m_spreadWriteBase;
				}
				
				/**
				* destructor
				*
				*/
				
				virtual ~unitMemoryLogic()
				{
				}
				
				const char *getMemoryAccessClassName() { return "unitMemoryLogic"; };
				
				/**
				* read value from adr
				*
				* @param  adr 		address
				* @param  value    value (return)
				* @return      -
				*/
					
				virtual void read(unsigned int adr,DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left = abstractMemoryAccess<DATA_T>::getLeft();
				
					if(left)
					{
						left->read(adr,value);		// read through
					}	
				}
				
				/**
				* write value to adr spreadCountTimes * spreedOfset
				*
				* @param  adr 		address
				* @param  value    value
				* @return      -
				*/
				
				virtual void write(unsigned int adr,const DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left  = abstractMemoryAccess<DATA_T>::getLeft();
					abstractMemoryAccess<DATA_T> *right = abstractMemoryAccess<DATA_T>::getRight();
					
					if(left)
					{
						if((adr >= m_spreadWriteBase) && (adr <= (m_spreadWriteBase + m_spreadOffset))) 	// in base so spread
						{
							unsigned int unitData = 0;
						
							if(right)
							{
								right->read(m_sourceRegister,unitData);		// direct read from unit register
							}
						
							for(unsigned int i=0;i<m_spreadCount;i++)
							{
								if( (1<<i) & unitData )
								{
									left->write(adr - m_spreadWriteBase + m_spreadReadBase + (m_spreadOffset * i),value);
								}
							}
						}
						else	// out of spreadbase so write direct (no read from unitregister is needed)
						{
							left->write(adr, value);
						}
					}
				}
				
	private:
				unsigned int m_spreadCount;
				unsigned int m_spreadOffset;
				unsigned int m_spreadReadBase;
				unsigned int m_spreadWriteBase;
				unsigned int m_sourceRegister;
};

}
}

#endif
