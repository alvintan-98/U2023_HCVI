//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagPrintCal.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:    
//
//
//--------------------------------------------------------------

#include <sstream>

#include "CSCDps16CalContainer.h"

#include "DiagDisplayUtil.h"
#include "CSCDpsDiagPrintCal.h"


using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;

 CSCDpsDiagPrintCal:: CSCDpsDiagPrintCal(  const std::string &configuration, 
					 int                slot,
					 CTaskBase         *dcInterface )
     : m_diagDisplayUtil ( 0 )
{
    m_diagDisplayUtil = new DiagDisplayUtil ( dcInterface );

    m_slotNum   = slot;
}

CSCDpsDiagPrintCal::~CSCDpsDiagPrintCal(  )
{
    delete m_diagDisplayUtil;
}

CSC::Diag::teDiagResult  CSCDpsDiagPrintCal::runTest()
{

    CSCDps16CalContainer *calContainer = new CSCDps16CalContainer(m_slotNum);

    std::stringstream oStream;
    calContainer->printCal ( oStream );
    
    m_diagDisplayUtil->traceMsg ( oStream, diagTRACE_TERSE );

    delete calContainer;

    m_diagDisplayUtil->printMeasuredValueOSI( 0, m_slotNum, 0, "Test status", U_INT, 1, 1, 1, "" );

    return keCalDiagPass;
}
