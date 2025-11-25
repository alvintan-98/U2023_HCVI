
//*****************************************************************************
//
// Revision Information
//
// $Revision: 4 $
// $Date: 3/03/03 2:25p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: Regmem.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:    1.0
//
// Date:       Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This module actually contains the register R/W diags. This
//             is a generic test engine that will work for "basic" board
//             register testing of multiple board types. It also contains
//             specific register device testing such as the PlanetATE or
//             Gemini, which may be part of different board types.
//
//
//_____________________________________________________________________________
//
// Regmem.cpp


#include <iostream>
#include <cstring>
#include <stdlib.h>
#include "CDiagController.h"

#include "testerbus/hwaccess/HWContext.h"       // HWContext


#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif


CSC::Diag::DiagDisplayUtil CSCDiagController::m_diagDisplayUtil;


/////////////////////////////////////////////////////////////////////////


using namespace std;
using namespace csc;
using namespace dps16;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

//for now, set only for virtual mode
// simulation = true set in CSCMessageDriverINterface.coo;


static uint32_t pattern_arr[] = {
                            0xFFFFFFFF,// 1
                            0xAAAAAAAA,// 2
                            0x55555555,// 3
                            0xCCCCCCCC,// 4
                            0x33333333,// 5
                            0xF0F0F0F0,// 6
                            0x0F0F0F0F,// 7
                            0xFF00FF00,// 8
                            0x00FF00FF,// 9
                            0x0000FFFF,// 10
                            0xFFFF0000,// 11
                            0x00000000 };/// 12 - add more patterns??


//##ModelId=3DBF3F020120

//##ModelId=3DBF3F0202B0
CSCDiagController::CSCDiagController()
{

}

//##ModelId=3DBF3F0202CE
CSCDiagController::~CSCDiagController()
{

}
////////////////////////////////////////////////////////////////////////////////
//
// CSCDiagController::check_fail_limit( )
//
// Description: This function will keep trck of the number of fails in a diag
//             and compare with a fail limit.
//
//
//
// Arguments:
//    INPUT:   int   number of fails currently in a diag
//
//
//
//    OUTPUT:  NA
//
//
// Return Value:  int   UNDER_FAIL_LIMIT or FAIL_LIMIT_REACHED
//
// Comments: not implemented yet will be done with diag controller
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=3E1CD315024E
int CSCDiagController::check_fail_limit(int numOfFails)
{
   int failCountStatus = UNDER_FAIL_LIMIT;

   if(numOfFails == MAXFAIL_LIMIT)
      failCountStatus = FAIL_LIMIT_REACHED;
   return failCountStatus;
}



