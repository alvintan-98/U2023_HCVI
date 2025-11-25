#pragma once
//
//**************************************************************
//
//  $Workfile:   CSCDps16Eeprom.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:    
//
//
//--------------------------------------------------------------
#ifndef __CSC_DPS16_EEPRM_H__
#define __CSC_DPS16_EEPRM_H__


#include "Dps16OpRegDef.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

static const int dpsEepromSegmentSize = 128;

class CSCDps16Eeprom {

  public :

  CSCDps16Eeprom(csc::UINT32 slot);

  void waitForEepromWriteToBeDone( );

  void enableEepromForDataWrite ( );

  unsigned int readWord ( unsigned int eePromIndex );

  void readFromEeprom ( std::vector<unsigned int>& data,
			unsigned int startAddress, int numberOfBytes );

  bool writeToEeprom ( const std::vector<unsigned int>& data, unsigned int startAddress,
		        bool validate = true );

  bool writeToEeprom ( const std::map<unsigned int, unsigned int>& data, 
		       unsigned int offset = 0, bool validate = true );


 private:

  unsigned int toDpsBrdCalEpromAdrs ( unsigned int eepromIndex )  {
    return (dps16::calEEPROMStartAdd + (eepromIndex * dps16::dpsMemAddrInc));
  }

 protected:


  const std::vector<unsigned int>& padEepromData ( const std::vector<unsigned int>& userData,
					     std::vector<unsigned int>& padedData,
					     unsigned int& startAddress);

  void writeWord ( unsigned int eePromIndex, unsigned int data );

  void writeWordToReg ( unsigned int regAddress, unsigned  int data );

  bool validEepromWrite ( const std::vector<unsigned int>& data, 
			  int dataVectorStartIndex, int numberOfData,
			  unsigned int startAddress  );



  bool writeOneSegmentToEeprom ( const std::vector<unsigned int>& userData, int vectorIndex,
				 unsigned int startAddress,
				 bool validate );

  void askDpsToHoldOffWritesAndBufferTheData ( );

  void askDpsToWriteTheBufferedData ( );

 protected:
  csc::UINT32        	m_slot;

  LTXC::Core::InstrumentInfo const *m_pInstInfo;
  LTXC::Core::RegisterBus & m_dmdBus;

  int			m_writeDelay;

 private:
  CSCDps16Eeprom ( ) ;
  
};

#endif // __CSC_DPS16_EEPRM_H__
