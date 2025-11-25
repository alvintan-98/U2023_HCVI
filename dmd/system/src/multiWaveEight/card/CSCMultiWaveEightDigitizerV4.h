/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightDigitizerV2.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_DIGITIZER_V4_H
#define MULTIWAVE_8_CARD_DIGITIZER_V4_H

#include "CSCMultiWaveEightDigitizerV3.h"
 
class CSCMultiWaveEightCardDigitizerV4 : public CSCMultiWaveEightCardDigitizerV3
{
	public:
				CSCMultiWaveEightCardDigitizerV4(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDigitizerV4();
				
				virtual double lfEnumToVoltage(multiwave::digitizer::lf::range_t range,bool *isOk);
                virtual double hfEnumToVoltage(multiwave::digitizer::hf::range_t range,bool *isOk);
				
				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardDigitizerV4"; }	
};

#endif

