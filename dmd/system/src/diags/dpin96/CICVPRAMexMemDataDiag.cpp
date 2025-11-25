
//*****************************************************************************
//
// Revision Information
//
// $Revision: 
// $Date: 
// $Author: 
//
//*****************************************************************************
//
// $Workfile: CICVPRAMexMemDataDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2006
//
// Version:    1.0
//
// Date:      
//
// Author:      
//
// Description:  
//
//
//_____________________________________________________________________________
//
// CICVPRAMexMemDataDiag.cpp
//
///////////////////////////////////////////////////////////////////////////////


//#include <iostream>
//#include <cstring>              
//#include <stdlib.h>
//#include <signal.h>
//#include <sstream>




#include "CICVPRAMexMemDataDiag.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>




using namespace std;
using namespace csc;


//##ModelId=
void CSCICVPRAMexMemDataDiag::registerTest()
{
   //setup paramiters here
}





 //CONSTRUCTOR
CSCICVPRAMexMemDataDiag::CSCICVPRAMexMemDataDiag(int slot, CTaskBase *ptrDCInterface)
{
   string  str = " "; 
   p_slot   = slot;
   m_DCInterface = ptrDCInterface;
   //*  
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   

   //load services level object*  (not used for reg test
   p_srv = new CSCDPIN96CardImp(p_MsgIf->getInstInfoObj(p_slot), p_slot, str);


}


//DESTRUCTOR
//##ModelId=405B4635016F
CSCICVPRAMexMemDataDiag::~CSCICVPRAMexMemDataDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

     
}


 ////////////////////////////////////////////////////////////////////////////////
//
// CSCICVPRAMexMemDataDiag::runTest( )
//
// Description:  
//
//
//
// Arguments:
//    INPUT:   void
//             
//
//
//    OUTPUT:  void
//
//
// Return Value:  
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=405B4635018D
int CSCICVPRAMexMemDataDiag::runTest( )
{
  
  int brdResult    = keTR_PASSED;
  stringstream sout;
  
  //sout<<endl<<" == IC VPRAM Exhaustive Memory Diag"<<endl;
  //m_DCInterface->LogMessage(1,sout);
  
  try{
    
    csc::UINT32  numFail = 0;
    
    string name[]  = {"IC_VP_MAP_RAM", "IC_VP_MAP_RAM1", "IC_VP_MAP_RAM2", "IC_VP_MAP_RAM3"};
    UINT32 addrs[] = {A_IC_VP_MAP_RAM, A_IC_VP_MAP_RAM1, A_IC_VP_MAP_RAM2, A_IC_VP_MAP_RAM3};
    UINT32 sizes[] = {S_IC_VP_MAP_RAM, S_IC_VP_MAP_RAM1, S_IC_VP_MAP_RAM2, S_IC_VP_MAP_RAM3};
    
    int i;
    unsigned int testID = 0;
    for( i = 0; i < 4; i++)
    {
      testID += sizes[i] + 10;
      write_ic_data( addrs[i], sizes[i], false);
      m_dlog->setTestID(testID);
	  //m_dlog->setTestID(2*i * 100000);
      numFail += read_ic_data( addrs[i], sizes[i], name[i].c_str(), false);

      testID += sizes[i] + 10;
      write_ic_data( addrs[i], sizes[i], true);
      m_dlog->setTestID(testID);
	  //m_dlog->setTestID((2*i+1) * 100000);
      numFail += read_ic_data( addrs[i], sizes[i], name[i].c_str(), true);          
    }
        
    
    if (numFail > 0)  {
      brdResult = keTR_FAILED;
    }  
  }
  catch(teTaskResult taskResul)
  {
        brdResult = keTR_FAILED;
	string str ( DiagSupportLib::GetExternalName() );
    str += " : Aborted by User\n";
    m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
  }
  
  return(brdResult);
}

void CSCICVPRAMexMemDataDiag::write_ic_data( csc::UINT32 start_addr, csc::UINT32 size, bool reverse )
{
  csc::UINT32 addr = start_addr;
  UINT32       offset = 0; 
  UINT32       writeData = 1;
  
  for ( offset = 0; offset < size; offset++) {

    if(reverse){
      writeData = size - offset - 1;
    }
    else{
      writeData = offset;
    }
    
    p_srv->writePageDPIN96Reg( dpin96::Page_IC_0, addr + (offset <<2), writeData );  
    
    if(m_DCInterface->CheckState() == keCMD_STOP)
                         throw keTR_ABORTED;
  }

}


csc::UINT32 CSCICVPRAMexMemDataDiag::read_ic_data( csc::UINT32 start_addr, csc::UINT32 size, const char * regName, bool reverse)
{
  csc::UINT32 addr = start_addr; 
  csc::UINT32  expectData;
   csc::UINT32  readData;
   csc::UINT32  numFail = 0;
   char         buf[256] = "";

   unsigned int   m_max_fail = 16;


   UINT32       offset = 0; 
   for ( offset = 0; offset < size; offset++) {
     p_srv->readPageDPIN96Reg( dpin96::Page_IC_0, addr  + (offset <<2),  readData);
     
     if(reverse){
       expectData = size - offset - 1;
     }
     else{
       expectData = offset;
     }

    sprintf(buf, "%s, addr=0x%08x, Pattern %s", regName, addr  + (offset <<2), (reverse ? "0xFFFFFF":"0x000000"));
	 
	 
	 
	 bool result = m_dlog->DLog(
		 -1,
		 "RW",
		 readData,
		 expectData,
		 expectData,
		 U_HEX32,
		 buf,
		 DiagSupportLib::GetSlotNumber(),
		 TR_NO_INT
		 );

      
     //sprintf(buf, "RW: addr=0x%08lx act=0x%08lx exp=0x%08lx", addr  + (offset <<2), 
              //readData, expectData);
      //bool result = (readData == expectData);
      if (result == false)  {
         //strcat(buf, " ** FAIL ** ");
         //m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), buf);
         numFail++;
         if (numFail > m_max_fail)  {
            break;
         }
      }
      else  {
         //strcat(buf, "    PASS    ");
         //m_DCInterface->m_dlog->DLogTestMessage(1, buf);
      }

/*      int ret = m_DCInterface->ReportMsrmntResult((result == true) ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {          
          m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
          offset--;
          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);

          // Put the tester in a safe state and...
          return numFail;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			return(numFail);
       }
   }

   return(numFail);
}
