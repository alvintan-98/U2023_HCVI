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

#ifndef CSC_MULTIWAVE_EIGHT_EPROM_V3_H
#define CSC_MULTIWAVE_EIGHT_EPROM_V3_H

#include "CSCMultiWaveEightEEPROM.h"
#include "CSCMultiWaveEightCardRegister.h"

// std

#include <map>

// class

class CSCMultiWaveEightEepromV3 : public CSCMultiWaveEightEeprom
{
	public:	  	CSCMultiWaveEightEepromV3(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightEepromV3();
				
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightEepromV3"; }
				
	protected:	virtual void checkRegisters();
                virtual void testRegister(multiwave::mw_register_t	&);
				
	private:
				std::map<unsigned int,multiwave::mw_register_t>	m_checkRegisterMap;
};

#endif
