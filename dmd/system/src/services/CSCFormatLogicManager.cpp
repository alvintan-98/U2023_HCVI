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

#include <algorithm>
#include "CSCFormatLogicManager.h"

using namespace std;
CSCFormatLogicManager* CSCFormatLogicManager::m_Instance = 0;
CSCFormatLogicManager::CSCFormatLogicManager(){
  CSCFormatLogic* pLogic;
  CSCFormatLogic::FmtSelData selData;
  CSCFormatLogic::MUXSelDataList MUXList;
  vector<char> bitChars;
  
  bool DRIVE = true;
  bool NOT_DRIVE = false;
  bool DISEDGE = true;
  bool NOT_DISEDGE = false;
  //creating all the format logics that we support according
  //to the document EventsToFormatMap.doc

  //C
  //This event stands for no edge or continue 
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  selData.invert = false;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("C", MUXList, 0, DRIVE, DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_DL_DH); 
  bitChars.push_back(DATA_x);
  bitChars.push_back(DATA_x);
  bitChars.push_back(DATA_x);  
  pLogic->addVectorBits('C', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("C", pLogic));

  //clean up all the containers
  MUXList.clear();

  //D
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("DD", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("D", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_DL); 
  pLogic->addVectorBits('D', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("D", pLogic));

  //clean up all the containers
  MUXList.clear();
  

  //U
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DU", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_NA); 
  pLogic = new CSCFormatLogic("U", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_NA); 
  //bitChar are the same as above, so no need to change it
  pLogic->addVectorBits('U', bitChars);
  
  m_tmapFormatLogicBank.insert(make_pair("U", pLogic));
  //clean up all the containers
  MUXList.clear();

  //P
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DP", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("P", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //bitChar are the same as above, so no need to change it
  pLogic->addVectorBits('P', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("P", pLogic));
  //clean up all the containers
  MUXList.clear();

  //Z
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("DZ", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_NA); 
  pLogic = new CSCFormatLogic("Z", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_NA); 
  //bitChar are the same as above, so no need to change it
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("Z", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DU", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DU", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DP", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DP", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DZ
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DM", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //PU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DP_DU", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("PU", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("PU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //UZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DU_DZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DH); 
  pLogic = new CSCFormatLogic("UZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DH); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("UZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DM_DU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DH); 
  pLogic = new CSCFormatLogic("MU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DH); 
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("MU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //PZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DP_DZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL_DH); 
  pLogic = new CSCFormatLogic("PZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL_DH); 
  //add the event P bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("PZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DM_DP", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("MP", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event M bits
  bitChars[0] = DATA_PRE_HZ;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("MP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  pLogic = new CSCFormatLogic("MZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 

  //add the event M bits
  bitChars[0] = DATA_PRE_HZ;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("MZ", pLogic));
  //clean up all the containers
  MUXList.clear();


  //DPU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DP_DU", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DPU", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DPU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DUZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DMU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DPZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DP_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DPZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DPZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DP", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMP", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DMP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DMZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //PUZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DP_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("PUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("PUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MPU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DM_DP_DU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("MPU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
 
  m_tmapFormatLogicBank.insert(make_pair("MPU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MUZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DM_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DH); 
  pLogic = new CSCFormatLogic("MUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DH); 
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("MUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MPZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DM_DP_DZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL_DH); 
  pLogic = new CSCFormatLogic("MPZ", MUXList, 1, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_DL_DH); 
  //add the event M bits
  bitChars[0] = DATA_PRE_HZ;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("MPZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DPUZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DP_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DPUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DPUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMPU
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DP_DU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMPU", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
 
  m_tmapFormatLogicBank.insert(make_pair("DMPU", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMUZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DMUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMPZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DP_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMPZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DMPZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //MPUZ
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DM_DP_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("MPUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("MPUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DMPUZ
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DD_DM_DP_DU_DZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  pLogic = new CSCFormatLogic("DMPUZ", MUXList, 2, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  //add the event D bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('D', bitChars);
  //add the event M bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_PRE_HZ;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('M', bitChars);
  //add the event P bits
  bitChars[0] = DATA_PRE_DRIVE;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('P', bitChars);
  //add the event U bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('U', bitChars);
  //add the event Z bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('Z', bitChars);

  m_tmapFormatLogicBank.insert(make_pair("DMPUZ", pLogic));
  //clean up all the containers
  MUXList.clear();

  //Entering the expect formats 

  //H
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_NA); 
  pLogic = new CSCFormatLogic("H", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_NA); 
  //add the event H bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("H", pLogic));
  //clean up all the containers
  MUXList.clear();

  //L
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("EL", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("L", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("L", pLogic));
  //clean up all the containers
  MUXList.clear();

  //X
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("DC", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_NA); 
  pLogic = new CSCFormatLogic("X", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("X", pLogic));
  //clean up all the containers
  MUXList.clear();

  //T
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("ET", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("T", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 
  //add the event T bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("T", pLogic));
  //clean up all the containers
  MUXList.clear();

  //V
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("EV", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("V", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EV); 
  //add the event V bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("V", pLogic));
  //clean up all the containers
  MUXList.clear();

  //O
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("OW", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_OW); 
  pLogic = new CSCFormatLogic("O", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_OW); 
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("O", pLogic));
  //clean up all the containers
  MUXList.clear();


  //HL
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("HL", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);

  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HL", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;   // Not sure why this is not Sel_H.
  selData.sel = CSCFormatLogic::Sel_D0; // LX uses Sel_L.  KRB 9/2/09
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_M", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_NA); 
  pLogic = new CSCFormatLogic("HX", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event X bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_ET", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HT", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HT", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("HV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EH); 
  pLogic = new CSCFormatLogic("HO", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EH); 
  //add the event H bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("EL_M", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LX", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event X bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_ET", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LT", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event T bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LT", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_EV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_OW", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LO", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LO", pLogic));
  //clean up all the containers
  MUXList.clear();
  
  //TX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("ET_M", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("TX", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event X bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("TX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //VX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("EV_M", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("VX", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EV); 
  //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("VX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  //pLogic = new CSCFormatLogic("OW_M", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_OW); 
  pLogic = new CSCFormatLogic("OX", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_OW); 
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event X bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //TV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("ET_EV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("TV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("TV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("ET_OW", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("OT", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_ET); 
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OT", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EV_OW", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("OV", MUXList, 1, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EV); 
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("HLX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
 //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
 //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_ET", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("HLT", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
 //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
 //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLT", pLogic));
  //clean up all the containers
  MUXList.clear();


  //HLV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_EV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_EV); 
  pLogic = new CSCFormatLogic("HLV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_EV); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
 //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
 //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_OW", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("HLO", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
 //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
 //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HTX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_ET_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HTX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
 //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
 //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HTX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EV_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("HVX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
 //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
 //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HOX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EH); 
  pLogic = new CSCFormatLogic("HOX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EH); 
  //add the event H bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event X bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HOX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HTV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_ET_EV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HTV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HTV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HOT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW_ET", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HOT", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HOT", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HOV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW_EV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("HOV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HOV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LTX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_ET_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LTX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event T bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LTX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_EV_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LVX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LOX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_OW_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LOX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event X bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LOX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LTV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_ET_EV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("LTV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL_ET); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LTV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LOT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_OW_ET", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LOT", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LOT", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LOV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_OW_EV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LOV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('L', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LOV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //TVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("ET_EV_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("TVX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("TVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OTX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("OW_ET_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("OTX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_ET); 
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event X bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OTX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("OW_EV_M", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("OVX", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_OW, CSCFormatLogic::C_EV); 
  //add the event O bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OTV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

 selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("OW_ET_EV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("OTV", MUXList, 2, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  //add the event O bits
  bitChars[0] = DATA_0;  //Open window & Valid mode
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_x;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OTV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLTX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_ET_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("HLTX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
 //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
 //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
 //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLTX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLOX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_OW_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("HLOX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
 //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
 //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
 //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLOX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLTV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_ET_EV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("HLTV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_EL_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLTV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HLOT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D2;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_EL_OW_ET", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("HLOT", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HLOT", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HTVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_ET_EV_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HTVX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HTVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HOTX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW_ET_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HOTX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HOTX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HOVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW_EV_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  pLogic = new CSCFormatLogic("HOVX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EV); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event V bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HOVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //HOTV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D2;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

 selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EH_OW_ET_EV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("HOTV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH_EV, CSCFormatLogic::C_ET); 
  //add the event H bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;  //Open window & Valid mode
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("HOTV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LTVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_ET_EV_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("LTVX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL_ET); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LTVX", pLogic));
  //clean up all the containers
  MUXList.clear();


  //LOTX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_OW_ET_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  pLogic = new CSCFormatLogic("LOTX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_ET, CSCFormatLogic::C_EL); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('L', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LOTX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //LOTV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D2;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("EL_OW_ET_EV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL_ET); 
  pLogic = new CSCFormatLogic("LOTV", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_EL_ET); 
  //add the event L bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('H', bitChars);
  //add the event O bits
  bitChars[0] = DATA_x;  //Open window & Valid mode
  bitChars[1] = DATA_x;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('V', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("LOTV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //OTVX
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_D0;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_D1;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_D1;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);

 selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_D2;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_D0;
  MUXList.push_back(selData);
  //pLogic = new CSCFormatLogic("OW_ET_EV_M", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  pLogic = new CSCFormatLogic("OTVX", MUXList, 3, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EV, CSCFormatLogic::C_ET); 
  //add the event O bits
  bitChars[0] = DATA_x;  //Open window & Valid mode
  bitChars[1] = DATA_1;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('O', bitChars);
  //add the event T bits
  bitChars[0] = DATA_0;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('T', bitChars);
  //add the event V bits
  bitChars[0] = DATA_1;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_0;
  pLogic->addVectorBits('V', bitChars);
  //add the event X bits
  bitChars[0] = DATA_x;
  bitChars[1] = DATA_0;
  bitChars[2] = DATA_1;
  pLogic->addVectorBits('X', bitChars);

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OTVX", pLogic));
  //clean up all the containers
  MUXList.clear();

  //********************APG Formats******************************
  
  //G2L
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  selData.invert = false;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("G2L", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_DL); 
  m_tmapFormatLogicBank.insert(make_pair("G2L", pLogic));

  //clean up all the containers
  MUXList.clear();

  //G2H
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  pLogic = new CSCFormatLogic("G2H", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_NA); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2H", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2Z
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("G2Z", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_NA); 

  m_tmapFormatLogicBank.insert(make_pair("G2Z", pLogic));
  //clean up all the containers
  MUXList.clear();


  //G2VHH
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("G2VHH", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DZ, CSCFormatLogic::C_NA); 

  m_tmapFormatLogicBank.insert(make_pair("G2VHH", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2AM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2AM", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2AM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2AN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2AN", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2AN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2DGM 
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2DGM", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2DGM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2DGN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2DGN", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2DGN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2DGO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2DGO", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2DGO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2DGP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2DGP", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2DGP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2AM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2AM", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2AM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2AN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2AN", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2AN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2LVM 
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2LVM", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2LVM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2LVN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2LVN", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2LVN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2LVO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2LVO", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2LVO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //G2LVP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  MUXList.push_back(selData);
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("G2LVP", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("G2LVP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2DGM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2DGM", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2DGM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2DGN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2DGN", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2DGN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2DGO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2DGO", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2DGO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2DGP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2DGP", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2DGP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2LVM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2LVM", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2LVM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2LVN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2LVN", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2LVN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2LVO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2LVO", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2LVO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_G2LVP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
 
  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;
  
  selData.mux = CSCFormatLogic::DE;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  
  pLogic = new CSCFormatLogic("_G2LVP", MUXList, 0, DRIVE, NOT_DISEDGE, CSCFormatLogic::C_DH, CSCFormatLogic::C_DL); 
  
  m_tmapFormatLogicBank.insert(make_pair("_G2LVP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EL
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EL", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EL); 
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EL", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EH
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  pLogic = new CSCFormatLogic("EH", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_NA); 
 
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EH", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EV
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::FF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EV", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_EV); 

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EV", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EAM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EAM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EAM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EAN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EAN", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EAN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EDGM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EDGM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EDGM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EDGN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EDGN", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EDGN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EDGO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EDGO", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EDGO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //EDGP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("EDGP", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("EDGP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_EAM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_EAM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_EAM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_EAN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_AD_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_EAN", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_EAN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_EDGM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_EDGM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_EDGM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_EDGN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_EDGN", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_EDGN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_EDGO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_EDGO", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_EDGO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_EDGP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_DG_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_EDGP", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_EDGP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //ELVM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("ELVM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("ELVM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //ELVN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("ELVN", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("ELVN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //ELVO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("ELVO", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("ELVO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //ELVP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  MUXList.push_back(selData);

  pLogic = new CSCFormatLogic("ELVP", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("ELVP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_ELVM
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_M;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_ELVM", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_ELVM", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_ELVN
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_N;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_ELVN", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_ELVN", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_ELVO
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_O;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_ELVO", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_ELVO", pLogic));
  //clean up all the containers
  MUXList.clear();

  //_ELVP
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::HC;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::LC;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::SCAL;
  selData.sel = CSCFormatLogic::Sel_LV_P;
  selData.invert = true;
  MUXList.push_back(selData);
  selData.invert = false;

  pLogic = new CSCFormatLogic("_ELVP", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_EH, CSCFormatLogic::C_EL); 
  
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("_ELVP", pLogic));
  //clean up all the containers
  MUXList.clear();

  //DC
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  pLogic = new CSCFormatLogic("DC", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_ET); 

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("DC", pLogic));

  //clean up all the containers
  MUXList.clear();

  //OW
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::OW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  pLogic = new CSCFormatLogic("OW", MUXList, 0, NOT_DRIVE, NOT_DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_OW); 

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("OW", pLogic));
  //clean up all the containers
  MUXList.clear();

  //CNT
  selData.mux = CSCFormatLogic::DD;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::HZ;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);
  
  selData.mux = CSCFormatLogic::MSC;
  selData.sel = CSCFormatLogic::Sel_PREV;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::CW;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);

  selData.mux = CSCFormatLogic::IGNF;
  selData.sel = CSCFormatLogic::Sel_H;
  MUXList.push_back(selData);
  pLogic = new CSCFormatLogic("CNT", MUXList, 0, DRIVE, DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_DL_DH); 

  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("CNT", pLogic));
  //STAY is mapped to CNT
  pLogic = new CSCFormatLogic("STAY", MUXList, 0, DRIVE, DISEDGE, CSCFormatLogic::C_NA, CSCFormatLogic::C_DL_DH); 
  //add the created format onto the map 
  m_tmapFormatLogicBank.insert(make_pair("STAY", pLogic));

  //clean up all the containers
  MUXList.clear();

}

CSCFormatLogicManager::~CSCFormatLogicManager()
{
    NAME_TO_FORMAT_LOGIC::iterator iter;
    for (iter = m_tmapFormatLogicBank.begin(); iter != m_tmapFormatLogicBank.end(); ++iter)
    {
        delete iter->second;
    }
    m_tmapFormatLogicBank.clear();
}

CSCFormatLogicManager*
CSCFormatLogicManager::getInstance(){
  if(m_Instance == 0){
    m_Instance = new CSCFormatLogicManager();
  }
  return m_Instance;
}

CSCFormatLogic* 
CSCFormatLogicManager::getFormat(const std::string& events) const {
  string finalEvents;
  unsigned int i;
  NAME_TO_FORMAT_LOGIC::const_iterator logicIter;
  //first get rid of redundant events
  for(i = 0; i < events.size(); i++){
    if(finalEvents.find(events[i]) == string::npos){
      //a new character, add it to the string
      finalEvents.push_back(events[i]);
    }
  }
  //should have no redundancy now
  
  //alphabetize the key
  sort(finalEvents.begin(), finalEvents.end());
  //
  if((logicIter = m_tmapFormatLogicBank.find(finalEvents)) != m_tmapFormatLogicBank.end()){
    //yeah, found the format logic
    //create a copy of it and give it out
    return new CSCFormatLogic(*(logicIter->second));
  }else{
    return 0;
  }

}


std::ostream& 
operator<<(std::ostream& os, 
           const CSCFormatLogicManager& mySelf){
  CSCFormatLogicManager::NAME_TO_FORMAT_LOGIC::const_iterator mapIter;
  os << "CSCFormatLogicManager:********************************" << endl;
  for(mapIter = mySelf.m_tmapFormatLogicBank.begin();
      mapIter != mySelf.m_tmapFormatLogicBank.end();
      ++mapIter){
    os << "Event Combination: " << mapIter->first << endl;
    os << *(mapIter->second) << endl;
    os << endl;
  }
  return os;
}
