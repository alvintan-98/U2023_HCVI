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
//   $Workfile: CSCFormatLogic.cpp $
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
//   Description:   CSCFormatLogic class represents a specific per-edge format 
//                  logic.  These format logics are loaded into the per channel 
//                  format logic RAM to format the output of the omni to the  
//                  pin electronics.  The client can use this class to create
//                  a format logic, to modify the contents of it and read it 
//                  back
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

#include <bitset>

#include "TgEdgeNameToEnumMap.h"
#include "system/include/common/XMLSerializer.h"

// CR 158301 version compatibility
#include "CSCRtomResources.h"

using namespace std;
const string OBJECT_TAG_NAME = "CSCFormatLogic";
const string OBJECT_NAME = "CSCFormatLogic";


CSCFormatLogic::CSCFormatLogic(){
  initialize();
}

CSCFormatLogic::CSCFormatLogic(const CSCFormatLogic& theOther){
  m_sName = theOther.m_sName;
  m_ulIndexInRAM = theOther.m_ulIndexInRAM;
  m_uiFormatId = theOther.m_uiFormatId;
  m_ram0.data = theOther.m_ram0.data;
  m_ram1.data = theOther.m_ram1.data;
  m_eHigh = theOther.m_eHigh;
  m_eLow = theOther.m_eLow;
  m_iBits = theOther.m_iBits;
  m_MUXDataList = theOther.m_MUXDataList;
  m_DataPortAssignment = theOther.m_DataPortAssignment;
  m_bSettled = theOther.m_bSettled;
  m_tmapVBitLookup = theOther.m_tmapVBitLookup;
}

CSCFormatLogic::CSCFormatLogic(const string& name,
                               //the list of muxes and their setting
                               const MUXSelDataList list,
                               //number of the vector bits needed
                               unsigned int bitsUsed,
                               //true if this is a drive format
                               //else will be treated as strobe
                               bool isDrive,
                               //true if this is a disenabled 
                               //format
                               bool isDisEdge,
                               //calvalue for hi
                               CalValueType hi,
                               //calvalue for lo
                               CalValueType lo){
  initialize();
  m_sName = name;
  m_iBits = bitsUsed;
  if(m_iBits == 0){
    //the formats that uses no bits are naturally expressed
    m_bSettled = true;
    setLogicMUXList(list);
  }
  //save the intermitten values for the muxes,
  //the values Sel_D0 - Sel_D2 will have to be updated later 
  m_MUXDataList = list;
  //setLogicMUXList(list);
  if(isDisEdge){
    setDisEdge();
  }else{
    if(isDrive){
      setDrive();
    }else{
      setStrobe();
    }
  }
  m_eHigh = hi;
  m_eLow = lo;
}

void
CSCFormatLogic::initialize(){
  //set the name to a generic name
  m_sName = "UnNamed";
  m_ram0.data = 0;
  m_ram1.data = 0;
  m_ulIndexInRAM = 0;
  m_uiFormatId = 0;
  m_eHigh = C_NA;
  m_eLow = C_NA;
  m_iBits = 0;
  m_bSettled = false;
  m_MUXDataList.clear();
  m_DataPortAssignment.clear();
  m_tmapVBitLookup.clear();
}


void 
CSCFormatLogic::addVectorBits(char event,
                              const std::vector<char>& bitCharacters){
  assert(bitCharacters.size() == NUMDATAPORTS);
  //add it to the map
  m_tmapVBitLookup.insert(make_pair(event, bitCharacters));
}

void
CSCFormatLogic::fixDataPortName(FmtMUXSel portName, bool invert){
  switch(portName){
  case Sel_LV_M:
    if(invert){
      //append the M port name
      m_sName += M_Port_;
    }else{
      m_sName += M_Port;
    }
    break;
    
  case Sel_LV_N:
    if(invert){
      //append the M port name
      m_sName += N_Port_;
    }else{
      m_sName += N_Port;
    }
    break;
    
  case Sel_LV_O:
    if(invert){
      //append the M port name
      m_sName += O_Port_;
    }else{
      m_sName += O_Port;
    }
    break;
    
  default:
    assert(0);
    break;
  }
}

#if 0
void 
// CSCFormatLogic::fixDataPorts(std::vector<FmtMUXSel>& Selection)
CSCFormatLogic::fixDataPorts(FmtMUXSel D0, 
                             bool invertD0, 
                             FmtMUXSel D1, 
                             bool invertD1,
                             FmtMUXSel D2,
                             bool invertD2)
{
  MUXSelDataList::iterator pos;
  int muxes = 0 ;
  if (D0 != Sel_NoChange ) {muxes++ ;}
  if (D1 != Sel_NoChange ) {muxes++ ;}
  if (D2 != Sel_NoChange ) {muxes++ ;}
  //in accordane with Diamond debug practices, the following will generate a segmentation
  // fault. OC 11/13 
  assert(muxes==m_iBits);
  //for each of the muxes in the definition of the current format logic,
  //assign the named data port with a suitable data source.
  for( pos = m_MUXDataList.begin(); pos != m_MUXDataList.end(); ++pos){
    if ((D0!=Sel_NoChange) && ((*pos).sel == Sel_D0)){
      (*pos).sel = D0;
      //invert the data bit
      if(invertD0) (*pos).invert = !(*pos).invert;
      //fixDataPortName((*pos).sel, (*pos).invert);
    }
    if ((D1!=Sel_NoChange) && ((*pos).sel == Sel_D1)){
      (*pos).sel = D1;
      if(invertD1) (*pos).invert = !(*pos).invert;
      //fixDataPortName((*pos).sel, (*pos).invert);
    }
    if ((D2!=Sel_NoChange) && ((*pos).sel == Sel_D2)){
      (*pos).sel = D2;
      if(invertD2) (*pos).invert = !(*pos).invert;
      //fixDataPortName((*pos).sel, (*pos).invert);
    }
  }
  //once the muxes that requires data bits are fixed to a port
  //we consider it settled.
  m_bSettled = true;
  //use the list to set the data fields, construct the register image ram0, ram1
  // of the format definition.
  setLogicMUXList(m_MUXDataList);
  //fix the data port name 
  if (D0 != Sel_NoChange ) {fixDataPortName(D0, invertD0);}
  if (D1 != Sel_NoChange ) {fixDataPortName(D1, invertD1);}
  if (D2 != Sel_NoChange ) {fixDataPortName(D2, invertD2);}
  
}

#endif

void
CSCFormatLogic::fixDataPorts(const UPDATEPORTDATA& Selection){
  MUXSelDataList::iterator pos;
  assert(Selection.size() == m_iBits);
  unsigned int i;
  //assuming the first data port in the list is for D0, 2nd is for
  //D1...etc
  //If the m_MUXDataList is set wrong originally with regard to the 
  //m_iBits, for instance, if m_iBits = 2, then the m_MUXDataList
  //should not contain any selection value of Sel_D2
  //the valilation of this should produce a core dump.
  for( pos = m_MUXDataList.begin(); 
       pos != m_MUXDataList.end();
       ++pos){
    if((*pos).sel == Sel_D0){
      (*pos).sel = Selection[0].first;
      if(Selection[0].second){
        (*pos).invert = !(*pos).invert;
      }
    }
    if((*pos).sel == Sel_D1){
      (*pos).sel = Selection[1].first;
      if(Selection[1].second){
        (*pos).invert = !(*pos).invert;
      }
    }
    if((*pos).sel == Sel_D2){
      (*pos).sel = Selection[2].first;
      if(Selection[2].second){
        (*pos).invert = !(*pos).invert;
      }
    }
  }
  //once the muxes that requires data bits are fixed to a port
  //we consider it settled.
  m_bSettled = true;
  //use the list to set the data fields
  setLogicMUXList(m_MUXDataList);
  //record the dataports that was assigned to the data fields
  m_DataPortAssignment = Selection;
 
  //update the name of the format to add the port names for unique 
  //identification
  for( i = 0; i< Selection.size(); i++){
    fixDataPortName(Selection[i].first, 
                    Selection[i].second);
  }
}


void
CSCFormatLogic::setStrobe(){
  //check to see if DisEdge bit is set
  //cannot set this bit if the DisEdge
  //is set
  if((m_uiFormatId & TG_DIS_EDGE_BIT) == 0){
    //the dis edge bit is not set, we can 
    //set this bit
    m_uiFormatId |= TG_EXP_BIT;
  }else{
    //should not occur, needs to catch
    assert(0);
  }
  //clearing the D/E bit
  m_ram1.bits.DE = 0;
}


void
CSCFormatLogic::setDrive(){
  //clearing the strobe bit of the 8-bit per-edge format
  m_uiFormatId &= ~TG_EXP_BIT;
  
  //setting the D/E bit
  m_ram1.bits.DE = 1;
}

void
CSCFormatLogic::setDisEdge(){
  //check to see if Strobe bit is set
  //cannot set this bit if the Strobe
  //is set
  if((m_uiFormatId & TG_EXP_BIT) == 0){
    //the strobe bit is not set, we can 
    //set this bit
    m_uiFormatId |= TG_DIS_EDGE_BIT;
  }else{
    assert(0);
  }
}

void
CSCFormatLogic::setIndex(unsigned int index){
  m_ulIndexInRAM = index;
  if((m_uiFormatId & TG_DIS_EDGE_BIT) != 0){
    //disable edge bit is set, 
    m_uiFormatId = TG_DIS_EDGE_BIT | index;
  }else{
    if(m_ram1.bits.DE == 0){
      m_uiFormatId = TG_EXP_BIT | index;
    }else{
      m_uiFormatId = index;
    }
  }
}

void
CSCFormatLogic::setLogicMUX(const FmtMUX mux, 
                            const FmtMUXSel rawSel, 
                            const bool invert){  
  unsigned int sel;
  
  //check the rawSel as it could be abstract data
  //bits, this should never happen if this class is
  //used correctly by its clients
  if(rawSel > Sel_End){
    assert(0);
  }

  if(invert){
    sel = static_cast<unsigned int>(rawSel) | INV;
  }else{
    sel = static_cast<unsigned int>(rawSel);
  }
  
  switch(mux){
  case DD:
    m_ram0.bits.DD = sel;
    break;
  case MSC:
    m_ram0.bits.MSC = sel;
    break;
  case HZ:
    m_ram0.bits.HZ = sel;
    break;
  case HC:
    m_ram0.bits.HC = sel;
    break;
  case LC:
    m_ram0.bits.LC = sel;
    if(invert){
      m_ram1.bits.LC_INV = true;
    }
    break;
  case OW:
    m_ram1.bits.OW = sel;
    break;
  case CW:
    m_ram1.bits.CW = sel;
    break;
  case FF:
    m_ram1.bits.FF = sel;
    break;
  case IGNF:
    m_ram1.bits.IGNF = sel;
    break;
  case SCAL:
    m_ram1.bits.CALS = sel;
    break;
  case FMX:
    m_ram1.bits.FMX = sel;
    break;
  case DE:
    m_ram1.bits.DE = sel;
    break;
  default:
    break;
  };
}


void
CSCFormatLogic::setLogicMUXList(const MUXSelDataList& dataList){
  MUXSelDataList::const_iterator pos;
  for(pos = dataList.begin();
      pos != dataList.end();
      ++pos){
    setLogicMUX((*pos).mux, (*pos).sel, (*pos).invert);
  }
}


const std::string&
CSCFormatLogic::getCalValTypeName( CalValueType calValueType) {
    static std::string emtyString;

    if ( calValueType >= C_DL && calValueType < NumOf_CalValueType ) {
	return TgEdgeNameToEnumMap::getInstance( )->getTgEdgeName ( calValueType );
    } 

    return emtyString;
}

ostream&
operator<<(ostream& os, const CSCFormatLogic& mySelf){
  CSCFormatLogic::MUXSelDataList::const_iterator muxIter;
  CSCFormatLogic::EVENTTOVBITSMAP::const_iterator eventsIter;
  CSCFormatLogic::UPDATEPORTDATA::const_iterator dataportIter;
  os << "CSCFormatLogic for " << mySelf.m_sName << endl;
  os << "Position in RAM : " << mySelf.m_ulIndexInRAM << endl;
  os << "Format          : " << bitset<8>(mySelf.m_uiFormatId) << endl;
  os << "Bits Used       : " << mySelf.m_iBits << endl;
  os << "Cal RAM Hi      : " << mySelf.m_eHigh << endl;
  os << "Cal RAM Lo      : " << mySelf.m_eLow << endl;
  os << "Settled         : " << mySelf.m_bSettled << endl;
  os << "List of Mux sel : " << endl;
  for(muxIter = mySelf.m_MUXDataList.begin();
      muxIter != mySelf.m_MUXDataList.end();
      ++muxIter){
    os << "Mux #" << (*muxIter).mux  << " => " << "Mux Selection#" << (*muxIter).sel;
    if((*muxIter).invert){
      os << " inverted!";
    }
    os << endl;
  }
  os << "Dataports used  : " << endl;
  for(dataportIter = mySelf.m_DataPortAssignment.begin();
      dataportIter != mySelf.m_DataPortAssignment.end();
      ++dataportIter){

    os << "Dataport #" << (*dataportIter).first;
    if((*dataportIter).second){
      os << " inverted!" << endl;
    }else{
      os << endl;
    }
  }
  os << "Events bitMap   : "  << endl;
  for(eventsIter = mySelf.m_tmapVBitLookup.begin();
      eventsIter != mySelf.m_tmapVBitLookup.end();
      ++eventsIter){
    os << "Event : " << eventsIter->first 
       << " " << (eventsIter->second)[0] << " "
       << (eventsIter->second)[1] << " " 
       << (eventsIter->second)[2] << endl;
  }
      
  os << "ram0            : " << bitset<24>(mySelf.m_ram0.data) << endl;
  os << "ram1            : " << bitset<32>(mySelf.m_ram1.data) << endl;
  return os;
}

bool
CSCFormatLogic::operator==(const CSCFormatLogic& theOther) const {
  unsigned int i;
  if(this == &theOther){
    return true;
  }

  //name may be different as the same format may be used with
  //different data ports
  //if(m_sName != theOther.m_sName){
  //  return false;
  //}
  if(m_iBits != theOther.m_iBits){
    return false;
  }
  if(m_MUXDataList.size() != theOther.m_MUXDataList.size()){
    return false;
  }
  for(i = 0; i< m_MUXDataList.size(); i++){
    if((static_cast<unsigned int>(m_MUXDataList[i].mux) != static_cast<unsigned int>(theOther.m_MUXDataList[i].mux))
       || (static_cast<unsigned int>(m_MUXDataList[i].sel) != static_cast<unsigned int>(theOther.m_MUXDataList[i].sel))
       || (m_MUXDataList[i].invert != theOther.m_MUXDataList[i].invert)){
      return false;
    }     
  }

  if(m_DataPortAssignment.size() != theOther.m_DataPortAssignment.size()){
    return false;
  }

  for(i = 0; i< m_DataPortAssignment.size(); i++){
    if((static_cast<unsigned int>(m_DataPortAssignment[i].first) 
       != static_cast<unsigned int>(theOther.m_DataPortAssignment[i].first))
       ||(m_DataPortAssignment[i].second != theOther.m_DataPortAssignment[i].second)){
      return false;
    }
  }

  if(m_bSettled != theOther.m_bSettled){
    return false;
  }
  
  //since this information is not saved and this comparison is invoked during
  //linking, will not compare!
  //if(m_tmapVBitLookup != theOther.m_tmapVBitLookup){
  //  return false;
  //}
  
  if(m_ram0.data != theOther.m_ram0.data){
    return false;
  }
  
  if(m_ram1.data != theOther.m_ram1.data){
    return false;
  }

  return true;
}

