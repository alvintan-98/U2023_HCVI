/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightTempSensorV5.h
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

#ifndef CSC_MW_CARD_TEMP_SENSOR_V5_H
#define CSC_MW_CARD_TEMP_SENSOR_V5_H

// mw

#include "CSCMultiWaveEightTempSensorV4.h"


class CSCMultiWaveEightTempSensorV5 : public CSCMultiWaveEightTempSensorV4
{
	public:		CSCMultiWaveEightTempSensorV5(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightTempSensorV5();
						
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightTempSensorV5"; }
};

#endif
