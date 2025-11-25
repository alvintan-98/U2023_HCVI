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

#ifndef MSIM_BICORMEMORYLOGIC_H 
#define MSIM_BICORMEMORYLOGIC_H 

#include "abstractMemoryAccess.h"

namespace multiwave
{
namespace memorysimulation
{
          
template <class DATA_T = unsigned int> class bicorMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:	/**
			* constructor
			*
			* @param left       read/write logic
			*
			*/	
	
			bicorMemoryLogic(abstractMemoryAccess<DATA_T> *left) : abstractMemoryAccess<DATA_T>(left,NULL)
			{
			}
			
			/**
			* destructor
			*
			*/
			
			virtual ~bicorMemoryLogic()
			{
			}
				
			const char *getMemoryAccessClassName() { return "bicorMemoryLogic"; };
                        
			/**
			* read 
			*
			* @param address address
			* @param value  return value (upper 16 bit are cleared)
			*
			*/
		
			virtual void read(unsigned int adr,DATA_T &value)
			{
				abstractMemoryAccess<DATA_T> *left = abstractMemoryAccess<DATA_T>::getLeft();
			
				if(left)
				{
					left->read(adr,value);
					value &= 0xffff; 			// remove hi16
				}
			}

			/**
			* lear lower 16 bit of readed data with upper 16 bit of value and or lower 16 bit to value clear
			*
			* @param address address
			* @param value   value
			*
			*/
			
			virtual void write(unsigned int adr,const DATA_T &value)
			{
				abstractMemoryAccess<DATA_T> *left = abstractMemoryAccess<DATA_T>::getLeft();
			
				if(left)
				{
					DATA_T v;
					left->read(adr,v);
					
					v = v & ~(value >> 16);		// clear
					v = v | (value & 0xffff);	// set
					v = v & 0xffff;				// remove hi16
					
					left->write(adr,v);
				}
			}      
};

}
}

#endif
