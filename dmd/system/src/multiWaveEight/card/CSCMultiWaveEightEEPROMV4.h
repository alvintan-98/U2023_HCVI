/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightEEPROM.h
\par        Project:
               Multiwave
\brief      imp
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_EIGHT_EPROM_V4_H
#define CSC_MULTIWAVE_EIGHT_EPROM_V4_H

#include "CSCMultiWaveEightEEPROMV3.h"

// class

class CSCMultiWaveEightEepromV4 : public CSCMultiWaveEightEepromV3
{
	public:	  	CSCMultiWaveEightEepromV4(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightEepromV4();
				
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightEepromV4"; }	

};

#endif
