
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDutIoTest.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 2.0
// 
// Date:	
// Author:  Cheng-Wei Lee 
//
// Description: The header file of DUT IO test.
//             
//
// 05/14/08 CWL: Created
//
#ifndef __DUTIOTEST_H__
#define __DUTIOTEST_H__

#include "CDCCalCommon.h"
#include "DiagCommonValues.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
class CSCDutIoTest
{
public:
    CSCDutIoTest(TDpinCard* _dpin, CTaskBase *taskWrapper);
    virtual ~CSCDutIoTest();
    CSC::Diag::teDiagResult Run();
    void setTestMode(TTestMode mode);
protected:
    TDpinCard * 	dpin;
    csc::UINT32         num_ch;

    CTaskBase         *m_DCInterface;
    CSCDCCalUtil      *m_calUtil;
    CSCSDPIN96Nvm     *m_nvm;
    std::stringstream  sout;

};

#endif // __DUTIOTEST_H__
