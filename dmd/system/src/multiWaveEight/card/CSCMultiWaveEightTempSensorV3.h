/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightTempSensorV3.h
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

#ifndef CSC_MW_CARD_TEMP_SENSOR_V3_H
#define CSC_MW_CARD_TEMP_SENSOR_V3_H

// mw

#include "CSCMultiWaveEightTempSensor.h"


class CSCMultiWaveEightTempSensorV3 : public CSCMultiWaveEightTempSensor
{
	public:		CSCMultiWaveEightTempSensorV3(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightTempSensorV3();
						
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightTempSensorV3"; }
};

#endif
