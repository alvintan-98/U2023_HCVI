/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightMemory.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-11-28 15:48:07 +0100 (Wed, 28 Nov 2007) $
\version    1.0
\par        $Revision: 3204 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_CARD_MEMORY_H
#define MULTIWAVE_CARD_MEMORY_H

// mw

#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"

// std

#include <cstdint>
#include <vector>
#include <string>
#include <map>
#include <limits.h> 

class CSCMultiWaveEightCardMemory : public CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardMemory(multiwave::CSCMultiWaveCardPartsParamter_t *p);
				virtual ~CSCMultiWaveEightCardMemory();
								
				void initRegister();
				void init();
				std::string className() { return "CSCMultiWaveEightCardMemory"; }	
				
				void reset();
				
				unsigned int alloc(csc::UINT32 signalId,unsigned int size,std::string name);
				bool free(csc::UINT32 signalId,std::string name);
				unsigned int getSizeOfMemory(csc::UINT32 channel);

				virtual void download(csc::UINT32 signalId,csc::UINT32 *data,unsigned char *sync,std::string name,csc::UINT32 length,uintptr_t address = ULONG_MAX);
				virtual void upload(csc::UINT32 channel,uint32_t *data,unsigned char *sync,std::string name,csc::UINT32 length,uintptr_t address = ULONG_MAX);
				csc::UINT32 getLengthOfWave(csc::UINT32 channel,std::string name);
				
				
				void measRamDataClk(csc::UINT32 channel,double &f);
	            void setMeasRamDataClk(csc::UINT32 signalId,double f);
};  

#endif

