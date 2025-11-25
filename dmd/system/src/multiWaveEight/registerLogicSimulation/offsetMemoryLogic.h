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

#ifndef MSIM_OFFSETMEMORYACCESS_H 
#define MSIM_OFFSETMEMORYACCESS_H 

#include "abstractMemoryAccess.h"

namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class offsetMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:		/**
				* constructor
				*
				* @param offset     offset for address
				* @param left       read/write logic
				*
				*/
				
 				offsetMemoryLogic(signed int offset,abstractMemoryAccess<DATA_T> *left) : abstractMemoryAccess<DATA_T>(left,NULL)
				{
					m_offset = offset;
				}
				
				/**
				* detructor
				*
				*/
				
				~offsetMemoryLogic()
				{
				} 
				
                const char *getMemoryAccessClassName() { return "offsetMemoryLogic"; };
				
				/**
				* return offset
				*
				* @return offset
				*
				*/
				
				signed int getOffset()
				{
					return m_offset;
				}

				/**
				* read with offset
				*
				* @param adr address
				* @param value value (return)
				*
				*/
				
				virtual void read(unsigned int adr,DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left  =  abstractMemoryAccess<DATA_T>::getLeft();
					
					if(left)
					{	
						left->read(m_offset + adr,value);		// read through
					}
				}

				/**
				* write with offset
				*
				* @param adr address
				* @param value value
				*
				*/
				
				virtual void write(unsigned int adr,const DATA_T &value)
				{
					abstractMemoryAccess<DATA_T> *left  =  abstractMemoryAccess<DATA_T>::getLeft();
					
					if(left)
					{	
						left->write(m_offset + adr,value);		// read through
					}
				}

	private:    signed int m_offset;
};

}
}

#endif
