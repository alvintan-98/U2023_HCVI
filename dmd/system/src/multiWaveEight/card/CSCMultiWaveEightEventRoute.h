/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightEventRoute.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-08-20 17:52:39 +0200 (Mon, 20 Aug 2007) $
\version    1.0
\par        $Revision: 2421 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_CARD_EVENT_ROUTE_H
#define CSC_MW_CARD_EVENT_ROUTE_H

#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// class

class CSCMultiWaveEightCardEventRoute : public CSCMultiWaveCardParts
{
	public:		CSCMultiWaveEightCardEventRoute(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardEventRoute();
						
				virtual void initRegister();
				virtual void init();
				
				std::string className() { return "CSCMultiWaveEightCardEventRoute"; }
				
				virtual void setSource(unsigned int channel,unsigned int line,CSC::DMD::CSCEventType sourceType);
  virtual void setDestination(unsigned int channel, unsigned int line, CSC::DMD::CSCEventType destType, bool isUnset = false);
				virtual void clear();
				
				// debug
				
				virtual void setLineDriver(csc::UINT32 signalId,unsigned int line,bool enable);
				virtual void enableLineDriver(csc::UINT32 signalId,unsigned int line,bool enable);

};

#endif
