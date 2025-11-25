
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMI_Comp_ls.h $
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
#ifndef __CSCDCPPMUCALMI_COMP_LS_H__
#define __CSCDCPPMUCALMI_COMP_LS_H__

#include <sstream>                      // ostringstream
//#include <fstream>                      // ofstream, ifsream
//#include <iostream>                     // stream classes
#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
class CSCDCPpmuCalMI_Comp_ls
{
public:
    CSCDCPpmuCalMI_Comp_ls(TDpinCard* _dpin, unsigned _base_ch, unsigned _N,
          CTaskBase *taskWrapper, CSCDCCalUtil *calUtil);
    virtual ~CSCDCPpmuCalMI_Comp_ls();
    bool Run( int hdrflag = 0 );
    bool calibrate();
    bool verify( int hdrflag = 0 );
protected:
    virtual void CalcGainOffsetCorrections();
    bool calibrate_Comp_IR(pate::IRangeSelect IR);
    bool verify_Comp_IR(pate::IRangeSelect IR, int hdrflag = 0 );
    TBSWhatNext BSWhatNext(const csc::UINT32 ch);
    double BSCmpCal(
         unsigned int ch, pate::Level_Type volt_type,
         pate::IRangeSelect IR,
         double _lo, double _hi, double _lsb, double& mid);

private:
    TDpinCard       *dpin;
    CSCSDPIN96Nvm   *nvm;
    int             ch;             // used by the macro FOR_EACH_CH

    int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_GRP_SEL_CH

    int             numPEGrpCh;     // num of ch wired together to one relay
    csc::UINT32     ALL_CH;
    csc::UINT32     num_ch;
    csc::UINT32     num_pate;
    pate::Level_Type      volt_type;
    pate::VRangeSelect    VR;             // current 'voltage' range
    pate::IRangeSelect    IR;             // current 'current' range
    int             base_ch, end_ch, n_base_ch, n_end_ch, N;
    double          *Vmeas1, *Vmeas2;     // the values found by binary srch
       // The cal values found by binary search for PMU comparators:
    double          *DAC_CP1_VOH, *DAC_CP1_VOL;
    double          *DAC_CP2_VOH, *DAC_CP2_VOL;

    double          CP1, CP2, TP0;          // Cal/Test points per ...[volt_type][VR]
    double          *m1, *m2;
    // These arrays store the cal constants as they are to be applied at run
    // time (i.e. correction values).
    double          *gainMI_voh_correction;
    double          *gainMI_vol_correction;
    double          *offsetMI_voh_correction;
    double          *offsetMI_vol_correction;
    bool            *all_pass;
    double          *offset_per_ch;
    double          *_min_offset_per_ch;
    double          *_max_offset_per_ch;
    double          *_min_gain_per_ch;
    double          *_max_gain_per_ch;
    double          *_min_imeas_err_per_ch;
    double          *_max_imeas_err_per_ch;

    double          cmpOut;
    csc::UINT32     BS_CMP_READ_SAMPLES;
    double          BS_PDF_LO;
    double          BS_PDF_HI;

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

};

#endif // __CSCDCPPMUCALMI_COMP_LS_H__
