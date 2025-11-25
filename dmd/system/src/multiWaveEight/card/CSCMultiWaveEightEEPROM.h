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

#ifndef CSC_MULTIWAVE_EIGHT_EPROM_H
#define CSC_MULTIWAVE_EIGHT_EPROM_H

#include "CSCMultiWaveEightParts.h"
#include "CSCMultiWaveEEPROMTools.h"
#include <vector>

// dmd

#include "CSCBasicTypes.h"

// mw

#include "CSCMultiWaveEEPROMTypes.h"

// class

class CSCMultiWaveEightEeprom : public CSCMultiWaveCardParts, public multiwave::eeprom::hardAccessAbstract<csc::UINT32>
{
	public:	  	CSCMultiWaveEightEeprom(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightEeprom();
				// instrument
				
				void writeBufferd(csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 value);
				void flushBuffer(csc::UINT32 signalId);
				
				bool read(csc::UINT32 channel,csc::UINT32 adr,csc::UINT32 &value);

				//
				
				csc::UINT32	getChannelOffset();
				
				virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightEeprom"; }	
				
				// crc 16
				
				virtual unsigned short readEEPROM_CRC16(csc::UINT32 signalId);
				virtual void writeEEPROM_CRC16(csc::UINT32 signalId,unsigned short);
				virtual unsigned short calculateEEPROM_CRC16(csc::UINT32 signalId);
				
				// cal flags
				
                virtual void setCalFlags(csc::UINT32 signalId,const multiwave::eeprom::storeFlags_t &);
				virtual void clearCalFlags(csc::UINT32 signalId);
				virtual void getCalFlags(csc::UINT32 channel,multiwave::eeprom::storeFlags_t &);
				
				// resistors
				
				virtual void setCalResistor(csc::UINT32 signalId,csc::UINT32 pos,const csc::UINT32 &value);
				virtual void getCalResistor(csc::UINT32 channel,csc::UINT32 pos,csc::UINT32 &value);

				// 
				
				
				
				virtual void setBoardInformation(csc::UINT32 signalId,multiwave::eeprom::boardInformations_t);
				virtual void getBoardInformation(csc::UINT32 channel,multiwave::eeprom::boardInformations_t &);
				
				// never call
				
				bool hardRead(unsigned int adr,csc::UINT32 &data);
				bool hardWrite(unsigned int adr,csc::UINT32 data);
				bool hardBlockWriteToEEPROM(unsigned int adr,unsigned int value);
				
				// real access
	protected:
                multiwave::eeprom::writeCache<csc::UINT32>		*m_writeCache;
				
				bool checkAdr(csc::UINT32 adr);
				
				static const csc::UINT32 mc_channelOffset = 512;

};

#endif
