
//*****************************************************************************
//
// Revision Information
//
// $Revision: 1 $
// $Date: 1/12/2012 $
// $Author: Cheng-Wei Lee $
//
//*****************************************************************************
//
// $Workfile: CSCRegAccessStress.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) LTX-Credence Systems Inc. , 2012
//
// Version:    1.0
//
// Date:      Jan, 12, 2012
//
// Author:       Cheng-Wei Lee 
//
// Description: Write register stress test
//
//
//_____________________________________________________________________________
//
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstring>              
#include <stdlib.h>
#include <sstream>
#include "CDP96DiagUtil.h"

#include "CSCRegWriteStress.h"
#ifdef H
#undef H
#endif



#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif

using namespace std;
using namespace csc;

void CSCRegWriteStress::registerTest()
{
}


 //CONSTRUCTOR
CSCRegWriteStress::CSCRegWriteStress(int slot, CTaskBase *ptrDCInterface)
{
   string  str = " "; 
   p_slot   = slot;
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   
   p_srv = new CSCDPIN96CardImp(p_MsgIf->getInstInfoObj(p_slot), p_slot, str);

}


//DESTRUCTOR
CSCRegWriteStress::~CSCRegWriteStress()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
}


int CSCRegWriteStress::runTest( )
{

   int	brdResult = CSC::Diag::keCalDiagPass; //set for initial PASS

   p_srv->init( 0 ); //resetup VRAM
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

	int				test_id = 0;
	char			buff[128];
	csc::UINT32 	write_data(0);
	csc::UINT32 	read_data;
	csc::UINT32 	address;
	long int				count;
	const char *	temp;
	std::string		param;

	// Hard code register PE_PPMU_IR address
    address = 0x160184;

   	if(!DiagSupportLib::GetCharParameter("LOOP", temp ))
	{
	   temp = "0x1000";
   	}
	param = temp;
    count = (csc::UINT32) strtol(param.c_str(), 0, 16);

	sprintf(buff, "Write PE_PPMU_IR %ld times", count);

	for (long int n = 0; n < count; n++)
	{
		write_data = n & 0x0ff;
        p_srv->writeDPIN96Reg( address, write_data | 0x0100);       
	}

    p_srv->readDPIN96Reg( address, read_data );

    bool pass = m_dlog->DLog( test_id, buff, read_data, 
                              write_data, write_data, U_HEX32, "",
							  DiagSupportLib::GetSlotNumber(), 0 );

	if (pass == FALSE)
	{
    	brdResult = CSC::Diag::keCalDiagFail;
	}

   return(brdResult);

}	// end of  unTest( )



