/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightTempSensor.h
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

#ifndef CSC_MW_CARD_TEMP_SENSOR_H
#define CSC_MW_CARD_TEMP_SENSOR_H

// mw

#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"

// class

class CSCMultiWaveEightTempSensor : public CSCMultiWaveCardParts
{
	public:		CSCMultiWaveEightTempSensor(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightTempSensor();
						
				virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightTempSensor"; }
				
				double getTemperature(csc::UINT32 signalId,signed int sensorId);	
};

#endif
