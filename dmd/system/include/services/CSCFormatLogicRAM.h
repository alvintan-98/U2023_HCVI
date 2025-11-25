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

#include "CSCFormatLogic.h"
#include "DPIN96CardImp.h"


const static std::string FORMATLOGICFILE = "/FormatLogicRAM";
const static std::string RAMIMAGE_TAG = "RAM_Image";
const static std::string NAMETOPOSMAP_TAG = "NAME_TO_POSITION_MAP";


class CSCFormatLogicRAM {
public:
  const static unsigned int FMT_LOGIC_RAM_SIZE = 64;
  typedef std::vector <CSCFormatLogic*> RAMIMAGE;
  typedef std::map <std::string, unsigned int> NAMETOPOSMAP;
  typedef CSCFormatLogic* FORMATLOGICPTR;
  /*  enum CalValType{
    C_DL,
    C_DH,
    C_DZ,
    C_EL,
    C_EH,
    C_EM,
    C_EV,
    C_OW
    };*/
  static CSCFormatLogicRAM* getInstance();
  void clear();


  //loading the content of the formatlogic RAM to all signals on the
  //given board
  void loadAllPins(CSCDPIN96CardImp* Dpin96);


  bool empty();

  static unsigned int getFormatLogicRamSize ( ) { return FMT_LOGIC_RAM_SIZE; }

  void load(CSCInstrumentType* m_pInstrument, csc::SignalID m_SignalID);

  //Add a format logic object to the RAM,
  //The RAM will place the format logic and return the position
  //of the format logic
  //Return false if there is no space to add another format logic
  //Return true if operation successful
  bool addFmtLogic(FORMATLOGICPTR& fmt, unsigned int& position);
  //return the format logic at a specified position
  CSCFormatLogic* getFmtLogic(unsigned int position);
 
  
  void marshal(DOMDocument* doc, 
               DOMElement* parent, 
               void* pParam);
  
  void unmarshal(DOMElement* parent, 
                 float fileVer, 
                 void* pParam);
  
  const std::string& getHiCalValTypeName(unsigned int location);

  const std::string& getLowCalValTypeName(unsigned int location);

  friend std::ostream& operator<<(std::ostream& os,
                                  const CSCFormatLogicRAM& mySelf);
                               

private:
  //a static instance of the RAM object
  static CSCFormatLogicRAM* m_Instance;
  //This is used to track where the current openning position is
  //everytime a formatlogic is added, the cursor is updated.
  unsigned int m_uiCurrentPos;
  RAMIMAGE m_tvecRAMImage;
  NAMETOPOSMAP m_tmapNameToPos;
  //list of expect format indexes
  std::vector<unsigned int> m_tvecExpectFormats;
  //Constructor for the RAM
  CSCFormatLogicRAM();
  //copy constructor
  //CSCFormatLogicRAM(const CSCFormatLogicRAM& theOther);
  ~CSCFormatLogicRAM();
  
  void prepareRAMData(std::vector<csc::UINT32>& ram0Vec,
                      std::vector<csc::UINT32>& ram1Vec);

  //fill up the list of expect formats, this is done
  //during load time to prepare for the runtime
  void fillExpectFormatList();

};

#endif
