//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 10/06/05 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: Dpin96VernierCalibrationEEPROMIO.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Oct, 06, 2005
//
//   Author:        Hanna Cai
//
//   Description:   Dpin96VernierCalibrationEEPROMIO class can be used to access
//                  vernier calibration data from and to persistency in the 
//                  EEPROM
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/06/05 1.0	   hcai	   Created
//
//=============================================================================

#include "Dpin96VernierCalibrationEEPROMIO.h"
#include "CDPIN96EEPROM.h"  //needed to access the EEPROM hardware
#include "CalibrationHeader.h"

using namespace std;
using namespace csc;

csc::UINT32 Dpin96VernierCalibrationEEPROMIO::m_uiStartAddress = 0x310000;
csc::UINT32 Dpin96VernierCalibrationEEPROMIO::m_uiTotalData = 0x40000;

void
Dpin96VernierCalibrationEEPROMIO::load(unsigned int slot, Dpin96VernierCalData& calData)
{
  //First instantiate a EEPROM access object
  CSCDPIN96EEPROM* pEEPROM = new CSCDPIN96EEPROM(slot);
  Dpin96VernierCalData::VernierCodeArray oneSetOfCalData;
  char* currentPos = 0;
  UINT32 singleVernierCode = 0;
  unsigned int channel, code;
  //Dpin96VernierCalData::TEGNUM TG;
  unsigned int TG;
  //Dpin96VernierCalData::TGTYPE TGTYPE;
  unsigned int TGTYPE;

  //Read out 4 sectors of data
  //allocate the memory needed to read in 4 sectors of 
  //data
  csc::UINT16* data = new csc::UINT16[m_uiTotalData];
  //read them out from the EEPROM
  pEEPROM->readEEPROMBlock(m_uiStartAddress, 
                           m_uiTotalData,
                           data);

  //let the header file read out it's info
  CalibrationHeader* pHeader = new CalibrationHeader(CALHEADERSIZE,
                                                     data);
  //for debugging purposes
  pHeader->display();

  //forward to the data portion
  currentPos = (char*)data + CALHEADERSIZE*2;  
  
  //write the data into the vernier cal data object
  for(channel = 0; channel < ChannelPerBroad; channel++){
    for(TG = static_cast<unsigned int>(Dpin96VernierCalData::TG_BEGIN); 
        TG < static_cast<unsigned int>(Dpin96VernierCalData::MAXTGNUM);
        TG++){
      for(TGTYPE = static_cast<unsigned int>(Dpin96VernierCalData::TGTYPE_BEGIN);
          TGTYPE < static_cast<unsigned int>(Dpin96VernierCalData::MAXTGTYPE);
          TGTYPE++){
        //read out a set of the calcode
        for(code = 0; code < VernierCodePerTG; code++){
          //read out the value stored at each vernier code
          //position
          memcpy(&singleVernierCode, currentPos, 4);
          oneSetOfCalData.push_back(singleVernierCode);
          currentPos += 4;
        }
        calData.setCalData(channel, 
                           static_cast<Dpin96VernierCalData::TEGNUM>(TG), 
                           static_cast<Dpin96VernierCalData::TGTYPE>(TGTYPE), 
                           oneSetOfCalData);
        //clear out the list
        oneSetOfCalData.clear();
      }
    }
  }

  //delete all the memories allocated
  delete pHeader;
  delete [] data;
  delete pEEPROM;
}

void Dpin96VernierCalibrationEEPROMIO::unload(unsigned int slot, const Dpin96VernierCalData& calData)
{
  CSCDPIN96EEPROM* pEEPROM = new CSCDPIN96EEPROM(slot);
  Dpin96VernierCalData::VernierCodeArray oneSetOfCalData;
  unsigned int channel, code;
  //Dpin96VernierCalData::TEGNUM TG;
  unsigned int TG;
  //Dpin96VernierCalData::TGTYPE TGTYPE;
  unsigned int TGTYPE;

  //This will instantiate a header object to
  //the header object will fill in all the current 
  //data
  CalibrationHeader* pHeader = new CalibrationHeader();
  csc::UINT16* data = new csc::UINT16[m_uiTotalData];
  
  pHeader->getHeaderInfo(CALHEADERSIZE, data);
  char *currentPos = (char*)data + CALHEADERSIZE*2;
  
  //pack up the vernier calibration data
  for(channel = 0; channel < ChannelPerBroad; channel++){
    for(TG = static_cast<unsigned int>(Dpin96VernierCalData::TG_BEGIN); 
        TG < static_cast<unsigned int>(Dpin96VernierCalData::MAXTGNUM);
        TG++){
      for(TGTYPE = static_cast<unsigned int>(Dpin96VernierCalData::TGTYPE_BEGIN);
          TGTYPE < static_cast<unsigned int>(Dpin96VernierCalData::MAXTGTYPE);
          TGTYPE++){
        //This function will clear the oneSetOfCalData vector
        calData.getCalData(channel, 
                           static_cast<Dpin96VernierCalData::TEGNUM>(TG), 
                           static_cast<Dpin96VernierCalData::TGTYPE>(TGTYPE), 
                           oneSetOfCalData);
        //read out a set of the calcode
        for(code = 0; code < VernierCodePerTG; code++){
          //write out the calibration data at each location
          //of the cal data vector onto the memory block
          memcpy(currentPos, &oneSetOfCalData[code], 4);
          currentPos += 4;
        }
      }
    }
  }

  //write the data block into the EEPROM
  pEEPROM->writeEEPROMBlock(m_uiStartAddress, m_uiTotalData, data);

  //all done, delete all the memory allocated
  delete pEEPROM;
  delete [] data;
  delete pHeader;
}

bool Dpin96VernierCalibrationEEPROMIO::isCalValid(unsigned int slot)
{
  // check to see if the cal data is valid by checking
  // the if there is any valid info in the header
  CSCDPIN96EEPROM* pEEPROM = new CSCDPIN96EEPROM(slot);
  csc::UINT32 CalValidAddress = m_uiStartAddress + CALVALIDFLAGADDRESS;
  csc::UINT16 valid = pEEPROM->readEEPROMData(CalValidAddress);
  delete pEEPROM;

  //compare the valid flag read back to the 

  return (valid == CALVALIDFLAG);
}
