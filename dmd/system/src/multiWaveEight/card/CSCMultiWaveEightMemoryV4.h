/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
 ******************************************************************************
\file       MultiWaveEightMemoryV4.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-12-06 15:01:42 +0100 (Thu, 06 Dec 2007) $
\version    1.0
\par        $Revision: 3245 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

 ******************************************************************************
 */

#ifndef MULTIWAVE_CARD_MEMORY_V4_H
#define MULTIWAVE_CARD_MEMORY_V4_H

// mw

#include "CSCMultiWaveEightMemory.h"

// dmd


// testerbus

// std

#include <vector>
#include <string>
#include <map>

class  CSCMultiWaveEightCardMemoryV4 : public CSCMultiWaveEightCardMemory
{
	public:
		 CSCMultiWaveEightCardMemoryV4(multiwave::CSCMultiWaveCardPartsParamter_t *p);
		virtual ~ CSCMultiWaveEightCardMemoryV4();
								
		void initRegister();
		std::string className() { return " CSCMultiWaveEightCardMemoryV4"; }	

		virtual void upload(csc::UINT32 channel,csc::UINT32 *data,unsigned char *sync,std::string name,csc::UINT32 length,uintptr_t address = ULONG_MAX);

};  

#endif

