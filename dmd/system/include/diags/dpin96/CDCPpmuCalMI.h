
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMI.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:  Emil Goranov
//
// Description: This file describe PpmuCalMI calibration for DPIN96 board
//
//
// 08/30/04 EG: Created
//
#ifndef __CSCDCPPMUCALMI_H__
#define __CSCDCPPMUCALMI_H__

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include "CDCPpmuCalMI_ls.h"
#include "system/include/hpmeter/CSCHP34401AMeter.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
class CSCDCPpmuCalMI
{
public:
    CSCDCPpmuCalMI(TDpinCard* _dpin, CTaskBase *taskWrapper);
   //##ModelId=41421CAB0298
    virtual ~CSCDCPpmuCalMI();
    bool Run();
    void setTestMode(TTestMode mode);
#   if (MIP_TEST_ENABLE)
#   if (CHARACTERIZATION_TOOL_ENABLE)
    bool VenusResistorVerify(void);
    bool PpmuVForceVerify(void);
#   endif  // CHARACTERIZATION_TOOL_ENABLE
    bool MIPerformance(void);
#   endif

protected:
    int	m_seven_pts_test;
    int	m_percent;
    int	m_display_error;


   //##ModelId=415DDC5402D0
    CSCDCPpmuCalMI_ls   ** grp;
   //##ModelId=41421CAB022B
    TDpinCard           * dpin;
   //##ModelId=41421CAB0248
    int                 n_grp;
   //##ModelId=41421CAB025C
    int                 numPEGrpCh;     // num of ch wired together to one relay
   //##ModelId=41421CAB027B
    csc::UINT32         num_ch;

    CTaskBase         *m_DCInterface;
    CSCDCCalUtil      *m_calUtil;
    std::stringstream  sout;

#   if (MIP_TEST_ENABLE)
    CSCK2420Meter *    ext_src_meter;
    CSCHP34401AMeter * ext_hp_meter;
#   endif
};

#endif // __CSCDCPPMUCALMI_H__
