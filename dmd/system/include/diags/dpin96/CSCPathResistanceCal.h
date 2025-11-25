
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCPathResistanceCal.h $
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
// Description: The header file of resistance calculation between PPMU and DUT.
//             
//
// 05/14/08 CWL: Created
//
#ifndef __PATHRESISTANCECAL_H__
#define __PATHRESISTANCECAL_H__

#include "CDCCalCommon.h"
#include "DiagCommonValues.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
class CSCPathResistanceCal
{
public:
    CSCPathResistanceCal(TDpinCard* _dpin, CTaskBase *taskWrapper);
    virtual ~CSCPathResistanceCal();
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

#endif // __PATHRESISTANCECAL_H__
