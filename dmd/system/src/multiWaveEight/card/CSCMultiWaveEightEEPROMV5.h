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

#ifndef CSC_MULTIWAVE_EIGHT_EPROM_V5_H
#define CSC_MULTIWAVE_EIGHT_EPROM_V5_H

#include "CSCMultiWaveEightEEPROMV4.h"

// class

class CSCMultiWaveEightEepromV5 : public CSCMultiWaveEightEepromV4
{
	public:	  	CSCMultiWaveEightEepromV5(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightEepromV5();
				
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightEepromV5"; }	

};

#endif
