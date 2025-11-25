/*************************************************************************\
* (c) Copyright 2024-    , Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypePmuV8.h
\par        Project:
               Multiwave
\brief      pmu
\author     Vincent Tien
\par        $Date: 2024-12-04 08:45:00 +0800 (Wed, 04 Dec 2024) $
\version    1.0
\par        $Revision: 3617 $
\par        $Source:   $
\par        $Header:   $


Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_CARD_PMU_V8_H
#define MULTIWAVE_8_CARD_PMU_V8_H

#include "CSCMultiWaveEightCardPmuV7.h"

class CSCMultiWaveEightCardPmuV8 : public CSCMultiWaveEightCardPmuV7
{
public:
	CSCMultiWaveEightCardPmuV8(multiwave::CSCMultiWaveCardPartsParamter_t *);
	virtual ~CSCMultiWaveEightCardPmuV8();

	void initRegister();
	std::string className() { return "CSCMultiWaveEightCardPmuV8"; }

protected:
	virtual bool pollMeas(csc::UINT32 channel,csc::UINT32 count);
};
#endif
