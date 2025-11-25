//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 10/11/05 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CommonCalibrationData.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Oct, 11, 2005
//
//   Author:        Hanna Cai
//
//   Description:   CalibrationHeader contains header information that can be 
//                  used for differnt kinds of calibration on various instruments
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/11/05 1.0	   hcai	   Created
//
//=============================================================================

#include <assert.h>
#include "CalibrationHeader.h"

#include <cstring>

using namespace std;


CalibrationHeader::CalibrationHeader(csc::UINT32 count,
                                     csc::UINT16* data){
  setHeaderInfo(count, data);
}

CalibrationHeader::CalibrationHeader(){
  unsigned int i;
  //reading the date from the system clock
  //and write it to the structure
  
  //reading the version number and 
  //revision number

  //fill out the rest of the entry with 0s
  unsigned int numFillerEntry = CALHEADERSIZE - m_tvecHeaderInfo.size();

  for(i = 0; i<numFillerEntry; i++){
    m_tvecHeaderInfo.push_back(0);
  }
  //make sure the number of data written takes the 
  //entire size of the header block
  assert(m_tvecHeaderInfo.size() == CALHEADERSIZE);

  //write in the valid bit so the system will
  //recognize a valid cal data in the EEPROM
  m_tvecHeaderInfo[CALVALIDFLAGADDRESS] = CALVALIDFLAG;
}


void
CalibrationHeader::getHeaderInfo(csc::UINT32 count,
                                 csc::UINT16* data){

  assert(count == CALHEADERSIZE);
  //multiply by 2 because the size is in unit of words
  //whereas memcpy expect unit of bytes
  memcpy(data, &m_tvecHeaderInfo[0], CALHEADERSIZE*2);
}

void
CalibrationHeader::setHeaderInfo(csc::UINT32 count,
                                 csc::UINT16* data){
  unsigned int i;
  char* currentPos = (char*)data;
  m_tvecHeaderInfo.clear();
  //read out the year
  memcpy(&m_year, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_year);
  //month
  memcpy(&m_month, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_month);
 
  //day
  memcpy(&m_day, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_day);

  //hour
  memcpy(&m_hour, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_hour);

  //minute
  memcpy(&m_minute, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_minute);

  //second
  memcpy(&m_second, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_second);

  //serialNum
  memcpy(&m_serialNum, currentPos, 4);
  csc::UINT16 serialNum_low;
  csc::UINT16 serialNum_high;
  memcpy(&serialNum_low, currentPos, 2);
  currentPos += 2;
  memcpy(&serialNum_high, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(serialNum_low);
  m_tvecHeaderInfo.push_back(serialNum_high);

  //majorCalRev
  memcpy(&m_majorCalRev, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_majorCalRev);

  //minorCalRev
  memcpy(&m_minorCalRev, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_minorCalRev);

  //majorSWRev
  memcpy(&m_majorSWRev, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_majorSWRev);

  //minorSWRev
  memcpy(&m_minorSWRev, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_minorSWRev);

  //buildSWRev
  memcpy(&m_buildSWRev, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_buildSWRev);

  //cal Method
  memcpy(&m_CalMethod, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_CalMethod);

  //valid flag
  memcpy(&m_ValidFlag, currentPos, 2);
  currentPos += 2;
  m_tvecHeaderInfo.push_back(m_ValidFlag);

  //fill out the rest of the entry with 0s
  unsigned int numFillerEntry = CALHEADERSIZE - m_tvecHeaderInfo.size();

  for(i = 0; i<numFillerEntry; i++){
    m_tvecHeaderInfo.push_back(0);
  }
  //make sure the number of data written takes the 
  //entire size of the header block
  assert(m_tvecHeaderInfo.size() == CALHEADERSIZE);
}

void
CalibrationHeader::display(){


}
