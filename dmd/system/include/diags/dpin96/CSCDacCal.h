#pragma once
//****************************************************************************
//* Copyright(c) Credence Systems Inc. , 2006
//*
//* Version:       1.0
//*
//* Date:          June, 08, 2006
//*
//* Author:        Cheng-Wei Lee
//*
//* Description:   This is the header file for DAC calibration  
//*               
//****************************************************************************
#ifndef CSCDACCAL_H
#define CSCDACCAL_H

#include "DPIN96CardImp.h"
#include "DiagDisplayUtil.h"

class CTaskBase;
class CSCDCCalUtil;

class CSCDacCal
{

public:
 
 CSCDacCal(unsigned int slot, CTaskBase *iface);
 ~CSCDacCal(void);

 void           DacCalSetCalFVType(csc::UINT32 channel);
 void           DacCalRestoreCalFVType(csc::UINT32 channel);
 void           DacCalSetFvRange(csc::UINT32 channel, csc::UINT32 range);
 void           DacCalRestoreFvRange(csc::UINT32 channel);

 void           DacCalSetDisableVSense(csc::UINT32 pin);
 void           DacCalRestoreDisableVSense(csc::UINT32 channel);
 void           DacCalSetEnableMonitor(csc::UINT32 pin);
 void           DacCalRestoreMonitor(csc::UINT32 pin);
 void           DacCalSetAdcRelay(csc::UINT32 relay);
 void           DacCalRestoreAdcRelay(void);
 void           DacCalSetPeGrpSel(csc::UINT32 channel);
 void           DacCalRestorePeGrpSel(void);
 void           DacCalSetPinGain(csc::UINT32 channel, csc::UINT16 gain);
 void           DacCalRestorePinGain(csc::UINT32 channel);
 void           DacCalSetPinOffset(csc::UINT32 channel, csc::UINT16 offset);
 void           DacCalRestorePinOffset(csc::UINT32 channel);
 void           DacCalSetForceDac(csc::UINT32 channel, double range,
                                                        double force);
 void           DacCalRestoreForceDac(csc::UINT32 channel, double range);

 void           DacCalInit(void);
 int            DacCalGainCal(void);
 int            DacCalOffsetCal(void);
 int            DacCalRunCalibration(void);

 CSCDPIN96CardImp *             dac_cal_service;

private:
 csc::UINT32                    dac_cal_slot;

 CTaskBase *                    dac_cal_interface;
 CSCMessageDriverInterface *    dac_cal_msg_iface;
 CSCDCCalUtil *                 dac_cal_util;

 CSCSDPIN96Nvm *                dac_cal_dpin96_nvm;

 csc::UINT32                    dac_cal_brd_offset;

 csc::UINT32                    dac_cal_save_ppmu_diag;
 csc::UINT32                    dac_cal_save_ppmu_vr;
 csc::UINT32                    dac_cal_save_ppmu_ext_f_s;
 csc::UINT32                    dac_cal_save_pe_cent_mntr;
 csc::UINT16                    dac_cal_save_pin_gain;
 csc::UINT16                    dac_cal_save_pin_offset;
 double                         dac_cal_save_vforce;
 csc::UINT32                    dac_cal_save_adc_in_rly_cntl;
 csc::UINT32                    dac_cal_save_pe_grp_sel;

 double                         dac_cal_offset_array[NUM_CH_D96 / 2];

 CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

};

#endif // CSCDACCAL_H
