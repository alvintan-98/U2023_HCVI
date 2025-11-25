
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:  Ben White
//
// Description: This class is used for calibrating the PMU comparators for
// go/no-go current measurements.
//
//
#ifndef __CSCDCPPMUCALMI_COMP_H__
#define __CSCDCPPMUCALMI_COMP_H__

#include <sstream>                      // ostringstream
#include "CDCPpmuCalMI_Comp_ls.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
class CSCDCPpmuCalMI_Comp
{
public:
    CSCDCPpmuCalMI_Comp(TDpinCard* _dpin, CTaskBase *taskWrapper);
    virtual ~CSCDCPpmuCalMI_Comp();
    bool Run();
    void setTestMode(TTestMode mode);
protected:
    CSCDCPpmuCalMI_Comp_ls   ** grp;
    TDpinCard           * dpin;
    int                 n_grp;
    int                 numPEGrpCh;     // num of ch wired together to one relay
    csc::UINT32         num_ch;

    CTaskBase         *m_DCInterface;
    CSCDCCalUtil      *m_calUtil;
    std::stringstream  sout;

};

#endif // __CSCDCPPMUCALMI_COMP_H__
