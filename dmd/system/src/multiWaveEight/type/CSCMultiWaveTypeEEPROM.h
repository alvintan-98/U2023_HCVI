/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypeEEPROM.h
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

#ifndef MULTIWAVE_TYPE_8_EEPROM_H
#define MULTIWAVE_TYPE_8_EEPROM_H

// dmd

#include "CSCBasicTypes.h"

// mw

#include "CSCMultiWaveEEPROMTypes.h"

// class

class CSCMultiWaveType;

class CSCMultiWaveTypeEEPROM
{
	public:
			CSCMultiWaveTypeEEPROM(CSCMultiWaveType *);
			~CSCMultiWaveTypeEEPROM();
			void writeBufferd(csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 value);
			void flushBuffer(csc::UINT32 signalId);
			
			bool read(csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 &value);
			void setCalFlags(csc::UINT32 signalId,const multiwave::eeprom::storeFlags_t &);
			void getCalFlags(csc::UINT32 signalId,multiwave::eeprom::storeFlags_t &);

			void setBoardInformation(csc::UINT32 signalId,multiwave::eeprom::boardInformations_t);
			void getBoardInformation(csc::UINT32 signalId,multiwave::eeprom::boardInformations_t &);
			
	private:
		
			CSCMultiWaveType *m_type;
};

#endif

