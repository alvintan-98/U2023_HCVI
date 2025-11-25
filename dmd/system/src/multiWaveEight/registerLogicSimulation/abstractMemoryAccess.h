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

#ifndef MSIM_ABSTRACTMEMORYACCESS_H 
#define MSIM_ABSTRACTMEMORYACCESS_H 

// mw

#include "CSCMultiWaveBrownies.h"

// stc

#include <stdlib.h>

// std

#include <vector>
#include <algorithm>
#include <sstream>
#include <typeinfo>

namespace multiwave
{
namespace memorysimulation
{

template <class DATA_T = unsigned int> class abstractMemoryAccess
{
	public:	 	
			/**
			* constructor
			*
			* @param left       read/write logic
			* @param right       read/write logic
			*
			*/
			
			abstractMemoryAccess(abstractMemoryAccess<DATA_T> *left,abstractMemoryAccess<DATA_T> *right = NULL)
			{
				m_left  = left;
				m_right = right;
			}

			/**
			* destructor
			*
			*/
				
			virtual ~abstractMemoryAccess()
			{
			}

			virtual const char *getMemoryAccessClassName() = 0;
				
			typedef std::vector<abstractMemoryAccess<DATA_T>*> abstractVector_t;
				
			/**
			* return all nodes left... right..
			*
			* @return node vector
			*
			*/
			
			abstractVector_t traverse()
			{
				abstractVector_t eVector;	// this
				abstractVector_t lVector;	// left
				abstractVector_t rVector;	// right
			
				if(getLeft())
				{
					lVector = getLeft()->traverse();
				}
				
				if(getRight())
				{
					rVector = getRight()->traverse();
				}
				
				eVector.push_back(this);
			
				multiwave::extended::vector_add<abstractMemoryAccess<DATA_T>*>(eVector,lVector);
				multiwave::extended::vector_add<abstractMemoryAccess<DATA_T>*>(eVector,rVector);  
			
				return eVector;
			}
				
			/**
			* return left logic
			*
			* @return left logic
			*
			*/
			
			abstractMemoryAccess<DATA_T> *getLeft()
			{
				return m_left;
			}
			
			/**
			* return right logic
			*
			* @return right logic
			*
			*/
			
			abstractMemoryAccess<DATA_T> *getRight()
			{
				return m_right;
			}
			
	
			virtual void read(unsigned int adr,  DATA_T &value) = 0;
			virtual void write(unsigned int adr, const DATA_T &value) = 0;
			
	private:

			abstractMemoryAccess<DATA_T> *m_left;
			abstractMemoryAccess<DATA_T> *m_right;
};

}
}

#endif

