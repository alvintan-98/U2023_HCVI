//*****************************************************************************
//
// Revision Information
//
// $Revision: 5 $
// $Date: 3/01/04 2:24p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CAdcMeasureDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:    1.0
//
// Date:       Mar, 1, 2004
//
// Author:        KLadwig
//
// Description:  
//_____________________________________________________________________________
//
//
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <signal.h>
//#include "CPlanetATE.h"
#include "CDumpDP96BoardVersions.h"


#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif

using namespace std;
using namespace dpin96;
using namespace csc;



//##ModelId=4096C419033A
void CSCDumpDP96BoardVersions::registerTest()
{
   //setup paramiters here
   //   cout << " Dump DPin96 Board Versions " << endl;
}





 //CONSTRUCTOR
//##ModelId=4096C4190308
CSCDumpDP96BoardVersions::CSCDumpDP96BoardVersions(string &configuration, string &slot, CTaskBase *DCInterface) : CSCDiagBaseClass ()

{
   m_dcInterface = DCInterface;
    
   string  str = " ";
   p_slot   = atoi(  slot.c_str());
   //*  
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp(p_MsgIf->getInstInfoObj(p_slot), p_slot, str);
   

}


//DESTRUCTOR
//##ModelId=4096C4190330
CSCDumpDP96BoardVersions::~CSCDumpDP96BoardVersions()
{
   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
      /////////////////////////// 
}


////////////////////////////////////////////////////////////////////////////////
// 
// CDumpDP96BoardVersions::runTest( )
//
// Description: This diaglet will dump the FPGA versions on the DPin96 board
// 
//          
//
// Arguments:
//    INPUT:   void
//
//    OUTPUT:  void
//
//
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////


//##ModelId=4096C419034E
int CSCDumpDP96BoardVersions::runTest()
{


   UINT32 bi_data;
   UINT32 bi_slice1;
   //UINT32 bi_slice2;
   //UINT32 bi_slice3;
   //UINT32 bi_slice4;
   UINT32 bi_slice5;   //from FPGA
   

   UINT32 bim_data;
   //UINT32 bim_slice1;
   //UINT32 bim_slice2;
   UINT32 bim_slice3;
   //UINT32 bim_slice4;

   UINT32 mc_data = 0;
   UINT32 mc1_data =0;


   UINT32 ic_data = 0;
   //UINT32 ic_slice1;
   UINT32 ic_slice2;
   //UINT32 ic_slice3;
   //UINT32 ic_slice4;
   //UINT32 ic_slice5;


   string frmWareRev;
      
   
   int    brdResult = CSC::Diag::keCalDiagPass;
   
  
   
   
   m_dcInterface->m_dlog->DLogTestMessage(0, "  Dump DPIN96 Card FPGA Data");

   //setup PAGE Reg



    //BI_REV   0x0
   p_srv->readPageDPIN96Reg( Page_IC_0, A_BI_REV, bi_data );

   bi_slice1 = bi_data         & 0xFF;
   //bi_slice2 = (bi_data >>  8) & 0xFF;
   //bi_slice3 = (bi_data >> 16) & 0xFF;
   //bi_slice4 = (bi_data >> 24) & 0x1F;
   bi_slice5 = (bi_data >> 29) & 0x3; 
   
    //BI_MOD_REV   0x158
   p_srv->readPageDPIN96Reg( Page_IC_0, A_BI_MOD_REV, bim_data );

   //bim_slice1 =  bim_data        & 0xF;
   //bim_slice2 = (bim_data >>  4) & 0xF;
   bim_slice3 = (bim_data >> 8)  & 0xF;
   //bim_slice4 = (bim_data >> 12) & 0xF;
   
   //MC_REV
   p_srv->readPageDPIN96Reg( Page_MemCtrl_0, A_MC_REV, mc_data);
   p_srv->readPageDPIN96Reg( Page_MemCtrl_1, A_MC_REV, mc1_data );
 //  mc_brev      = mc_data & 0xFFFF;    //TBD?
 //  mc_bversion  = (mc_data >>  8) & 0xFF;
 //  mc_cardType  = (mc_data >> 16) & 0xFF;
 //  mc_mbSlot    = (mc_data >> 24) & 0x1F;
//   mc_firmwRev = mc_data >> 29;



   //IC_REV
   p_srv->readPageDPIN96Reg( Page_MemCtrl_0, A_IC_REV, ic_data);

   //ic_slice1 =  ic_data        & 0xF;
   ic_slice2 = (ic_data >> 16) & 0xF;
   //ic_slice3 = (ic_data >> 20) & 0xF;
   //ic_slice4 = (ic_data >> 24) & 0xF;
   //ic_slice5 = (ic_data >> 28) & 0xF;

/*
   //MC_CHIP_ID
//   p_srv->readPageDPIN96Reg( Page_MemCtrl_0, A_MC_CHIP_ID, chp_data);

   chp_brev      = chp_data & 0x1;
*/
   
   m_dcInterface->m_dlog->DLogTestMessage(0, "  /////////////////////////////////////////////////////////  ");
   m_dcInterface->m_dlog->DLogTestMessage(0, "  =========================================================  ");
   //cout<<"    Vendor ID = 0x"<<hex<<venID<<"   FirmWareRev = "<<frmWareRev<<endl;
   cout<<"   PCI Slot = "<<CSCDumpDP96BoardVersions::p_slot<<endl<<endl;//"    Device ID = 0x"<<hex<<devID<<endl<<endl;
   cout<<"  ======= BI_MOD_REV Version Information (0x"<<hex<<A_BI_MOD_REV<<") ========"<<endl;
//   cout<<"   SendSwitch       = "<<bim_slice1<<endl;
//   cout<<"   SendSwitchA      = "<<bim_slice2<<endl;
   cout<<"   Top Level Rev    = "<<bim_slice3<<endl<<endl;
//   cout<<"   MasterController = "<<bim_slice4<<endl<<endl;
   cout<<"  ======= BI_REV Version Information (0x"<<hex<<A_BI_REV<<") ==============="<<endl;
   cout<<"   Brd Rev       = "<<bi_slice1<<endl;
//   cout<<"   Version       = "<<bi_slice2<<endl;
//   cout<<"   Brd Type      = "<<bi_slice3<<endl;
//   cout<<"   Brd Slot      = "<<bi_slice4<<endl;
   cout<<"   FwVers Bkp If = "<<bi_slice5<<endl<<endl;
   cout<<"  ======= IC_REV Version Information (0x"<<hex<<A_IC_REV<<") =========="<<endl;
//   cout<<"   Instr_cntrl     Rev = "<<ic_slice1<<endl;
   cout<<"   Instr_cntrl_top Rev = "<<ic_slice2<<endl<<endl;
//   cout<<"   Hs_db_transport Rev = "<<ic_slice3<<endl;
//   cout<<"   Pate_modifier   Rev = "<<ic_slice4<<endl;
//   cout<<"   Db_hs_transport Rev = "<<ic_slice5<<endl<<endl;
   cout<<"  ======= MC_REV Version Information (0x"<<hex<<A_MC_REV<<") =========="<<endl;
   cout<<"   MC0 Rev       = "<<mc_data<<endl;
   cout<<"   MC1 Rev       = "<<mc1_data<<endl<<endl;
   //TBD
//   cout<<"  ======= MC_CHIP_ID Version Information (0x"<<hex<<A_MC_CHIP_ID<<") ======"<<endl;
//   cout<<"   Rev       = "<<chp_brev<<endl<<endl;
   //TBD
   cout<<endl<<endl;

   return(brdResult);
}


