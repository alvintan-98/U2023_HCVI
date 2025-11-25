//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCFormatLogicRAM.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          Jan, 27, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCFormatLogicRAM class represents the omni format logic RAM 
//                  with its 64 format logic.  This is a manager class that
//                  manages the format logic data.  The clients can store and 
//                  retrieve format logics, query the location of specific 
//                  formats
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   01/27/06 1.0	   hcai	   Created
//
//=============================================================================

#ifndef __CSCFORMATLOGICRAM_H__
#define __CSCFORMATLOGICRAM_H__

#include <map>
#include <string>
#include "CSCFormatLogic.h"
#include "rt_common.h"

class CSCFormatLogicRAM {
public:
  const static unsigned long FMT_LOGIC_RAM_SIZE = 64;
  typedef std::vector <CSCFormatLogic*> RAMIMAGE;
  typedef std::map <std::string, unsigned long> NAMETOPOSMAP;


  CSCFormatLogicRAM();
  ~CSCFormatLogicRAM();
  //Add a format logic object to the RAM,
  //The RAM will place the format logic and return the position
  //of the format logic
  //Return false if there is no space to add another format logic
  //Return true if operation successful
  bool addFmtLogic(CSCFormatLogic* fmt, unsigned long& position);
  //return the format logic at a specified position
  CSCFormatLogic* getFmtLogic(unsigned long position);

  //to support legacy formats, need to get format logic for 
  //the formats defined for previous version of software
  //and the its corresponding position in the RAM
  //CSCFormatLogic* getFmtLogic(RtTgFmt fmt, unsinged long& position);

  //loading the static format logic ram image used by legacy software
  //void initLegacy();

  friend std::ostream& operator<<(std::ostream& os,
                                  const CSCFormatLogicRAM& mySelf);
                               

private:
  RAMIMAGE m_tvecRAMImage;
  NAMETOPOSMAP m_tmapNameToPos;

};

#endif
