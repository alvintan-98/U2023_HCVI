
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMI_ls.h $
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
#ifndef __CSCDCPPMUCALMI_LS_H__
#define __CSCDCPPMUCALMI_LS_H__

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
//#include <unistd.h>                     // usleep()
#include "CDCCalCommon.h"
#include "vector"
#include "string"
#include "CSCDMMInterface.h"

#define MIP_TEST_ENABLE                 1
#define MIP_ADC_STATISTICS_ENABLE       0
#define MIP_CALIBRATION_ENABLE          1
#define CHARACTERIZATION_TOOL_ENABLE    0

#if (MIP_TEST_ENABLE)
#include "CSCK2420Meter.h"
#endif

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
class CSCDCPpmuCalMI_ls
{
public:
    CSCDCPpmuCalMI_ls(TDpinCard* _dpin, unsigned _base_ch, unsigned _N,
          CTaskBase *taskWrapper, CSCDCCalUtil *calUtil);
   //##ModelId=41421CAC0113
    virtual ~CSCDCPpmuCalMI_ls();
    bool Run( int hdrflag = 0);
    bool calibrate();
    bool verify( int hdrflag = 0 );

#   if (MIP_TEST_ENABLE)
#   if (CHARACTERIZATION_TOOL_ENABLE)
    bool VenusResistorVerify(void);
    bool PpmuVForceVerify(CSCHP34401AMeter *meter, double vrange,
                          double start_voltage, double end_voltage);
#   endif  // CHARACTERIZATION_TOOL_ENABLE
    bool MIPerformance(CSCK2420Meter *meter, int seven_pts, int percent,
                        int display_error);
    void GetMIPerformPoint(int seven_pts, int percent, int range, int vrange,
                        int index, double *volt, double *curr);
#   endif

protected:
   //##ModelId=41421CAC0133
    virtual void CalcGainOffsetCorrections();
    bool calibrate_IR(pate::IRangeSelect IR);
    bool verify_IR( pate::IRangeSelect IR, int hdrflag = 0 );
#if 0
   //##ModelId=41421CAC0163
    double getMI(unsigned ch, int range, double Vload);
#endif
    bool calibrate_CMRR();
#if 0
    bool verify_CMRR();
#endif
   //##ModelId=41421CAB02C1
    TDpinCard       *dpin;
   //##ModelId=41421CAB02E9
    CSCSDPIN96Nvm   *nvm;
   //##ModelId=41421CAB0306
    int             ch;             // used by the macro FOR_EACH_CH

    int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_GRP_SEL_CH

   //##ModelId=41421CAB031A
    int             numPEGrpCh;     // num of ch wired together to one relay
   //##ModelId=41421CAB0325
    csc::UINT32     ALL_CH;
   //##ModelId=41421CAB034D
    csc::UINT32     num_ch;
   //##ModelId=41421CAB036B
    csc::UINT32     num_pate;
   //##ModelId=41FA8A290139
    pate::Level_Type      volt_type;
   //##ModelId=41FA8A29014D
    pate::VRangeSelect    VR;             // current 'voltage' range
   //##ModelId=41FA8A29016B
    pate::IRangeSelect    IR;             // current 'current' range
    int             base_ch, end_ch, n_base_ch, n_end_ch, N;
    double          *DAC_CP1, *DAC_CP2;     // the found values by BS
    double          *DAC_CP3;
    double          CP1, CP2, TP0;          // Cal/Test points per ...[volt_type][VR]
    double          CP3;
    double          *m1, *m2;
   //##ModelId=41421CAC00CD
    double          *gain_cor;                // the calculated correction value for HW
   //##ModelId=41421CAC00D7
    double          *offset_cor;              // the calculated correction value for HW
   //##ModelId=41421CAC00EB
    bool            *all_pass;
    double          *_min_offset_per_ch, *_max_offset_per_ch;
    double          *_min_gain_per_ch,   *_max_gain_per_ch;
    double          *offset_per_ch;
    double          *_min_imeas_err_per_ch,   *_max_imeas_err_per_ch;

    CTaskBase         *m_DCInterface;
    CSCDCCalUtil      *m_calUtil;
    std::stringstream  sout;

public:
    double min_offset_all_points[pate::NUM_IR];
    double max_offset_all_points[pate::NUM_IR];
    double min_gain_all_points[pate::NUM_IR];
    double max_gain_all_points[pate::NUM_IR];
    double avg_offset_all_points[pate::NUM_IR];
    double avg_gain_all_points[pate::NUM_IR];
    double min_imeas_err_all_points[pate::NUM_IR];
    double max_imeas_err_all_points[pate::NUM_IR];
    double avg_imeas_err_all_points[pate::NUM_IR];

#   if (MIP_TEST_ENABLE)
    double mip_min[pate::NUM_IR][7];
    double mip_max[pate::NUM_IR][7];
    double mip_sum[pate::NUM_IR][7];
    double mip_square_sum[pate::NUM_IR][7];
#   endif

};

#endif // __CSCDCPPMUCALMI_LS_H__
