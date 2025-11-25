#ifndef __CSCFORMATLOGICMANAGER_H__
#define __CSCFORMATLOGICMANAGER_H__

//****************************************************************************
//
//   Revision Information:
//
//
//****************************************************************************
//
//   $Workfile: CSCOmniFormatLogicManager.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          Sep, 28, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCOmniFormatLogicManager class managers the looking up of
//                  an omni format logic.  It creates different format logic 
//                  objects for its clients 
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   09/28/06 1.0	   hcai	   Created
//
//=============================================================================


#include "CSCFormatLogic.h"
#include "system/include/common/XMLSerializer.h"
const char DATA_0         = '0';
const char DATA_1         = '1';
//const static char DATA_x         = 'x';
const char DATA_x         = 'x';
const char DATA_PRE_DRIVE = 'd';
const char DATA_PRE_HZ    = 'z';

class CSCFormatLogicManager{
public:
  typedef std::map < std::string, CSCFormatLogic* > NAME_TO_FORMAT_LOGIC; 


  static CSCFormatLogicManager* getInstance();

  //const std::string LOOKUP_TABLE_FILE = "FmtLookUpFile";
  //look up the format logic by the list of events in the form of a string
  //This function will process the string by removing redundant events,
  //alphabetize them
  //return a NULL pointer '0' if the Format logic is not found
  CSCFormatLogic* getFormat(const std::string& events) const;


  friend std::ostream& operator<<(std::ostream& os, 
                                  const CSCFormatLogicManager& mySelf);
  

private:
  static CSCFormatLogicManager* m_Instance;
  //The depository of format logic definitions
  NAME_TO_FORMAT_LOGIC m_tmapFormatLogicBank;
  CSCFormatLogicManager();
  ~CSCFormatLogicManager();
};



#endif
