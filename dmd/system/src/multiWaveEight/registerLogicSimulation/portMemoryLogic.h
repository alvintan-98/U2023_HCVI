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

#ifndef MSIM_PORTMEMORYLOGIC_H 
#define MSIM_PORTMEMORYLOGIC_H 

#include "abstractMemoryAccess.h"

namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class portMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:		/**
				* constructor
				*
				* @param portAddress     port address
				* @param readInc         increment after read
				* @param writeInc        increment after write
				* @param left            read/write logic (+portvalue ...)
				* @param right           port read/write logic
				*
				*/

				portMemoryLogic(unsigned int portAddress,signed int readInc,signed int writeInc,abstractMemoryAccess<DATA_T> *left,abstractMemoryAccess<DATA_T> *right) : abstractMemoryAccess<DATA_T>(left,right)
				{
					m_readInc		= readInc;
					m_writeInc		= writeInc;
					m_portAddress 	= portAddress;
				}

				/**
				* destructor
				*
				*/
				
				~portMemoryLogic()
				{
				}
				
				/**
				* return read increment
				*
				* @return read increment
				*
				*/
				
				signed int getReadIncrement()
				{
					return m_readInc; 
				}
				
				/**
				* return write increment
				*
				* @return write increment
				*
				*/
				
				signed int getWriteIncrement()
				{
					return m_writeInc; 
				}
				
				/**
				* return port address
				*
				* @return port address
				*
				*/
				
				signed int getPortAddress()
				{
					return m_portAddress;
				}
				
				const char *getMemoryAccessClassName() { return "portMemoryLogic"; };

				/**
				* read throw port
				*
				* @param adr address
				* @param value value (return)
				*
				*/
				
				virtual void read(unsigned int adr,DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left  = abstractMemoryAccess<DATA_T>::getLeft();
					abstractMemoryAccess<DATA_T> *right = abstractMemoryAccess<DATA_T>::getRight();
					
					if(left)
					{
						unsigned int portValue = 0;
					
						if(right)
						{
							right->read(m_portAddress,portValue);				// direct read
							right->write(m_portAddress,portValue + m_readInc);	// direct write
						}
				
						left->read(portValue + adr,value);		// read through
					}
				}
				
				/**
				* write throw port
				*
				* @param adr address
				* @param value value 
				*
				*/
				
				virtual void write(unsigned int adr,const DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left  = abstractMemoryAccess<DATA_T>::getLeft();
					abstractMemoryAccess<DATA_T> *right = abstractMemoryAccess<DATA_T>::getRight();
					
					if(left)
					{
						unsigned int portValue = 0;
					
						if(right)
						{
							right->read(m_portAddress,portValue);				// direct read
							right->write(m_portAddress,portValue + m_writeInc);	// direct write
						}
				
						left->write(portValue + adr,value);		// read through
					}
				}
				
	private:	signed int m_readInc;
				signed int m_writeInc;
				unsigned int m_portAddress;
};

}
}

#endif
