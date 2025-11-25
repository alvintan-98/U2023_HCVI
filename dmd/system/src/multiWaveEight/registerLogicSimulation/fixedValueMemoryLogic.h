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
\par        $Date: 2007-01-17 10:22:38 +0100 (Wed, 17 Jan 2007) $
\version    1.0
\par        $Revision: 1290 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MSIM_FIXEDVALUEMEMORYLOGIC_H 
#define MSIM_FIXEDVALUEMEMORYLOGIC_H 

#include "abstractMemoryAccess.h"

namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class fixedValueMemoryLogic : public abstractMemoryAccess<DATA_T>
{
	public:		/**
				* constructor
				*
				* @param fixedValue       fixed value for read
				*
				*/
				
 				fixedValueMemoryLogic(DATA_T fixedValue) : abstractMemoryAccess<DATA_T>(NULL,NULL)
				{
					m_fixedValue = fixedValue;
				}

				/**
				* destructor
				*
				*/

				virtual ~fixedValueMemoryLogic()
				{
				}
				
				/**
				* retrun fixed value
				*
				* @return fixed value 
				*
				*/
				
				DATA_T getFixedValue()
				{
					return m_fixedValue;	
				}
				
				const char *getMemoryAccessClassName() { return "fixedValueMemoryLogic"; };

				/**
				* read ever fixed value
				*
				* @param address (ignored)
				* @param value retrun ever fixed value 
				*
				*/
				
				virtual void read(unsigned int adr,DATA_T &value)
				{
					value = m_fixedValue;
				}

				/**
				* write nothing
				*
				* @param address (ignored)
				* @param value   (ignored)
				*
				*/
				
				virtual void write(unsigned int adr,const DATA_T &value)
				{
				}
				
				DATA_T m_fixedValue;
};

}
}

#endif
