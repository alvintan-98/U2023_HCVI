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
//   $Workfile: CommonCalibrationData.h $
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

#include "CSCBasicTypes.h"
#include <vector>

//header size in words(or 2 byte chunks), has to be greater
//than the actual size of memory that the header
//needs
const csc::UINT32 CALHEADERSIZE = 30;
//placing the flag at the 25th address,
//each address is 2 bytes each, this 
//has to be greater than the actual size
//needed for the header info and less than
//the size of total size of the header  
const csc::UINT32 CALVALIDFLAGADDRESS = 14;

const csc::UINT16 CALVALIDFLAG = 7; 

//template <typename ValueType = csc::UINT16 >
class CalibrationHeader {
public:
  //instantiating a date object with raw data
  CalibrationHeader(csc::UINT32 count,
                    csc::UINT16* data);
  
  //instantiating a date object with the current
  //date, the version and the host name and other
  //information that can be queried.
  CalibrationHeader();

  //return the address of valid flag
  csc::UINT32 getValidFlagAddress();

#if 0
  //get the size of data containing the header
  //block in byte
  static csc::UINT32 getSize();

  void getCurrentDate(csc::UINT32 count,
                      csc::UINT16* data);
  
  void getDate(csc::UINT32 count,
               csc::UINT16* data);
  
  void setDate(csc::UINT32 count,
               csc::UINT16* data);
  
  void getDate(csc::UINT16& year,
               csc::UINT16& month,
               csc::UINT16& day,
               csc::UINT16& hour,
               csc::UINT16& minute,
               csc::UINT16& second);
  
  csc::UINT32 getSerialNum();
  
  void setSerialNum(csc::UINT32 num);
  
  void getCalRev(csc::UINT16& major,
                 csc::UINT16& minor);

  void setCalRev(csc::UINT16 major,
                 csc::UINT16 minor);

  void getSWRev(csc::UINT16& major,
                csc::UINT16& minor,
                csc::UINT16& build);

  void setSWRev(csc::UINT16 major,
                csc::UINT16 minor,
                csc::UINT16 build);
  
  void getMethod(csc::UINT16& data);
  
  void setMethod(csc::UINT16 data);
#endif

  void getHeaderInfo(csc::UINT32 count,
                     csc::UINT16* data);

  void setHeaderInfo(csc::UINT32 count,
                     csc::UINT16* data);

  void display();

private:
  // This is the date portion
  // of the calibration header
  csc::UINT16 m_year;
  csc::UINT16 m_month;
  csc::UINT16 m_day;
  csc::UINT16 m_hour;
  csc::UINT16 m_minute;
  csc::UINT16 m_second;

  // This is the serial number of
  // the board that the calibration
  // is done for 
  csc::UINT32 m_serialNum;

  // This is the calibration revision
  // number
  csc::UINT16 m_majorCalRev;
  csc::UINT16 m_minorCalRev;

  // This is the Software revision number
  csc::UINT16 m_majorSWRev;
  csc::UINT16 m_minorSWRev;
  csc::UINT16 m_buildSWRev;

  // This is the method which is used to do this 
  // calibration
  csc::UINT16 m_CalMethod;

  //The value that indicate where the caldate
  //is valid
  csc::UINT16 m_ValidFlag;

  //The packaged date data
  std::vector < csc::UINT16 > m_tvecHeaderInfo;
};
