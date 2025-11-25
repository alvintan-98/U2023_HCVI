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

#ifndef MSIM_NORMALMEMORYACCESS_H 
#define MSIM_NORMALMEMORYACCESS_H 

#include "abstractMemoryAccess.h"

namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class normalMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:	/**
			* constructor
			*
			* @param left       read/write logic
			*
			*/
			
 			normalMemoryLogic(abstractMemoryAccess<DATA_T> *left) : abstractMemoryAccess<DATA_T>(left,NULL)
			{
				setAutoDelete(false);
			}
			
			/**
			* destructor
			*
			*/
			
			~normalMemoryLogic()
			{
			} 
	
			/**
			* set/unset auto delete for leafs (not used)
			*
			* @param autoDelete       true/false
			*
			*/
			
			void setAutoDelete(bool autoDelete = true)
			{
				m_autoDelete = autoDelete;
			}
			
			/**
			* read 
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
					left->read(adr,value);
				}
			}
			
			/**
			* write
			*
			* @param adr address
			* @param value value 
			*
			*/
			
			virtual void write(unsigned int adr,const DATA_T &value)
			{
				abstractMemoryAccess<DATA_T> *left =  abstractMemoryAccess<DATA_T>::getLeft();
			
				if(left)
				{
					left->write(adr,value);
				}
			}
			
				
			const char *getMemoryAccessClassName() { return "normalMemoryLogic"; };
				
	private:
			bool m_autoDelete;
};

}
}

#endif
