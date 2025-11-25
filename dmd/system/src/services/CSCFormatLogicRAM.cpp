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
//   $Workfile: CSCFormatLogicRAM.cpp $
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

#include "CSCFormatLogicRAM.h"
#include "CSCRtomResources.h"


using namespace std;
CSCFormatLogicRAM* CSCFormatLogicRAM::m_Instance = 0;

CSCFormatLogicRAM::CSCFormatLogicRAM(){
  unsigned int i;
  //leave space for the formats
  m_tvecRAMImage.reserve(FMT_LOGIC_RAM_SIZE);
  for(i = 0; i< FMT_LOGIC_RAM_SIZE; i++){
    //add the empty entry into the RAM table
    m_tvecRAMImage.push_back(0);
  }
  m_uiCurrentPos = 0;
}

CSCFormatLogicRAM*
CSCFormatLogicRAM::getInstance(){
  if(m_Instance == 0){
    m_Instance = new CSCFormatLogicRAM();
  }
  return m_Instance;
}

CSCFormatLogicRAM::~CSCFormatLogicRAM(){
  RAMIMAGE::iterator pos;
  //CSCFormatLogicRAM does not create the objects,
  //but it takes over the ownership of the object
  //and destroys when done
  for(pos = m_tvecRAMImage.begin();
      pos != m_tvecRAMImage.end();
      ++pos){
    if(*pos != 0){
      delete *pos;
    }
  }
  m_tvecRAMImage.clear();
  m_tmapNameToPos.clear();
  m_uiCurrentPos = 0;
}

bool
CSCFormatLogicRAM::addFmtLogic(FORMATLOGICPTR& fmt, 
                               unsigned int& position){
  unsigned int i;
  NAMETOPOSMAP::iterator posIter;
  //make sure that the format is settled
  assert(fmt->isSettled());
  //check to see if the format has already been
  //added 
  if((posIter = m_tmapNameToPos.find(fmt->getName()))
     == m_tmapNameToPos.end()){
    //cannot find this format, add it to the map 
    //find the first free space
    for(i = m_uiCurrentPos; i < FMT_LOGIC_RAM_SIZE; i++){
      if(m_tvecRAMImage[i] == 0){
        //add the format there and return 
        m_tvecRAMImage[i] = fmt;
        position = i;
        fmt->setIndex(i);
        //also add the entry into the look up map
        m_tmapNameToPos.insert(make_pair(fmt->getName(), i));
        m_uiCurrentPos = i;
        return true;
      }
    }
    //do not have any space for this format
    return false;
  }else{
    //make sure the format with the same name also 
    //have the same content
    assert(*fmt == *(m_tvecRAMImage[posIter->second]));
    //to manage the memory, destroy the
    //created memory, since it is not added to the map
    if(fmt != m_tvecRAMImage[posIter->second]){
      delete fmt;
      fmt = m_tvecRAMImage[posIter->second];
    }
    position = posIter->second;
    return true;
  }
}

CSCFormatLogic* 
CSCFormatLogicRAM::getFmtLogic(unsigned int position){ 
  return m_tvecRAMImage[position];
}


const std::string&
CSCFormatLogicRAM::getHiCalValTypeName(unsigned int location ) {

  static std::string emptyString;

  CSCFormatLogic* pFormat;
  if((pFormat = getFmtLogic(location)) == 0){
    //format not found at the location
    return emptyString;
  }else{
      return pFormat->getHiCalValTypeName( );
  }
}
const std::string&
CSCFormatLogicRAM::getLowCalValTypeName(unsigned int location ) {

  static std::string emptyString;

  CSCFormatLogic* pFormat;
  if((pFormat = getFmtLogic(location)) == 0){
    //format not found at the location
    return emptyString;
  }else{
      return pFormat->getLowCalValTypeName( );
  }
}

bool
CSCFormatLogicRAM::empty(){
  if(m_tmapNameToPos.empty()){
    return true;
  }else{
    return false;
  }
}

void
CSCFormatLogicRAM::clear(){
  RAMIMAGE::iterator ramIter;
  //need to release all the formatlogic objects that are 
  //kept in the ram
  for(ramIter = m_tvecRAMImage.begin();
      ramIter != m_tvecRAMImage.end();
      ++ramIter){
    if(*ramIter != 0){
      delete (*ramIter);
      *ramIter = 0;
    }
  }
  //clear the list
  m_tmapNameToPos.clear();
  m_tvecExpectFormats.clear();
  m_uiCurrentPos = 0;
}


ostream&
operator<<(ostream& os, const CSCFormatLogicRAM& mySelf){
  CSCFormatLogicRAM::RAMIMAGE::const_iterator pos;
  CSCFormatLogicRAM::NAMETOPOSMAP::const_iterator lutPos;
  unsigned int i = 0;
  os << "CSCFormatLogicRAM>>>>>>>>>>>>>>>>>>>>>>>>>>>" << endl;
  os << "Cursor position at " << mySelf.m_uiCurrentPos << endl;
  for(pos = mySelf.m_tvecRAMImage.begin();
      pos !=  mySelf.m_tvecRAMImage.end();
      ++pos){
    os << "Position: " << i << endl;
    if(*pos != 0){
      os << *(*pos) << endl;
    }else{
      os << "NO ENTRY" << endl;
    }
    i++;
  }
  os << endl;
  for(lutPos =  mySelf.m_tmapNameToPos.begin();
      lutPos != mySelf.m_tmapNameToPos.end();
      ++lutPos){
    os << lutPos->first << " =====> " << lutPos->second << endl; 
  }
  return os; 
}


void 
CSCFormatLogicRAM::prepareRAMData(std::vector<csc::UINT32>& ram0Vec,
                                  std::vector<csc::UINT32>& ram1Vec){
  unsigned int position ;
  csc::UINT32  ram0, ram1 ;
  ram0Vec.clear();
  ram1Vec.clear();
  ram0Vec.reserve(FMT_LOGIC_RAM_SIZE);
  ram1Vec.reserve(FMT_LOGIC_RAM_SIZE);
  
  for ( position = 0 ; position < m_tvecRAMImage.size() ; position++ ) {
    if ( m_tvecRAMImage.at(position) == 0 ) break ;
    m_tvecRAMImage.at(position)->getRam0Ram1(ram0, ram1 );
    m_tvecRAMImage.at(position)->setIndex(position);
    ram0Vec.push_back(ram0);
    ram1Vec.push_back(ram1);
  }
  
}

void
CSCFormatLogicRAM::loadAllPins(CSCDPIN96CardImp* Dpin96)
{
  std::vector<csc::UINT32> ram0vec;
  std::vector<csc::UINT32> ram1vec;
  
  assert( Dpin96 != NULL ) ;
  //prepare the data to be sent
  prepareRAMData(ram0vec, ram1vec);
  Dpin96->setFormatLogic(RT_VP_ALL_CH, 0, ram0vec, ram1vec );
	
}

