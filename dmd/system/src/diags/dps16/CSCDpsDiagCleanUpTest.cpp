//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagCleanUpTest.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) LTX-Credence Systems Inc., 2012
//
//  Version:    1.0
//
//  Author:     Cheng-Wei Lee
//
//  Description:    
//
//
//--------------------------------------------------------------


#include "CSCDpsDiagCleanUpTest.h"

#include "hwaccess/HWContext.h"       // HWContext

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;
using namespace LTXC;

 CSCDpsDiagCleanUpTest:: CSCDpsDiagCleanUpTest(
 					const std::string	&configuration, 
					int					slot,
					CTaskBase*			dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);

}

CSCDpsDiagCleanUpTest::~CSCDpsDiagCleanUpTest()
{

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagCleanUpTest::cleanup ( )
{

    csc::UINT32 signalID_AllElements = signalIdFor ( CSC::Diag::SigAllChannel );

    initializeDiag( signalID_AllElements, m_currentSlot);

    m_DPS16Type->turnOff( signalID_AllElements );
    m_DPS16Type->eot( );
}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult  CSCDpsDiagCleanUpTest::runTest()
{
    teDiagResult testStatus = keCalDiagPass;

    cleanup ( );

    return testStatus;
}

