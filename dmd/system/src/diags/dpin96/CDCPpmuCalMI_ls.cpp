
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMI_ls.cpp $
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

#include "CDCPpmuCalMI_ls.h"
#include "DiagCommonValues.h"
#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>
#include <unistd.h>                     // usleep()
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "UtilImpl.h"


#define MIP_NUM_VRANGE_TESTING          2       // 1 : VR1 only
                                                // 2 : VR1 & VR2
                                                // 3 : VR2 only
#define CAL_GAIN_LIMIT_SEARCH           0
#define CAL_OFFSET_LIMIT_SEARCH         0

#define NEW_VERSION_CMRR_ENABLE         0
#define NEW_VERSION_CMRR_DEBUG_ENABLE   0
//**************************************************************************
//* if (NEW_SETIP_CMRR == 1)
//*    {
//*     Force voltage to the current channel and force current to next channel
//*    }
//* else
//*    {
//*     Force current to the current channel and force voltage to next channel
//*    }
//***************************************************************************
#define NEW_SETUP_CMRR                  0

using namespace std;
using namespace pate;
using namespace CSC::DMD;

//static unsigned int FI_DLY=1000;   // [us]
static unsigned int FI_DLY=800;   // [us]
const double Vcm = 1.6;     // Common mode voltage

#if (NEW_VERSION_CMRR_ENABLE)
//*******************************************************************
//* The vload_low and vload_high are hard coded here.
//* According to Venus spec., the values should be defined as
//* vload_low  = (Vcc + Vee) / 2 - 4;
//* vload_high = (Vcc + Vee) / 2 + 4;
//*
//* The Values are used,
//* Vcc        =  5.0V;
//* Vee        = 0.0V;
//* Vcntr      =  (5.0 + 0.0) / 2 = 2.0;
//* vload_low  =  0.0;
//* vload_high =  5.0;
//*******************************************************************
const double vload_low  = 0.0;
const double vload_high = 5.0;
const double vload_cntr = (vload_high + vload_low) / 2.0;

class t_cmrr_record {
public:
 double         CmrrGain[NUM_CH_D96][pate::NUM_IR];
 double         CmrrOffset[NUM_CH_D96][pate::NUM_IR];
};

static class t_cmrr_record  CmrrRecord;
#endif  // NEW_VERSION_CMRR_ENABLE

#define N_VPMU_CH   1
//#define USE_ALL_NEXT_GRP_CH

static const char *GRPNames[] = { "ch#0..23", "ch#23..47", "ch#48..71", "ch#72..95" };

#if (0)
static const double OFFSET_COR_MAX[8] = {// 5% of Imax
    0.1e-6, 0.4e-6, 1.6e-6, 6.4e-6, 25.6e-6, 0.1e-3, 0.4e-3, 1.6e-3};
#else
static const double OFFSET_COR_MAX[8] = {// 10% of Imax + 80 nA
    (2.0e-6   * 0.1) + 80.0e-9, (8.0e-6   * 0.1) + 80.0e-9,
    (32.0e-6  * 0.1) + 80.0e-9, (128.0e-6 * 0.1) + 80.0e-9,
    (512.0e-6 * 0.1) + 80.0e-9, (2.0e-3   * 0.1) + 80.0e-9,
    (8.0e-3   * 0.1) + 80.0e-9, (32.0e-3  * 0.1) + 80.0e-9 };
#endif

static const double MI_GAIN_COR_MAX = 2.2;
static const double MI_GAIN_COR_MIN = 0.2;

#if 0
//---------------------------------------------------------------------------
//##ModelId=41421CAC0163
double CSCDCPpmuCalMI_ls::getMI(unsigned ch, int range, double Vload)
{
   double val;
   dpin->convertRawIMeasToPPmuIMeas(ch, adcMeasVolt(), IR_range[range], Vload/*FV*/, val);
   return val;
}
#endif
//---------------------------------------------------------------------------
CSCDCPpmuCalMI_ls::CSCDCPpmuCalMI_ls(TDpinCard* _dpin, unsigned _base_ch,
   unsigned _N, CTaskBase *taskWrapper, CSCDCCalUtil *calUtil)
   : dpin(_dpin), m_DCInterface(taskWrapper), m_calUtil(calUtil)
{
    dpin        = _dpin;
    nvm         = dpin->getNvm();

    selChnls = 0;//m_DCInterface->GetFirstSelectedChannelID();

    /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
    TCdParams  params = {21, 0, 0, 111};
    dpin->cd_setParams(params);
    //dpin->init(0);  // init() is called in CSCDCPpmuCalMI class

    num_ch      = CSCDCCalCommon::getNumCh();
    num_pate    = num_ch / 2;
    ALL_CH      = RT_VP_ALL_CH;
    numPEGrpCh  = dpin->getNumPEGrpCh();
    //m_calUtil->setExecuted(false);
    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);    // BJW, 2005-09-22
    N           = _N;
    base_ch     = _base_ch;
    end_ch      = base_ch + N;
    n_base_ch   = (((base_ch + numPEGrpCh)/numPEGrpCh)*numPEGrpCh) % num_ch;
#ifdef USE_ALL_NEXT_GRP_CH
    n_end_ch    = n_base_ch + numPEGrpCh;
#else
    n_end_ch = n_base_ch + N_VPMU_CH;
#endif
    m_calUtil->set_name("DCPpmuCalMI_ls");
    m_calUtil->set_desc("Do PPMU MI diag/cal/ver for all current ranges (4 group x 24 channels).");
    DAC_CP1     = new double [num_ch];
    DAC_CP2     = new double [num_ch];
    DAC_CP3     = new double [num_ch];
    m1          = new double [num_ch];
    m2          = new double [num_ch];
    gain_cor    = new double [num_ch];
    offset_cor  = new double [num_ch];
    all_pass    = new bool [num_ch];
    offset_per_ch      = new double [num_ch];
    _min_offset_per_ch = new double [num_ch];
    _max_offset_per_ch = new double [num_ch];
    _min_gain_per_ch   = new double [num_ch];
    _max_gain_per_ch   = new double [num_ch];
    _min_imeas_err_per_ch   = new double [num_ch];
    _max_imeas_err_per_ch   = new double [num_ch];
    FOR_EACH_CH  {
       all_pass[ch] = true;
       _min_offset_per_ch[ch] =  1e99;
       _max_offset_per_ch[ch] = -1e99;
       _min_gain_per_ch[ch]   =  1e99;
       _max_gain_per_ch[ch]   = -1e99;
       _min_imeas_err_per_ch[ch]   =  1e99;
       _max_imeas_err_per_ch[ch]   = -1e99;
    }

    volt_type = Level_V_IForce;
    VR = VRangeSelect_VR1;
    TDCLvlParam *p = &DCLvlParam[volt_type][VRangeSelect_VR1];
    CP1 = p->CP1; CP2 = p->CP2; TP0 = p->TP0;
}

//---------------------------------------------------------------------------
CSCDCPpmuCalMI_ls::~CSCDCPpmuCalMI_ls()
{
    delete [] DAC_CP1;
    delete [] DAC_CP2;
    delete [] DAC_CP3;
    delete [] m1;
    delete [] m2;
    delete [] gain_cor;
    delete [] offset_cor;
    delete [] all_pass;
    delete [] offset_per_ch;
    delete [] _min_offset_per_ch;
    delete [] _max_offset_per_ch;
    delete [] _min_gain_per_ch;
    delete [] _max_gain_per_ch;
    delete [] _min_imeas_err_per_ch;
    delete [] _max_imeas_err_per_ch;
}

//---------------------------------------------------------------------------
//##ModelId=41421CAC0133
void CSCDCPpmuCalMI_ls::CalcGainOffsetCorrections()
{
double m1;
   stringstream common;
   common << "Calibrate PPMU MI" << IR;
   common << " using PPMU FV (REF=" << Levels[Level_V_IForce].name << "))";

   string comment_gain = string("gain,  ") + common.str();
   string comment_offset = string("offset,  ") + common.str();
   const int inc_gain = 2;
   try {
      FOR_EACH_GRP_SEL_CH {

         // Cal points 2 and 3 (+0.8*IR and -0.3*IR) are used to calculate gain.
         if ((CP3-CP2) == 0) {
            m1 = 1.0;
            sout << "Warning:  divide by zero, "
               << __FILE__ << " " << __LINE__ << endl;
            m_DCInterface->Trace(sout, keDCTRACE_TERSE);
         }
         else {
            // m1 = (y3-y2)/(x3-x2);
            // gain_correction = 1.0/m1;
            m1 = (DAC_CP3[ch] - DAC_CP2[ch]) / ((CP3 - CP2)*IR_range[IR]);
         }
         gain_cor[ch] = 1.0 / m1;
         // CP1 = 0.0, so we can use it directly as the offset measurement.
         double offset = DAC_CP1[ch] ;
         offset_cor[ch] = -offset;
#if 0
         if (ch<3) {
             sout << "ch#" << ch << "  DAC_CP1=" << DAC_CP1[ch] << "  DAC_CP2=" << DAC_CP2[ch]
                  << "  gain_cor = " << gain_cor[ch] << "  offset_cor = " << offset_cor[ch] << endl;
             m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
         }
#endif
       //  bool gain_pass = (gain_cor[ch] > MI_GAIN_COR_MIN) &&
        //       (gain_cor[ch] < MI_GAIN_COR_MAX);
         bool gain_pass = m_DCInterface->m_dlog->DLog(IR*inc_gain, comment_gain.c_str(), gain_cor[ch], MI_GAIN_COR_MIN,  MI_GAIN_COR_MAX, U_NULL, "", DiagSupportLib::GetSlotNumber(), ch);

         nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR),
               CAL/*test_mode*/, GAIN/*gain_offset*/, gain_pass/*pass*/);
         if (!gain_pass) {
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
         }
	 all_pass[ch] &= gain_pass;
        // bool offset_pass = (offset_cor[ch] > -OFFSET_COR_MAX[IR]) &&
        //       (offset_cor[ch] < OFFSET_COR_MAX[IR]);
         bool offset_pass = m_DCInterface->m_dlog->DLog(IR*inc_gain + 1, comment_offset.c_str(), offset_cor[ch], -OFFSET_COR_MAX[IR],  OFFSET_COR_MAX[IR], U_A, "", DiagSupportLib::GetSlotNumber(), ch);

         nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR),
               CAL/*test_mode*/, OFFSET/*gain_offset*/, offset_pass/*pass*/);
         if (!offset_pass) {
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
         }
	 all_pass[ch] &= offset_pass;
         //m_DCInterface->SetChannelResult( ( all_pass[ch] ) ? keTR_PASSED:keTR_FAILED, ch );
      }

   } catch(...)
   {
      char ss[100];
      sprintf(ss, ">>>ERROR: CDCPpmuCalMI, ch=%d", ch);
      sout << ss << endl;
      m_DCInterface->Trace(sout, keDCTRACE_TERSE);
   }
}

#if (MIP_TEST_ENABLE)
//***********************************************************************
//* 1. Turn on MIP_TEST_ENABLE flag in the file
//*    include/diags/dpin96/CDCPpmuCalMI_ls.h to enable the test.
//* 2. Uncomment lines in the file sys/intDcTaskTree.xml
//***********************************************************************

const int    mip_read_count =   100;

//**********************************************************************
//*                     ^ Current                                      *
//*   (-1.0V, FullRange)|                                              *
//*          (1) @------+-----------------@ (3.2V, +FullRange)         *
//*              |      |              (7) \                           *
//*              |      |                   \                          *
//*              |      |                    \                         *
//*              |      |                     \                        *
//*              |      |                      \                       *
//*          (2) |      |(3)                    \ (6)                  *
//*  ------------@------@------------------------@-----------> Voltage *
//*   (-1.0V,0.0A)\     |(0.0V, 0.0A)            |(6.5V, 0.0A)         *
//*                \    |                        |                     *
//*                 \   |                        |                     *
//*                  \  |                        |                     *
//*                   \ |                        |                     *
//*                    \|(4)                     |(5)                  *
//*                     @------------------------@ (6.5V, -FullRange)  *
//*                     | (0.0V, -FullRange)                           *
//*                     |                                              *
//*                     |                                              *
//**********************************************************************
const int      trapez_volt_tst_pts                      = 4;
const int      trapez_curr_tst_pts[trapez_volt_tst_pts] = { 2, 2, 2, 1};
const double   trapez_Volt_Select[2][trapez_volt_tst_pts] = {
                                                        { -1.0, 0.0,  6.5, 3.2},
//                                                      { -1.0, 0.0, 11.0, 8.0}
                                                        { -1.0, 0.0, 10.0, 8.0}
                                                       };
const double   trapez_Curr_Select[(int)NUM_IR][trapez_volt_tst_pts][2] = {
                             { { IR_range[0], 0.0}, { 0.0, -1.0*IR_range[0]},
                               { -1.0*IR_range[0], 0.0}, { IR_range[0], 0.0} },
                             { { IR_range[1], 0.0}, { 0.0, -1.0*IR_range[1]},
                               { -1.0*IR_range[1], 0.0}, { IR_range[1], 0.0} },
                             { { IR_range[2], 0.0}, { 0.0, -1.0*IR_range[2]},
                               { -1.0*IR_range[2], 0.0}, { IR_range[2], 0.0} },
                             { { IR_range[3], 0.0}, { 0.0, -1.0*IR_range[3]},
                               { -1.0*IR_range[3], 0.0}, { IR_range[3], 0.0} },
                             { { IR_range[4], 0.0}, { 0.0, -1.0*IR_range[4]},
                               { -1.0*IR_range[4], 0.0}, { IR_range[4], 0.0} },
                             { { IR_range[5], 0.0}, { 0.0, -1.0*IR_range[5]},
                               { -1.0*IR_range[5], 0.0}, { IR_range[5], 0.0} },
                             { { IR_range[6], 0.0}, { 0.0, -1.0*IR_range[6]},
                               { -1.0*IR_range[6], 0.0}, { IR_range[6], 0.0} },
                             { { IR_range[7], 0.0}, { 0.0, -1.0*IR_range[7]},
                               { -1.0*IR_range[7], 0.0}, { IR_range[7], 0.0} },
                          };

//**********************************************************************
//*                     ^ Current                                      *
//*                     |                                              *
//*                     |                     @                        *
//*                     |                 (1.638V, 0.8*FullRange)      *
//*                     |                                              *
//*                     |                                              *
//*                     |                                              *
//*                     |                                              *
//*                     |                                              *
//*  -------------------@------------------------------------> Voltage *
//*                     |(0,0)                                         *
//*                     |                                              *
//*                     |                                              *
//*             @       |                                              *
//*       (-0.614V,     |                                              *
//*   -0.3*FullRange)   |                                              *
//*                     |                                              *
//*                     |                                              *
//*                                                                    *
//**********************************************************************
const int      tri_volt_tst_pts                   = 3;
const int      tri_curr_tst_pts[tri_volt_tst_pts] = { 1, 1, 1};
const double   tri_Volt_Select[2][tri_volt_tst_pts] =
                                                      {{ -0.614, 0.0, 1.638},
                                                       { -0.614, 0.0, 1.638}};
const double   tri_Curr_Select[(int)NUM_IR][tri_volt_tst_pts][1] = {
                           { { -0.3*IR_range[0]}, {0.0}, { 0.8*IR_range[0]} },
                           { { -0.3*IR_range[1]}, {0.0}, { 0.8*IR_range[1]} },
                           { { -0.3*IR_range[2]}, {0.0}, { 0.8*IR_range[2]} },
                           { { -0.3*IR_range[3]}, {0.0}, { 0.8*IR_range[3]} },
                           { { -0.3*IR_range[4]}, {0.0}, { 0.8*IR_range[4]} },
                           { { -0.3*IR_range[5]}, {0.0}, { 0.8*IR_range[5]} },
                           { { -0.3*IR_range[6]}, {0.0}, { 0.8*IR_range[6]} },
                           { { -0.3*IR_range[7]}, {0.0}, { 0.8*IR_range[7]} },
                          };

#if (CHARACTERIZATION_TOOL_ENABLE)
//*************************************************************************
//* 1 .Turn on flag CHARACTERIZATION_TOOL_ENABLE in the file
//*    include/diags/dpin96/CDCPpmuCalMI_ls.h to enable these tools
//* 2. Uncomment lines in the file sys/intDcTaskTree.xml
//*************************************************************************

//*************************************************************************
//* This routine is used to calculate the resistance on Ex-Force relay,
//* the best result is from IRange 7. We may ignore the data from the rest
//* of IRange, because the bigger current range resistors may introduce
//* more error in our calculations.
//*************************************************************************
bool
CSCDCPpmuCalMI_ls::VenusResistorVerify(void)
{

    int                 slot;
    int                 index;
    double              meas1;
    double              meas2;
    double              base[16];
    double              resistor;
    double              relay;
    double              vol_hi;
    csc::UINT32         nextch;
    IRangeSelect        range;
    CSCDPIN96PlanetATE *planet;

    bool                ret_val = true;

    slot    = dpin->getSlot();

    m_DCInterface->Trace(sout, keDCTRACE_TERSE);

    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);       // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);// disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);        // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);        // disconnect all ch from calBus
    }

    planet = dpin->getpPate();

    dpin->setBPCalBusRelay(false);            // Open the Cal bus

    //******************************************************
    //* Connect ADC to monitor
    //******************************************************
    dpin->writePageDPIN96Reg(dpin96::Page_IC_0,
                                A_ANS_ADC_IN_RLY_CNTL, monitor_to_adcin);

//***************************************************************************
//*Mod Slot  Ch  Rng  SenseResistor    Voltage        Measure       Adj(Meas)     Resistance    R(ExtF relay)
//*=== ====  ==  ===  =============  ============  =============  =============  =============  =============
//***************************************************************************
    sout << "Mod Slot  Ch  Rng  SenseResistor    Voltage        Measure    ";
    sout << "   Adj(Meas)     Resistance    R(ExtF relay)" << endl;
    sout << "=== ====  ==  ===  =============  ============  ============= ";
    sout << " =============  =============  =============" << endl;
    m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);

    for (range = IRangeSelect_IR0; range < NUM_IR;
                                range = (IRangeSelect)(range + 1)) {
        FOR_EACH_GRP_SEL_CH {
            //******************************************************
            //* Keep the next channel in the same pin group
            //******************************************************
            if (ch % 2 == 0)    nextch = ch + 1;
            else                nextch = ch - 1;

            //******************************************************
            //* Setup for current channel
            //******************************************************
            planet->setPpmuFiFv(ch, 0);         // Force voltage
            planet->setPpmuPpmuEn(ch, 1);       // Enable PPMU-EN
            planet->setPpmuLoop(ch, 0);         // Enable small loop
            planet->setIRangeByPin(ch, range);
            planet->loadPateData(ch, A_PE_PPMU_EXT_F_S, En_Ext_Force_On |
                                                        En_Ext_Sense_Off);

            //******************************************************
            //* Setup for next channel
            //******************************************************
            planet->setPpmuFiFv(nextch, 0);         // Force voltage
            planet->setPpmuPpmuEn(nextch, 1);       // Enable PPMU-EN
            planet->setPpmuLoop(nextch, 0);         // Enable small loop
            planet->setIRangeByPin(nextch, range);
            planet->loadPateData(nextch, A_PE_PPMU_EXT_F_S, En_Ext_Force_On |
                                                       En_Ext_Sense_Off);

            planet->setPpmuSelMv(nextch, 1);        // Sel_MV = 1
            planet->setPpmuSelMuDiag(nextch, 0);    // Sel-MU-Diag = 0
            planet->setPpmuSelMu(nextch, 0);        // Sel_MU = 0
            dpin->setCalBusMon(nextch, true);       // Connect to monitor

            //******************************************************
            //* Connect bank relays
            //******************************************************
            m_calUtil->setPPmuBankRelays(true, 0x01 << (ch / 24));

            //**********************************************************
            //* To figure out the leakage for different voltages
            //**********************************************************
            index = 0;
            for (vol_hi = 0.0; vol_hi <= 5.0; vol_hi+=1.0) {
                dpin->setVForce(ch,     VRange_VR1_Val, vol_hi);
                dpin->setVForce(nextch, VRange_VR1_Val, vol_hi);
                CSCUtilImpl::DMD_wait(0.005);            // Wait 5 ms
                base[index] = adcMeasVolt();
                base[index] = base[index] * IR_range[range];
                index++;
            }

            //*************************************************************
            //* Measure the current through voltage drop from 0.0V to 5.0V
            //* Use the current to calculate the resistance on the circuit
            //* Use the data from IRang 7 will be the best results,
            //* because the smaller IRange resistors will introduce less
            //* error into the final data.
            //*************************************************************
            index = 0;
            dpin->setVForce(nextch, VRange_VR1_Val, 0.0);
            for (vol_hi = 0.0; vol_hi <= 5.0; vol_hi+=1.0) {
                dpin->setVForce(ch, VRange_VR1_Val, vol_hi);
                CSCUtilImpl::DMD_wait(0.005);            // Wait 5 ms

                meas1 = adcMeasVolt();
                meas2 = meas1 * IR_range[range];
#               if (NEW_VERSION_CMRR_ENABLE)
                {
                   double       cmrr_adj;

#                  if (NEW_VERSION_CMRR_DEBUG_ENABLE)
                   printf("ch=%d range=%d gain=%e off=%e\n", ch, range,
                                CmrrRecord.CmrrGain[ch][range],
                                CmrrRecord.CmrrOffset[ch][range]);
#                  endif  // NEW_VERSION_CMRR_DEBUG_ENABLE
                   cmrr_adj = meas2 * CmrrRecord.CmrrGain[ch][range] +
                                CmrrRecord.CmrrOffset[ch][range];
#                  if (NEW_VERSION_CMRR_DEBUG_ENABLE)
                   printf("m1=%e adj=%e ", meas2, cmrr_adj);
#                  endif  // NEW_VERSION_CMRR_DEBUG_ENABLE
                   meas2 = meas2 - (vol_hi - vload_cntr ) * cmrr_adj;
#                  if (NEW_VERSION_CMRR_DEBUG_ENABLE)
                   printf("m2=%e ", meas2);
#                  endif  // NEW_VERSION_CMRR_DEBUG_ENABLE
                }
#               endif
                meas2   = ((meas2) * (nvm->getPpmuMIGainCor(ch,range)) +
                                    nvm->getPpmuMIOffsetCor(ch, range) + 0.0);
#               if (NEW_VERSION_CMRR_DEBUG_ENABLE)
                printf("m3=%e\n", meas2);
#               endif  // NEW_VERSION_CMRR_DEBUG_ENABLE

                sout << " s" << setw(1) << slot << "   ";
                sout << setw(2) << ch << "  r" << setw(1) << range << "    ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << R_sense[range] << "  " << vol_hi << "  ";
                if (meas2 < 0.0)            sout << "-";
                else                        sout << " ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << abs(meas2) << "  ";
                if (meas2 - base[index] < 0.0)  sout << "-";
                else                            sout << " ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << abs(meas2-base[index]) << "  ";
                resistor = -(vol_hi / (meas2 - base[index]));
                if (resistor < 0.0)         sout << "-";
                else                        sout << " ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << abs(resistor) << "  ";
                relay = (resistor - 2.0 * R_sense[range]) / 2.0;
                if (relay < 0.0)            sout << "-";
                else                        sout << " ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << abs(relay) << endl;
                m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
                index++;
            }

            m_calUtil->setPPmuBankRelays(false, 0x01 << (ch / 24));

            planet->setCalBusFS(ch, false);     // Force off/Sense off
            planet->setPpmuLoop(ch, 1);         // Enable loop
            planet->setPpmuPpmuEn(ch, 0);       // Disable PPMU-EN

            dpin->setCalBusMon(nextch, false);  // Connect to monitor

            planet->setCalBusFS(nextch, false); // Force off/Sense off
            planet->setPpmuLoop(nextch, 1);     // Enable loop
            planet->setPpmuPpmuEn(nextch, 0);   // Disable PPMU-EN

        }
    }

    dpin->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL, 0);

    return(ret_val);

}       // end VenusResistorVerify

//*************************************************************************
//* This routine is used to verify the accuracy of force voltage
//*************************************************************************
bool
CSCDCPpmuCalMI_ls::PpmuVForceVerify(
    CSCHP34401AMeter *  meter,
    double              vrange,
    double              start_voltage,
    double              end_voltage
)
{

    CSCDPIN96PlanetATE *planet;
    IRangeSelect        range;

    csc::UINT32         nextch;

    int                 slot;
    int                 volt;
    double              volt_step;
    double              meas;
    double              error;

    bool                ret_val = true;

    slot    = dpin->getSlot();

    m_DCInterface->Trace(sout, keDCTRACE_TERSE);

    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);       // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);// disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);        // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);        // disconnect all ch from calBus
    }

    planet = dpin->getpPate();

    //******************************************************
    //* Connect BI_CAL_BUS_RLY
    //******************************************************
    dpin->setBPCalBusRelay(true);

    //*************************************************************************
    //* PPMU Imeas
    //*
    //* Range(+Full range)   Resolution   Accuracy(%/offset)   Setting time(us)
    //* =======================================================================
    //* 0.032(32mA)          9.76563E-07      1/320uA             800
    //* 0.008(8mA)           2.44141E-07      1/80uA              3200
    //* 0.002(2mA)           6.10352E-08      1/20uA              6400
    //* 5.12E-04(512uA)      1.56250E-08      1/5uA               12800
    //* 1.28E-04(128uA)      3.90625E-09      1/1.25uA            25600
    //* 3.20E-05(32uA)       9.76563E-10      1/320nA             51200
    //* 8.00E-06(8uA)        2.44141E-10      1/80nA              102400
    //* 2.00E-06(2uA)        6.10352E-11      1/25nA              204800
    //*
    //* Because the setting time for rage 6 and 7 is not able to help me
    //* extract the stable readings, 3.6 ms is a roughly picking waiting
    //* period according to the experiment on engineering models.
    //*************************************************************************

//***************************************************************************************
//Mod  Slot  Ch  IRange  VRange    Current        Voltage        Measure        Error
//===  ====  ==  ======  ======  ============  =============  =============  =============
//***************************************************************************************
    sout << "Mod  Slot  Ch  IRange  VRange    Current        Voltage      ";
    sout << "  Measure        Error" << endl;
    sout << "===  ====  ==  ======  ======  ============  =============  ";
    sout << "=============  =============" << endl;
    m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
    for (range = IRangeSelect_IR0; range < NUM_IR;
                                range = (IRangeSelect)(range + 1)) {
        FOR_EACH_GRP_SEL_CH {
            //******************************************************
            //* Keep the next channel in the same pin group
            //******************************************************
            if (ch % 2 == 0)    nextch = ch + 1;
            else                nextch = ch - 1;

            //******************************************************
            //* Setup for current channel
            //******************************************************
            planet->setPpmuFiFv(ch, 0);         // Force voltage
            planet->setPpmuPpmuEn(ch, 1);       // Enable PPMU-EN
            planet->setCalBusFS(ch, true);      // Force on/Sense on/
                                                // CPU_SV on/ SEL_RT_SV off
            planet->setPpmuMiMv(ch, 1);         // MI/MV = 1, measure current
            planet->setPpmuLoop(ch, 1);         // Enable loop
            planet->setPpmuSelMv(ch, 0);        // Sel_MV = 0
            dpin->setIRangeByPin(ch, range);

            //******************************************************
            //* Setup for next channel
            //******************************************************
            planet->setPpmuFiFv(nextch, 1);     // Force current
            planet->setPpmuPpmuEn(nextch, 1);   // Enable PPMU-EN
            planet->setCalBusFS(nextch, true);  // Force on/Sense on/
                                                // CPU_SV on/ SEL_RT_SV off
            planet->loadPateData(nextch, A_PE_PPMU_EXT_F_S, En_Ext_Force_On |
                                                        En_Ext_Sense_Off);
            planet->setPpmuMiMv(nextch, 0);     // MI/MV = 0, measure voltage
            planet->setPpmuLoop(nextch, 1);     // Enable loop
            dpin->getpPate()->loadPateData(nextch,A_PE_CPU_FORCE,CPU_SV_0_Off);
            dpin->setIRangeByPin(nextch, range);

            //******************************************************
            //* Connect bank relays
            //******************************************************
            m_calUtil->setPPmuBankRelays(true, 0x01 << (ch / 24));

            dpin->setPPmuIForce(nextch, IR_range[range], -1.0*IR_range[range]);
            for (volt_step = start_voltage; volt_step <= end_voltage;
                 volt_step = volt_step + 1.0) {
                dpin->setVolt(ch, Level_V_VForce, vrange, volt_step);

                CSCUtilImpl::DMD_wait(0.005);            // Wait 5 ms

                //**************************************************
                //* Measure dut voltage using external meter
                //**************************************************
                sout << "s" << setw(1);
                sout << slot << "    " << setw(2) << setfill('0') << ch;
                sout << "  IR" << setw(1) << range << "     VR" << setw(1);
                if      (vrange == 4.0)         volt = 0;
                else if (vrange == 8.0)         volt = 1;
                else                            volt = 2;
                sout << volt << "     ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << IR_range[range] << "  ";
                if (volt_step < 0.0)            sout << "-";
                else                            sout << " ";
                sout << setiosflags(ios_base::scientific) << setw(9)
                     << abs(volt_step) << "  ";
                meter->confVoltRng(defaultVolt, 1);
                if (meter->readMeter(meas) >0) {
                    error = meas - volt_step;
                    if (meas < 0.0)           sout << "-";
                    else                      sout << " ";
                    sout << setiosflags(ios_base::scientific) << setw(9)
                         << abs(meas) << "  ";
                    if (error < 0.0)          sout << "-";
                    else                      sout << " ";
                    sout << setiosflags(ios_base::scientific) << setw(9)
                         << abs(error) << endl;
                }
                else {
                    ret_val = false;
                    sout << "XXXXXXXXXXXXX  XXXXXXXXXXXXX" << endl;
                }
                m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
            }

            m_calUtil->setPPmuBankRelays(false, 0x01 << (ch / 24));

            planet->setCalBusFS(ch, false);     // Force off/Sense off
            planet->setPpmuLoop(ch, 0);         // Enable loop
            planet->setPpmuPpmuEn(ch, 0);       // Disable PPMU-EN

            planet->setCalBusFS(nextch, false); // Force off/Sense off
            planet->setPpmuLoop(nextch, 0);     // Enable loop
            planet->setPpmuPpmuEn(nextch, 0);   // Disable PPMU-EN
        }
    }

    return(ret_val);

}  // PpmuVForceVerify
#endif  // CHARACTERIZATION_TOOL_ENABLE

//*************************************************************************
//*
//*************************************************************************
void
CSCDCPpmuCalMI_ls::GetMIPerformPoint(
 int            seven_pts,
 int            percent,
 int            irange,
 int            vrange,
 int            index,
 double *       volt,
 double *       curr
)
{

    int         i;
    int         v_tst_pts;
    const int * c_tst_pts;
    double      factor;

    factor  = (double)(percent) / 100.0;
    if (seven_pts) {
        v_tst_pts = trapez_volt_tst_pts;
        c_tst_pts = trapez_curr_tst_pts;
    }
    else {
        v_tst_pts = tri_volt_tst_pts;
        c_tst_pts = tri_curr_tst_pts;
    }

    for (i = 0; i < v_tst_pts; i++) {
        if (index < *(c_tst_pts + i)) break;
        index -= *(c_tst_pts + i);
    }

    if (seven_pts) {
       *volt = trapez_Volt_Select[vrange-1][i];
       *curr = trapez_Curr_Select[irange][i][index] * factor;
    }
    else {
       *volt = tri_Volt_Select[vrange-1][i];
       *curr = tri_Curr_Select[irange][i][index] * factor;
    }

} // end CSCDCPpmuCalMI_ls::GetMIPerformPoint

//*************************************************************************
//*
//*************************************************************************
bool
CSCDCPpmuCalMI_ls::MIPerformance(
    CSCK2420Meter *     meter,
    int                 seven_pts,
    int                 percent,
    int                 display_error
)
{
    CSCDPIN96PlanetATE *planet;
    IRangeSelect        range;
    int                 vrange;
    int                 vbegin;
    int                 vend;
    int                 i;
    int                 j;
    int                 k;
    int                 m;
    int                 slot;
    int                 volt_tst_pts;
    int                 curr_tst_pts;
    double              Volt_Select;
    double              Curr_Select;
    double              meas1;
    double              meas2;
    double              errors1;
    double              epercent1;
    double              errors2;
    double              epercent2;
#   if (NEW_VERSION_CMRR_ENABLE)
    double              meas3;
    double              errors3;
    double              epercent3;
#   endif // NEW_VERSION_CMRR_ENABLE
    double              factor;
    double              display;
    bool                result          = true;   // pass
    bool                header          = false;
    float               prev_curr       = -1000.0;

    factor  = (double)(percent) / 100.0;
    display = (double)display_error;
    slot    = dpin->getSlot();

    if (seven_pts)      m = 7;
    else                m = 3;

    for (i = 0; i < pate::NUM_IR; i++) {
        for (j = 0; j < m; j++) {
            mip_min[i][j]        =  1.0e99;
            mip_max[i][j]        = -1.0e99;
            mip_sum[i][j]        =  0.0;
            mip_square_sum[i][j] =  0.0;
        }
    }

    //*************************************************************************
    //* The longest time delay for current source setup is 3 ms.
    //* Reference: Keithley Model 2400 Series SourceMeter User's Guide
    //*            Page 3-13.
    //* The extra 1 ms is given for safety. 30 ms was suggested by Dean.
    //*************************************************************************
#   if (0)
    const double        meter_wait_time   = 0.004;  // 4 ms
    const double        err_allowance     = 0.75;
#   else
    const double        meter_wait_time   = 0.05;   // 50 ms
    const double        err_allowance     = 1.00;
#   endif

    //*************************************************************************
    //* PPMU Imeas
    //*
    //* Range(+Full range)   Resolution   Accuracy(%/offset)   Setting time(us)
    //* =======================================================================
    //* 0.032(32mA)          9.76563E-07      1/320uA             800
    //* 0.008(8mA)           2.44141E-07      1/80uA              3200
    //* 0.002(2mA)           6.10352E-08      1/20uA              6400
    //* 5.12E-04(512uA)      1.56250E-08      1/5uA               12800
    //* 1.28E-04(128uA)      3.90625E-09      1/1.25uA            25600
    //* 3.20E-05(32uA)       9.76563E-10      1/320nA             51200
    //* 8.00E-06(8uA)        2.44141E-10      1/80nA              102400
    //* 2.00E-06(2uA)        6.10352E-11      1/25nA              204800
    //*
    //* Because the setting time for rage 6 and 7 is not able to help me
    //* extract the stable readings, 3.6 ms is a roughly picking waiting
    //* period according to the experiment on engineering models.
    //*************************************************************************
    const double        pmu_wait_time[(int)NUM_IR] =
#   if (0)
                                { 0.2048, 0.1024, 0.0512, 0.0256, 0.0128,
                                  0.0064, 0.0036, 0.0036 };
#   else
                                //************************************
                                //* 10% more time delay is applied
                                //************************************
                                { 0.2252, 0.1126, 0.0563, 0.0281, 0.0140,
                                  0.0070, 0.0040, 0.0040 };
#   endif

    if (seven_pts == 1) volt_tst_pts = trapez_volt_tst_pts;
    else                volt_tst_pts = tri_volt_tst_pts;;

    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);       // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);// disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);        // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);        // disconnect all ch from calBus
        // dpin->setIRange(ch, 4/*IR=4, i.e 512uA range*/);
    }

    planet = dpin->getpPate();

    //******************************************************
    //* Connect ADC to monitor
    //******************************************************
    dpin->setADCRelays(true, monitor_to_adcin);

    //******************************************************
    //* Connect BI_CAL_BUS_RLY
    //******************************************************
    dpin->setBPCalBusRelay(true);

    //************************************************************************
    //*                 Imax            Rsense
    //*  IR0            2   uA          500K   Ohms
    //*  IR1            8   uA          125K   Ohms
    //*  IR2            32  uA          31.25K Ohms
    //*  IR3            128 uA          7.81K  Ohms
    //*  IR4            512 uA          1.95K  Ohms
    //*  IR5            2   mA          500    Ohms
    //*  IR6            8   mA          125    Ohms
    //*  IR7            32  mA          31.25  Ohms
    //************************************************************************
    switch (MIP_NUM_VRANGE_TESTING) {
        case 1:  vbegin = 1; vend = 1; break;
        case 3:  vbegin = 2; vend = 2; break;
        case 2:
        default: vbegin = 1; vend = 2; break;
    }
    for (vrange = vbegin; vrange <= vend; vrange++) {
    for (range = IRangeSelect_IR0; range < NUM_IR;
                                range = (IRangeSelect)(range + 1)) {
        FOR_EACH_GRP_SEL_CH {
            //******************************************************
            //* Setup for current channel
            //******************************************************
            planet->setPpmuFiFv(ch, 0);         // Force voltage
            planet->setPpmuPpmuEn(ch, 1);       // Enable PPMU-EN
            planet->setCalBusFS(ch, true);      // Force on/Sense on/
                                                // CPU_SV on/ SEL_RT_SV off
            planet->loadPateData(ch, A_PE_PPMU_EXT_F_S, En_Ext_Force_On |
                                                        En_Ext_Sense_Off);
               planet->setPpmuMiMv(ch, 1);         // MI/MV = 1, measure current
            planet->setPpmuLoop(ch, 1);         // Enable loop
            planet->setPpmuSelMv(ch, 0);        // Sel_MV = 0
            planet->setPpmuSelMuDiag(ch, 0);    // Sel-MU-Diag = 0
            planet->setPpmuSelMu(ch, 0);        // Sel_MU = 0
            dpin->setCalBusMon(ch, true);       // Connect to monitor
            dpin->setIRangeByPin(ch, range);

            //******************************************************
            //* Connect bank relays
            //******************************************************
            m_calUtil->setPPmuBankRelays(true, 0x01 << (ch / 24));
            m = 0;
            for (i = 0; i < volt_tst_pts; i++) {
                if (seven_pts == 1) {
                    curr_tst_pts = trapez_curr_tst_pts[i];
                       Volt_Select  = trapez_Volt_Select[vrange-1][i];
                }
                else {
                    curr_tst_pts = tri_curr_tst_pts[i];
                       Volt_Select  = tri_Volt_Select[vrange-1][i];
                }

                   dpin->setVolt(ch, Level_V_VForce, VR_range[vrange],
                                                                Volt_Select);
                CSCUtilImpl::DMD_wait(pmu_wait_time[range]);

                for (j = 0; j < curr_tst_pts; j++) {
                    if (seven_pts == 1) {
                        Curr_Select = trapez_Curr_Select[range][i][j];
                    }
                    else {
                        Curr_Select = tri_Curr_Select[range][i][j];
                    }

                    if (prev_curr != Curr_Select) {
                          meter->setSourceCurrentVal(
                                        -1.0 * Curr_Select * factor, range);
                       CSCUtilImpl::DMD_wait(meter_wait_time);
                       prev_curr = Curr_Select;
                    }

                    //******************************************************
                    //* For unknown reason, the measurement may take
                    //* long time to stablize
                    //******************************************************
                    for (k = 0; k < mip_read_count; k++) {
                        meas1 = adcMeasVolt();
                           meas1     = meas1 * IR_range[range];
                           meas2     = ((meas1) *
                                       (nvm->getPpmuMIGainCor(ch,range)) +
                                      nvm->getPpmuMIOffsetCor(ch, range) + 0.0);

                           errors2   = meas2 - (Curr_Select * factor);
                           epercent2 = errors2 * 100.0 / IR_range[range];
                           errors1   = errors2;
                           epercent1 = epercent2;

                           //**************************************************
                           //* Apply the calibration data
                           //**************************************************
#                          if (NEW_VERSION_CMRR_ENABLE)
                              {
                               double   cmrr_adj;

                               cmrr_adj = meas1 * CmrrRecord.CmrrGain[ch][range]
                                             + CmrrRecord.CmrrOffset[ch][range];
                               meas3 = meas1 -
                                     (Volt_Select - vload_cntr ) * cmrr_adj;
                               meas3 = ((meas3) *
                                     (nvm->getPpmuMIGainCor(ch,range)) +
                                     nvm->getPpmuMIOffsetCor(ch, range) + 0.0);
                               errors3   = meas3 - (Curr_Select * factor);
                               epercent3 = errors3 * 100.0 / IR_range[range];
                               errors1   = errors3;
                               epercent1 = epercent3;
                              }
#                          endif  // NEW_VERSION_CMRR_ENABLE

                           if (fabs(epercent1) <= err_allowance) break;
                           CSCUtilImpl::DMD_wait(0.001);            // Wait 1 ms
                       }
                       mip_sum[range][m]        += errors1;
                       mip_square_sum[range][m] += (errors1 * errors1);
                       if (errors1 > mip_max[range][m] ) {
                           mip_max[range][m] = errors1;
                       }
                       if (errors1 < mip_min[range][m] ) {
                           mip_min[range][m] = errors1;
                    }
                    m++;

                       if ((epercent1<=display)&&(epercent1>=(-1)*display)) {
                         continue;
                    }
                    if (!header) {
                        header = 1;
//**************************************************************************************************
//*               FS                     Exp
//*M  S Ch VR CR Current  Pt  VForce    Current    MeasCurr        Error       Error%
//*== = == == == ======== == ========= ========= ============= ============= ===========
//**************************************************************************************************
                        sout << endl;
                           sout << "               FS                     Exp ";
                           sout << endl;
                           sout << " S Ch VR CR Current  Pt  VForce    Curren";
                           sout << "t    MeasCurr        Error       Error%";
                           sout << endl;
                           sout << "== = == == == ======== == ========= =======";
                           sout << "== ============= ============= ===========";
                           sout << endl;
                           m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
                       }
                       sout << "N" << setw(1) << slot << " " << setw(2) << setfill('0') << ch;
                       sout << " V" << setw(1) << vrange << " C" << setw(1)
                            << range << " ";
                       sout << setprecision(2);
                       sout << setiosflags(ios_base::scientific)
                            << setw(8) << IR_range[range] << " ";
                       sout << " " << setw(1) << m << " ";
                       if (Volt_Select < 0.0)      sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(8)
                            << abs(Volt_Select) << " ";
                       if (Curr_Select < 0)        sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(8)
                            << abs(Curr_Select * factor) << " ";
                       sout << setprecision(6);
                       if (meas2 < 0.0)            sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(11)
                            << abs(meas2) << " ";
                       if (errors2 < 0.0)          sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(11)
                            << abs(errors2)<<resetiosflags(ios_base::scientific)
                            << " ";
                       sout << setprecision(4);
                       if (epercent2 < 0.0)        sout << "-";
                       else                        sout << " ";
                       sout << setprecision(5)
                            << setiosflags(ios_base::showpoint)
                            << abs(epercent2) << "%";
#if (0)
                       sout << setiosflags(ios_base::scientific) << setw(9)
                            << abs(epercent2)
                            << resetiosflags(ios_base::scientific) << " ";
#endif
                       sout << endl;
#                      if (NEW_VERSION_CMRR_ENABLE)
                       sout << "C" << setw(1) << slot << " " << setw(2) << setfill('0') << ch;
                       sout << " V" << setw(1) << vrange << " C" << setw(1)
                            << range << " ";
                       sout << setprecision(2);
                       sout << setiosflags(ios_base::scientific)
                            << setw(8) << IR_range[range] << " ";
                       sout << " " << setw(1) << m << " ";
                       if (Volt_Select < 0.0)      sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(8)
                            << abs(Volt_Select) << " ";
                       if (Curr_Select < 0)        sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(8)
                            << abs(Curr_Select * factor) << " ";
                       sout << setprecision(6);
                       if (meas3 < 0.0)            sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(11)
                            << abs(meas3) << " ";
                       if (errors3 < 0.0)          sout << "-";
                       else                        sout << " ";
                       sout << setiosflags(ios_base::scientific) << setw(11)
                            << abs(errors3)<<resetiosflags(ios_base::scientific)
                            << " ";
                       sout << setprecision(4);
                       if (epercent3 < 0.0)        sout << "-";
                       else                        sout << " ";
                       sout << setprecision(5)
                            << setiosflags(ios_base::showpoint)
                            << abs(epercent3) << "%";
#if (0)
                       sout << setiosflags(ios_base::scientific) << setw(9)
                            << abs(epercent3)
                            << resetiosflags(ios_base::scientific) << " ";
#endif
                       sout << endl;
#                      endif  // NEW_VERSION_CMRR_ENABLE
                       m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
                   }
               }

               m_calUtil->setPPmuBankRelays(false, 0x01 << (ch / 24));

               planet->setCalBusFS(ch, false);     // Force off/Sense off
               planet->setPpmuLoop(ch, 0);         // Enable loop
               dpin->setCalBusMon(ch, false);      // disconnect to monitor
               planet->setPpmuPpmuEn(ch, 0);       // Disable PPMU-EN
           }
        } // vrange
    }

    dpin->setBPCalBusRelay(false);
    dpin->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL, 0);

    return(result);

} // end CSCDCPpmuCalMI_ls::MIPerformance


#endif  // MIP_TEST_ENABLE

bool CSCDCPpmuCalMI_ls::Run( int hdrflag )
{
    bool overallResult = true;    // pass
//******************************************
    if (m_calUtil->runPretest(m_DCInterface)){
        //set_test_mode(DIAG);
        //sout << "CDCPpmuCalMI: Diagnostic PPMU MI HW......." << endl;
        //m_DCInterface->Trace(sout, keDCTRACE_MODERATE);
        for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {

            m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
            m_calUtil->add_details(IRNames[IR]);
            //if ( !execute(this) ) continue;

            FOR_EACH_GRP_SEL_CH {
               // just update run_pass status (for now)
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR),
                         DIAG/*test_mode*/, GAIN/*gain_offset*/, true/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR),
                         DIAG/*test_mode*/, OFFSET/*gain_offset*/, true/*pass*/);

               if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;

               //m_DCInterface->SetChannelResult(keTR_PASSED, ch);
            }
        }

    }
/*****************************************/
    if (m_calUtil->get_test_mode() == CAL) {
        //set_test_mode(CAL);
        bool result = calibrate();
        if (result == false) {
           overallResult = false;    // fail
        }
    }
/*****************************************/
    if (m_calUtil->get_test_mode() == VER) {
        //set_test_mode(VER);
        bool result = verify( hdrflag );
        if (result == false) {
           overallResult = false;    // fail
        }
    }
/*****************************************/
//   char ss[100];
//   sprintf(ss, "PPMU ... Chan %d - %d",base_ch, end_ch-1);
   return(overallResult);

}


//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_ls::calibrate()
{
    bool overallResult = true;    // pass
    bool result;

    //set_test_mode(CAL);

    for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {
        m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
        m_calUtil->add_details(IRNames[IR]);
        //if ( !execute(this) ) continue;
        result = calibrate_IR(IR);
        if (result == false) {
           overallResult = false;
        }

		int ret = m_DCInterface->ReportMsrmntResult((result == true) ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
			IR=(IRangeSelect)(IR-1);
            m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
            continue;
        }
        else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
			throw keTR_ABORTED;
        }
    }
        // The 'for' loop is to facilitate the SMC repeat measurement feature.
        // See the end of the loop for more details.
	for(;;)
	{
    m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
    m_calUtil->add_details("CMRR");
    //if ( !execute(this) ) return overallResult;
    result = calibrate_CMRR();        // calibrate CMRR gain for all group channels
    if (result == false) {
       overallResult = false;
    }

		int ret = m_DCInterface->ReportMsrmntResult((result == true) ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
            m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
            continue;
        }
        else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
			throw keTR_ABORTED;
        }
		else
			break;
	}

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_ls::verify( int hdrflag )
{
    bool overallResult = true;    // pass
    bool result;

    //set_test_mode(VER);

    for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {
        m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
        m_calUtil->add_details(IRNames[IR]);
        //if ( !execute(this) ) continue;
        result = verify_IR( IR, hdrflag );
        if (result == false) {
           overallResult = false;
        }
        hdrflag = 1;
    }

    m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
    m_calUtil->add_details("CMRR");
//  if ( !execute(this) ) return overallResult;
//    result = verify_CMRR();           // verify CMRR gain for all group channels
//    if (result == false) {
//       overallResult = false;
//    }

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_ls::calibrate_IR(pate::IRangeSelect IR)
{
    bool overallResult = true;    // pass
    double Vforce;
    double Vforce_actual;

    FOR_EACH_GRP_SEL_CH {
       nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR), CAL/*test_mode*/,
                            GAIN/*gain_offset*/, false/*pass*/);
       nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR), CAL/*test_mode*/,
                            OFFSET/*gain_offset*/, false/*pass*/);
    }

    //setExecuted(false);
    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus
    }
    adcToMon(true);                          // connect ADC to CalBusMon

    dpin->doLevelTypeSetup(Level_V_VForce);   // BJW, 2006-04-20
    char ss[100];
    sprintf(ss, "Calibrate PPMU MI%d... Chan %d - %d (using PPMU FV (REF=%s))",
          IR, base_ch, end_ch-1, Levels[Level_V_IForce].name);

    TDCLvlParam *p = &DCLvlParam[volt_type][VR];
    // FYI, CP1 = -0.3, CP2 = 0.8,  TP0 = 0.0
    CP1 = p->CP1; CP2 = p->CP2; TP0 = p->TP0;
    // Try a 3-point cal.    BJW, 2006-04-14
    CP3 = -0.3;
    //if ( (parent()->get_par()->get_bool("USE_PPMU_MI_CP1_EQU_ZERO")) ) CP1 = 0.0;
    if ( m_calUtil->use_ppmu_mi_cp1_equ_zero() == true ) {
       CP1 = 0.0;
    }

    double calPoints[] = { CP1, CP2, CP3 };
    unsigned int numCalPoints = sizeof(calPoints) /  sizeof(calPoints[0]);

    dpin->setIRange(ALL_CH, IR);
    dpin->setCalResRelays(true, 1 << (int)IR);    // connect 'IR' cal res to calBus

    // set the next_group channel(s) PPMU in FIMV mode to force CP1 ((FI=CP1)/numPEGrpCh)

    for (unsigned int i=0; i<numCalPoints; i++) {
    // connect 'base' and 'next' group cal bus relays
    m_calUtil->setPPmuBankRelays(true, 1<<(base_ch/numPEGrpCh));
    REAL_TIME_SET_VOLT();  // wait 300us
    // measure current (DAC_CP1[ch]) on all channels by ADC
#if 0
    double avg = 0.0;
#endif
    FOR_EACH_GRP_SEL_CH {
        dpin->setPPmuForceMode(ch, VFIM);
#if 0
        // 1.6V is approximately middle of the VForce range.  This value is
        // chosen to make the CMRR error symmetric.
        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vcm);
#endif
        if ((calPoints[i] == 0.0) &&
           (m_calUtil->use_ppmu_mi_cp1_equ_zero() == true)) {
           Vforce = 0.0;
        }
        else {
           // V = IR
           Vforce = (calPoints[i]*IR_range[IR]) * dpin->restoreCalResValue(IR);
        }
        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vforce);

#if 0
        // If the Cal point == 0.0A, then don't force I=0 from an adjacent
        // channel; disconnect the ext force / sense and measure internally.
        // That should give a more accurate zero-current reading.
        //      BJW, 2006-04-17.
        dpin->setCalBusFS(ch, !m_calUtil->use_ppmu_mi_cp1_equ_zero() );
#endif
        if ((calPoints[i] == 0.0) &&
           (m_calUtil->use_ppmu_mi_cp1_equ_zero() == true)) {
           //dpin->setCalBusFS_ex(ch, ForceOffSenseOff);
           dpin->setCalBusFS_ex(ch, ForceOnSenseOn);
           dpin->getpPate()->loadPateData(ch, A_PE_CPU_FORCE, CPU_SV_0_Off);   // CPU_SV_0 = Off
        }
        else {
           dpin->setCalBusFS_ex(ch, ForceOnSenseOn);
           dpin->getpPate()->loadPateData(ch, A_PE_CPU_FORCE, CPU_SV_0_Off);   // CPU_SV_0 = Off
        }

        {
           // First measure the actual voltage present at the load resistor,
           // using the ADC.  This is to compensate for errors in the PMU FV
           // path.       BJW, 2006-05-01
           adcDisconnect();
           adcToCalBusSHigh(true);
           CSCUtilImpl::DMD_wait((1<<(7-IR)) * 10.0E-06);
           Vforce_actual = adcMeasVolt() ;
           // Restore previous ADC input config.
           adcDisconnect();
           adcToMon(true);
           CSCUtilImpl::DMD_wait((1<<(7-IR)) * 10.0E-06);

#if 0
           if (ch < 5) {
              sout << "Ch#" << setw(2) << setfill('0') << ch << "  Vforce = " << Vforce << setfill(' ')
                   << "  Vforce_actual = " << Vforce_actual << endl;
              m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
           }
#endif
           // Then, re-adjust the PMU Vforce to compensate for the error just
           // measured.
           Vforce += (Vforce - Vforce_actual);
           dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vforce);
        }

        dpin->setCalBusMon(ch, true);
        CSCUtilImpl::DMD_wait(static_cast<double>((FI_DLY * (2<<(7-IR))) * 1.0E-06));
        double iMeas = adcMeasVolt() * IR_range[IR];
        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], 0.0);
        switch (i) {
        case 0:
              DAC_CP1[ch] = iMeas;
              break;
        case 1:
              DAC_CP2[ch] = iMeas;
              break;
        case 2:
              DAC_CP3[ch] = iMeas;
              break;
        default:
              cerr << "Unknown cal point during MI Calibration." << endl;
              break;
        }
#if 0
        {
          sout << "Ch#" << setw(2) << setfill('0') << ch << setfill(' ');
          sout << " CP[" << i << "]" << "  Imeas = "
             << iMeas << endl;
          m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
          avg += iMeas;
        }
#endif
        dpin->setCalBusMon(ch, false);
        dpin->setCalBusFS(ch, false);
    }
#if 0
    avg /= end_ch - base_ch;
    sout << "Average CPx Imeas over " << end_ch - base_ch << " channels = "
         << avg << endl;
    m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
#endif
    }   // for i<numCalPoints


    // disconnect cal bus relays
    m_calUtil->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus

    if(m_DCInterface->CheckState() == keCMD_STOP)
                     throw keTR_ABORTED;

    // calculate and store gain & offset correction values
    CalcGainOffsetCorrections();
    double avg_offset = 0.0;
    double avg_gain = 0.0;
    FOR_EACH_GRP_SEL_CH {
        nvm->setPpmuMIGainCor (ch, IR, gain_cor[ch]);
        nvm->setPpmuMIOffsetCor (ch, IR, offset_cor[ch]);
        avg_offset += offset_cor[ch];
        avg_gain   += gain_cor[ch];
    }
    avg_offset /= (end_ch - base_ch);
    avg_gain   /= (end_ch - base_ch);
#if 0
    sout << "Average offset_cor =  " << avg_offset << endl;
    sout << "Average gain_cor   =  " << avg_gain   << endl;
    m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
#endif
    nvm->setPpmuMICalibrated(true);
    dpin->reloadCalValuesLocalCopies();
    adcDisconnect();
    //setExecuted(true);
    if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
        (m_calUtil->getPass() == false))  {
       overallResult = false;
    }

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_ls::verify_IR( pate::IRangeSelect IR, int hdrflag )
{
    bool overallResult = true;    // pass
    double Vforce_actual;
    int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
    string   regName;
    STI_UNITS  unit = U_A;
    string   buf1;
    char     buf2[20];
    string   buf3;
    string   brdType;
    string   btype;
    char     slot[5];
	const int inc_gain = 10;
	const int inc_gain1 = 1000;
	const int inc_gain2 = 10000;

#   if (CAL_OFFSET_LIMIT_SEARCH || CAL_GAIN_LIMIT_SEARCH)
        unsigned int my_slot    = dpin->getSlot();

#       if (CAL_OFFSET_LIMIT_SEARCH)
        double       kk         = 1.0e-08;
        double       nn         = 0.0;
        double       prev_offset= 0.0;
#       endif       // CAL_OFFSET_LIMIT_SEARCH

#       if (CAL_GAIN_LIMIT_SEARCH)
        double       prev_gain  = 0.0;
#       endif       // CAL_GAIN_LIMIT_SEARCH
#   endif       // CAL_OFFSET_LIMIT_SEARCH || CAL_GAIN_LIMIT_SEARCH

    FOR_EACH_GRP_SEL_CH {
       nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR), VER/*test_mode*/,
                            GAIN/*gain_offset*/, false/*pass*/);
       nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR), VER/*test_mode*/,
                            OFFSET/*gain_offset*/, false/*pass*/);
    }

    FOR_EACH_GRP_SEL_CH  {
       all_pass[ch] = true;
       _min_offset_per_ch[ch] =  1e99;
       _max_offset_per_ch[ch] = -1e99;
       _min_gain_per_ch[ch] =  1e99;
       _max_gain_per_ch[ch] = -1e99;
       _min_imeas_err_per_ch[ch] =  1e99;
       _max_imeas_err_per_ch[ch] = -1e99;
    }
    double gain_error, total_error;
    double point, mm;

	double  &__min_offset_all_points = min_offset_all_points[IR];
	double  &__max_offset_all_points = max_offset_all_points[IR];
    double  &__min_gain_all_points = min_gain_all_points[IR];
    double  &__min_imeas_err_all_points = min_imeas_err_all_points[IR];
	double  &__max_gain_all_points = max_gain_all_points[IR];
    double  &__max_imeas_err_all_points = max_imeas_err_all_points[IR];
    double  &__avg_offset_all_points = avg_offset_all_points[IR];
	double  &__avg_gain_all_points = avg_gain_all_points[IR];
    double  &__avg_imeas_err_all_points = avg_imeas_err_all_points[IR];

#undef MI_CHAR
#if defined(MI_CHAR)
    // Test lots of points, including +Imax, during characterization.  We don't
    // test -Imax because of headroom limits on the high current ranges.
	double Points[] = {
	    // Must test the 0.0 current point first, because we need to measure
	    // offset before measuring gain.
	    0.0*IR_range[IR],
	    -0.4*IR_range[IR],
	    -0.3*IR_range[IR],
	    -0.2*IR_range[IR],
	    -0.1*IR_range[IR],
	    0.1*IR_range[IR],
	    0.2*IR_range[IR],
	    0.3*IR_range[IR],
	    0.4*IR_range[IR],
	    0.5*IR_range[IR],
	    0.6*IR_range[IR],
	    0.7*IR_range[IR],
	    0.8*IR_range[IR],
	    0.9*IR_range[IR],
	    1.0*IR_range[IR],
	};
#else
	double Points[] = {
	    // Must test the 0.0 current point first, because we need to measure
	    // offset before measuring gain.
	    TP0*IR_range[IR],
	    CP1*IR_range[IR],
	    CP2*IR_range[IR],
	};
#endif

    double        /*stdev_offset,*/ s1_offset[sizeof( Points )/sizeof( Points[0] )], s2_offset[sizeof( Points )/sizeof( Points[0] )];
    double        /*stdev_gain,*/   s1_gain[sizeof( Points )/sizeof( Points[0] )],   s2_gain[sizeof( Points )/sizeof( Points[0] )];
    double /*stdev_imeas_err,*/    s1_imeas_err[sizeof( Points )/sizeof( Points[0] )],  s2_imeas_err[sizeof( Points )/sizeof( Points[0] )];
    double _min_offset_all_chans[sizeof( Points )/sizeof( Points[0] )], avg_offset_all_chans;
    double _max_offset_all_chans[sizeof( Points )/sizeof( Points[0] )];
    double _min_gain_all_chans[sizeof( Points )/sizeof( Points[0] )],   avg_gain_all_chans;
    double _max_gain_all_chans[sizeof( Points )/sizeof( Points[0] )];
    double _min_imeas_err_all_chans[sizeof( Points )/sizeof( Points[0] )],    avg_imeas_err_all_chans;
    double _max_imeas_err_all_chans[sizeof( Points )/sizeof( Points[0] )];
    double guardBandHigh = 100.0;
    double guardBandLow  = 100.0;
    TLimits offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits;

    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
    FOR_EACH_SEL_CH {
      dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
      dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus
    }
    adcToMon(true);                          // connect ADC to CalBusMon

//    dpin->doLevelTypeSetup(Level_VOL_PPMU);
#if 0
    dpin->doLevelTypeSetup(volt_type);
#endif
    dpin->doLevelTypeSetup(Level_V_VForce);   // BJW, 2006-04-20
    char ss[100];
#if 0
    sprintf(ss, "CDCPpmuCalMI: Verify PPMU MI%d cal... (using PPMU FI (REF=%s))",
           IR, Levels[Level_V_IForce].name);
#endif
    sprintf(ss, "Verify PPMU MI%d cal... (using PPMU FV (REF=%s))",
           IR, Levels[Level_V_VForce].name);
   // sout << endl << ss << endl;
    //m_DCInterface->LogMessage(1,sout);

    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);

    dpin->setIRange(ALL_CH, IR);
    // connect 'IR' cal res to calBus
    dpin->setCalResRelays(true, 1 << (int)IR);
    // These variables keep track of min, max & average over all channels,
    // for all test points.
    avg_offset_all_chans  = avg_gain_all_chans = avg_imeas_err_all_chans = 0;
    __min_offset_all_points = __min_gain_all_points = __min_imeas_err_all_points = 1e99;
    __max_offset_all_points = __max_gain_all_points = __max_imeas_err_all_points = -1e99;
    __avg_offset_all_points = __avg_gain_all_points = __avg_imeas_err_all_points = 0;

    for (unsigned int j = 0; j < (sizeof(Points)/sizeof(Points[0])); j++) {

	if ( j == 1){
	    continue;
	}
      point = Points[j];
      _min_offset_all_chans[j] = _min_gain_all_chans[j] = _min_imeas_err_all_chans[j] = 1e99;
      _max_offset_all_chans[j] = _max_gain_all_chans[j] = _max_imeas_err_all_chans[j] = -1e99;
      // set all channels to Points[j] voltage

      nvm->get_enhanced_limits((TCalItem)(+CAL_ITEM_FIRST_MI+IR),
			       offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);
#if 0
      // set all next_group channels PPMU in FIMV mode to force point [A] ((FI=point)/numPEGrpCh)
      FOR_EACH_NEXT_GRP_SEL_CH {
        dpin->setPPmuForceMode(ch, IFVM);
#ifdef USE_ALL_NEXT_GRP_CH
        dpin->setPPmuIForce( ch, IR_range[IR], point/numPEGrpCh);
#else
        dpin->setPPmuIForce( ch, IR_range[IR], point/N_VPMU_CH);
#endif
        dpin->setCalBusFS(ch, true);
      }
      REAL_TIME_SET_VOLT();  // wait 300us
#endif
      // connect 'base' and 'next' group cal bus relays
      m_calUtil->setPPmuBankRelays(true, 1<<(base_ch/numPEGrpCh));
#if 0
      m_calUtil->setPPmuBankRelays(true, 1<<(n_base_ch/numPEGrpCh));
#endif
      // measure voltage (DAC_CP1[ch]) on all channels by ADC
      double Vmid = TP0*IR_range[IR];
      s1_offset[j]=0, s2_offset[j]=0;
      s1_gain[j]=0,   s2_gain[j]=0;
       s1_imeas_err[j]=0,   s2_imeas_err[j]=0;
      FOR_EACH_GRP_SEL_CH {
#       if (CAL_OFFSET_LIMIT_SEARCH)
        nn = 0.0;
#       endif  // CAL_OFFSET_LIMIT_SEARCH
        dpin->setPPmuForceMode(ch, VFIM);
#if 0
        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vcm);
//                        CP2*IR_range[IR]/dpin->restoreCalResValue(IR);
#endif
        // V = IR
        double Vforce = point * dpin->restoreCalResValue(IR);
        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vforce);
//        dpin->setCalBusFS(ch, true);
#if 0
        dpin->setCalBusFS(ch, (point==0.0 ? false : true));
#endif
        dpin->setCalBusFS(ch, true);
        dpin->setCalBusMon(ch, true);
        // Open the SV switch
        dpin->getpPate()->loadPateData(ch, A_PE_CPU_FORCE, CPU_SV_0_Off);

        {
           // First measure the actual voltage present at the load resistor,
           // using the ADC.  This is to compensate for errors in the PMU FV
           // path.       BJW, 2006-05-01
           adcDisconnect();
           adcToCalBusSHigh(true);
           CSCUtilImpl::DMD_wait((1<<(7-IR)) * 10.0E-06);
           Vforce_actual = adcMeasVolt() ;
           // Restore previous ADC input config.
           adcDisconnect();
           adcToMon(true);
           CSCUtilImpl::DMD_wait((1<<(7-IR)) * 10.0E-06);

#if 0
           if (ch < 5) {
              sout << "Ch#" << setw(2) << setfill('0') << ch << "  Vforce = " << Vforce << setfill(' ')
                   << "  Vforce_actual = " << Vforce_actual << endl;
              m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
           }
#endif
           // Then, re-adjust the PMU Vforce to compensate for the error just
           // measured.
           Vforce += (Vforce - Vforce_actual);
           dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vforce);
        }

        // TODO:  Shouldn't we apply the offset correction before multiplying
        // by gain?
        CSCUtilImpl::DMD_wait(static_cast<double>((FI_DLY * (2<<(7-IR))) * 1.0E-06));
#if 1
        double vmeas = adcMeasVolt() ;

#       if (!CAL_OFFSET_LIMIT_SEARCH && !CAL_GAIN_LIMIT_SEARCH)
        double imeas_raw = (vmeas*IR_range[IR]-Vmid) ;

        double imeas_cal = ( (imeas_raw) * (nvm->getPpmuMIGainCor(ch, IR)) +
                 nvm->getPpmuMIOffsetCor(ch, IR) + Vmid);
#       else   // !CAL_OFFSET_LIMIT_SEARCH && !CAL_GAIN_LIMIT_SEARCH
        double imeas_raw;
        double my_offset = nvm->getPpmuMIOffsetCor(ch, IR);
        double my_gain   = nvm->getPpmuMIGainCor(ch, IR);

        try_again:
        imeas_raw = (vmeas*IR_range[IR]-Vmid) ;
        double imeas_cal = ( (imeas_raw) * my_gain + my_offset + Vmid);
#       endif   // !CAL_OFFSET_LIMIT_SEARCH && !CAL_GAIN_LIMIT_SEARCH

        if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;

#else
        double imeas = ( ((-adcMeasVolt()*IR_range[IR]-Vmid) +
           nvm->getPpmuMIOffsetCor(ch, IR) ) *
           nvm->getPpmuMIGainCor(ch, IR) + Vmid);
#endif
        total_error = imeas_cal - point; // error
        mm = total_error/* - GND_OFS*/;

#       if (CAL_OFFSET_LIMIT_SEARCH)
        if (nn == 0.0) nn = mm;
#       endif  // CAL_OFFSET_LIMIT_SEARCH

        btype = " ";
        sprintf(slot,   "s%-3u",dpin->getSlot()  );//32_to_64_porting
        brdType = btype + slot;   //build name
            if ( ch < 10 ){
           buf1 =  brdType + "0";
           sprintf(buf2, "%-2d", ch);
        }else{
           buf1 =  brdType;
           sprintf(buf2, "%-2d ", ch);
        }
        regName = buf1 + buf2 + "Offset ";
        if (IR <= 4) {  //switch to display in uA units
                unit = U_A;
        }else{
            unit = U_A;
        }
	regName = ss;
	unsigned gbflag = 0;

        if ( point == 0.0 )  {
#          if (CAL_OFFSET_LIMIT_SEARCH)
           offset_per_ch[ch] = nn;
#          else    // CAL_OFFSET_LIMIT_SEARCH
           offset_per_ch[ch] = mm;
#          endif   // CAL_OFFSET_LIMIT_SEARCH
           s1_offset[j] += mm;
           s2_offset[j] += (mm*mm);
           if (_min_offset_per_ch[ch] > mm) {  _min_offset_per_ch[ch] = mm;}
           if (_max_offset_per_ch[ch] < mm) {  _max_offset_per_ch[ch] = mm;}
           if (_min_offset_all_chans[j]  > mm) {  _min_offset_all_chans[j]  = mm;}
           if (_max_offset_all_chans[j]  < mm) {  _max_offset_all_chans[j]  = mm;}

           result = CSCDCCalUtil::compareIVerData2(j+ IR * inc_gain ,
                                                    ch,
                                                    regName,
                                                    unit,
                                                    point,
                                                    imeas_cal,
						    guardBandHigh,
						    guardBandLow,
                                                    offset_limits.min,
                                                    offset_limits.max,
                                                    hdrflag,
                                                    gbflag,
                                                    m_DCInterface);
#       if (CAL_OFFSET_LIMIT_SEARCH)
        if (result == true) {
            printf("%d %d %d %e %e %e %e\n", my_slot, ch, IR,
                nvm->getPpmuMIGainCor(ch, IR), prev_offset, my_offset, kk);
        }
        else {
            kk = 1.0e-08;
            for (int n = 0; n < IR; n++) {
                kk = kk * 2;
            }
            prev_offset = my_offset;
            if (my_offset > 0.0) my_offset += kk;
            else                 my_offset -= kk;
            goto try_again;
        }
#       endif // CAL_OFFSET_LIMIT_SEARCH
        }
        else {
#if 0
           double gn = ((imeas - offset_per_ch[ch]) / point);
           total_error =  (gn - 1.0);
#else
           // This is not a true gain computation, but the Venus
           // chip is spec'ed for accuracy as % of range, not % of
           // reading.     BJW, 2006-03-20.
           // Gain error does not include contribution from offset current.
           // Total error does.
           gain_error = (((imeas_cal - offset_per_ch[ch]) - point) /
                 IR_range[IR] );
           total_error = ((imeas_cal - point) / IR_range[IR]);
           double gn = 1.0 + gain_error;
#endif
	  double imeas_err_cal = imeas_cal - point; // error
           s1_gain[j] += gain_error;
	   s1_imeas_err[j] += imeas_err_cal;
           s2_gain[j] += (gain_error*gain_error);  // sum of squares
	   s2_imeas_err[j] += (imeas_err_cal*imeas_err_cal);  // sum of squares
           if (_min_gain_per_ch[ch]   > gn) {  _min_gain_per_ch[ch] = gn;}
           if (_max_gain_per_ch[ch]   < gn) {  _max_gain_per_ch[ch] = gn;}
	   if (_min_imeas_err_per_ch[ch]   > imeas_err_cal) {  _min_imeas_err_per_ch[ch] = imeas_err_cal;}
	   if (_max_imeas_err_per_ch[ch]   < imeas_err_cal) {  _max_imeas_err_per_ch[ch] = imeas_err_cal;}
           if (_min_gain_all_chans[j]    > gn) {  _min_gain_all_chans[j]  = gn;}
           if (_max_gain_all_chans[j]    < gn) {  _max_gain_all_chans[j]  = gn;}
	   if (_min_imeas_err_all_chans[j]    > imeas_err_cal) {  _min_imeas_err_all_chans[j]  = imeas_err_cal;}
	   if (_max_imeas_err_all_chans[j]    < imeas_err_cal) {  _max_imeas_err_all_chans[j]  = imeas_err_cal;}

	   //changed to check only the gain and not total error as per Ted.--mk
           result = CSCDCCalUtil::compareIVerData2(j + IR * inc_gain + 100,
						    ch,
						    regName,
						    unit,
						    point,
						    imeas_cal,
						    guardBandHigh,
						    guardBandLow,
						    point + MI_limits.min,
						    point + MI_limits.max,
						    hdrflag,
						    gbflag,
						    m_DCInterface);
#         if (CAL_GAIN_LIMIT_SEARCH)
          if (result == true) {
              printf("%d %d %d %e %e %e %e 0.001\n", my_slot, ch,
                        IR, point, nvm->getPpmuMIOffsetCor(ch, IR), prev_gain,
                        my_gain);
          }
          else {
              prev_gain = my_gain;
              my_gain += 0.001;
              goto try_again;
          }
#         endif // CAL_GAIN_LIMIT_SEARCH

        }//else

        all_pass[ch] &= ( !result );
        if ( result == CSC::Diag::keCalDiagFail ) {
           overallResult = false;    // fail
        }

      /*  if(CSC::Diag::keCalDiagPass == result)
            m_DCInterface->LogMessage(1,sout);
		else
            m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, j*10, DiagSupportLib::GetExternalName(), sout);
        */
#if 0
	int ret = m_DCInterface->ReportMsrmntResult(( CSC::Diag::keCalDiagPass == result)
						     ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
            ch--;
            m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
            continue;
        }
        else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
            string str = m_DCInterface->GetName();
            str += " Interrupted by User\n";
            m_DCInterface->Trace( str.c_str(), keDCTRACE_ALL);
            // Put the tester in a safe state and...
            adcDisconnect();
            dpin->setCalResRelays(false, 0xFF);
            m_calUtil->setPPmuBankRelays(false, 0xFF);
            return overallResult;
        }
#endif

	 int ret = m_DCInterface->ReportMsrmntResult(( CSC::Diag::keCalDiagPass == result )
						     ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
			ch--;
            m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the measurement");
            continue;
        }
        else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
			adcDisconnect();
            dpin->setCalResRelays(false, 0xFF);
            m_calUtil->setPPmuBankRelays(false, 0xFF);

			throw keTR_ABORTED;
        }

        // Disconnect
        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], 0.0);
        dpin->setCalBusMon(ch, false);
        dpin->setCalBusFS(ch, false);

      } // FOR_EACH_GRP_SEL_CH

      m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
      //dpin->setCalResRelays(false, 0xFF);
      //m_DCInterface->Trace(sout, keDCTRACE_EXPANDED);
      // These counters keep track of min, max & avg over all channels, and
      // for all test points.
      if (__min_offset_all_points > _min_offset_all_chans[j])
         { __min_offset_all_points = _min_offset_all_chans[j];}
      if (__max_offset_all_points < _max_offset_all_chans[j])
         { __max_offset_all_points = _max_offset_all_chans[j];}
      if (__min_gain_all_points > _min_gain_all_chans[j])
         { __min_gain_all_points = _min_gain_all_chans[j];}
      if (__min_imeas_err_all_points > _min_imeas_err_all_chans[j])
	  { __min_imeas_err_all_points = _min_imeas_err_all_chans[j];}
      if (__max_gain_all_points < _max_gain_all_chans[j])
         { __max_gain_all_points = _max_gain_all_chans[j];}
      if (__max_imeas_err_all_points < _max_imeas_err_all_chans[j])
	  { __max_imeas_err_all_points = _max_imeas_err_all_chans[j];}
    } // for (int j = 0; j < (sizeof(Points)/sizeof(Points[0])); j++) {  // }
    // disconnect 'base' and 'next' group cal bus relays
    m_calUtil->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
    //dpin->setCalResRelays(false, 0xFF);
#if 0
    m_calUtil->setPPmuBankRelays(false, 1<<(n_base_ch/numPEGrpCh));
#endif

    for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {

	if (  q == 1 ){
	    continue;
	}
        point = Points[q];
	avg_offset_all_chans = avg_gain_all_chans = avg_imeas_err_all_chans = 0.0;
	//stdev_offset = stdev_gain = stdev_imeas_err = 0.0;
    	avg_offset_all_chans = s1_offset[q] / N;
        avg_gain_all_chans   = s1_gain[q]   / N;
	avg_imeas_err_all_chans   = s1_imeas_err[q]   / N;
        //stdev_offset = (N>1) ? sqrt((N*s2_offset[q]-s1_offset[q]*s1_offset[q])/N/(N-1)) : 0;
        //stdev_gain   = (N>1) ? sqrt((N*s2_gain[q]-s1_gain[q]*s1_gain[q])/N/(N-1)) : 0;
	//stdev_imeas_err   = (N>1) ? sqrt((N*s2_imeas_err[q]-s1_imeas_err[q]*s1_imeas_err[q])/N/(N-1)) : 0;

       /* if (point == 0.0) {
	  /  sout << "PPMU MI" << dec << IR << " SUMMARY: (point=" << setprecision(3) << Points[q]  <<
		"[A]) offset ERROR(min/avg/max/stdev_) = (" << setprecision(3) << _min_offset_all_chans[q]
		 << " / " << setprecision(3) << avg_offset_all_chans
		 << " / " << setprecision(3) << _max_offset_all_chans[q]
		 << " / " << setprecision(3) << stdev_offset << ")" << endl;
	}
	else {
	    sout << "PPMU MI" << dec << IR << " SUMMARY: (point=" << setprecision(3) << Points[q] <<
		"[A]) imeas_err ERROR(min/avg/max/stdev_) = (" << setprecision(3) <<_min_imeas_err_all_chans[q]
		 << " / " << setprecision(3) << avg_imeas_err_all_chans
		 << " / " << setprecision(3) << _max_imeas_err_all_chans[q]
		 << " / " << setprecision(3) << stdev_imeas_err << ")" << endl;
      }
      m_DCInterface->LogMessage(1,sout);*/
      __avg_offset_all_points += avg_offset_all_chans;
      __avg_gain_all_points   += avg_gain_all_chans;
      __avg_imeas_err_all_points   += avg_imeas_err_all_chans;
    }
#if 0
    FOR_EACH_NEXT_GRP_SEL_CH { dpin->setCalBusFS(ch, false); }
#endif

    FOR_EACH_GRP_SEL_CH {
      nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR), VER/*test_mode*/,
                           GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
      nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR), VER/*test_mode*/,
                           OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);

      //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);

      TLimits offset_errors = {static_cast<float>(_min_offset_per_ch[ch]), static_cast<float>(_max_offset_per_ch[ch])};
      //TLimits gain_errors;
      TLimits imeas_err_errors;
      //gain_errors.min = _min_gain_per_ch[ch] - 1.0;
      //gain_errors.max = _max_gain_per_ch[ch] - 1.0;
      imeas_err_errors.min = _min_imeas_err_per_ch[ch];
      imeas_err_errors.max = _max_imeas_err_per_ch[ch];
      nvm->set_enhanced_errorsPerCh(ch, (TCalItem)(+CAL_ITEM_FIRST_MI + IR),
				    offset_errors, imeas_err_errors);
    }
    // The average for offset is based on 1 test point (0.0 A).  The avg for
    // gain is based on the measurements for all other test points.
    __avg_offset_all_points /= 1;
    __avg_gain_all_points   /= (sizeof(Points)/sizeof(Points[0])) - 1;

   /* sout << "PPMU MI" << dec << IR << " offset SUMMARY: (min..max)= ("
	<< setprecision(3) << __min_offset_all_points
	 << ", " << setprecision(3) << __max_offset_all_points
	 << ") range=" << setprecision(3) << __max_offset_all_points - __min_offset_all_points
	 << endl;
    sout << "PPMU MI" << dec << IR << " imeas_err   SUMMARY: (min..max)= ("
	 << setprecision(3) << __min_imeas_err_all_points
	 << ", " << setprecision(3) << __max_imeas_err_all_points
	 << ") range=" << setprecision(3) << __max_imeas_err_all_points - __min_imeas_err_all_points
       << endl;
    m_DCInterface->LogMessage(1,sout);
    */
    dpin->setCalResRelays(false, 0xFF);
    adcDisconnect();

   return(overallResult);

}

//---------------------------------------------------------------------------
#if (!NEW_VERSION_CMRR_ENABLE) // Preserve the original code

bool CSCDCPpmuCalMI_ls::calibrate_CMRR()
{
    bool overallResult = true;    // pass

    //setExecuted(false);
    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus
//        dpin->setIRange(ch, 4/*IR=4, i.e 512uA range*/);
    }
    adcToMon(true);                          // connect ADC to CalBusMon

    // before start CMRR calibration, set CMRR_gain = 0 (in NVM_image)
    FOR_EACH_GRP_SEL_CH         nvm->setPpmuMICmrrCor (ch, 0.0/*CMRR_gain*/);
    nvm->setPpmuMICmrrCalibrated(false);
    dpin->reloadCalValuesLocalCopies();
//    verify_CMRR();           // ... and verify CMRR errors for all group channels

    dpin->doLevelTypeSetup(Level_V_IForce);
    char ss[100];
    sprintf(ss, "Calibrate PPMU MI_CMRR = f(Vload)... Chan %d - %d (using ext_PPMU FI (REF=%s))",
            base_ch, end_ch-1, Levels[Level_V_IForce].name);

    dpin->setIRange(ALL_CH, 4/*IR=4, i.e 512uA range*/);
    dpin->setPPmuForceMode(ALL_CH, VFIM); // ALL_CH PPMU mode=FVMI

    // set all next_group channels PPMU in FIMV mode to force +Imax (FI=Imax/numPEGrpCh)
    FOR_EACH_NEXT_GRP_SEL_CH {
        dpin->setPPmuForceMode(ch, IFVM);
        dpin->setCalBusFS(ch, true);
#ifdef USE_ALL_NEXT_GRP_CH
        dpin->setPPmuIForce( ch, IR_range[4], IR_range[4]/numPEGrpCh);
#else
        dpin->setPPmuIForce( ch, IR_range[4], IR_range[4]/N_VPMU_CH);
        if (ch >= (n_base_ch + N_VPMU_CH - 1)) break;
#endif
    }
    REAL_TIME_SET_VOLT();  // wait 300us
    // connect 'base' and 'next' group cal bus relays
    m_calUtil->setPPmuBankRelays(true, 1<<(base_ch/numPEGrpCh));
    m_calUtil->setPPmuBankRelays(true, 1<<(n_base_ch/numPEGrpCh));
    CSCUtilImpl::DMD_wait(0.005);    // delay=5ms //REAL_TIME_SET_VOLT();  // wait 300us
    // measure current (DAC_CP1[ch]) on all channels by ADC
    FOR_EACH_GRP_SEL_CH {
        dpin->setPPmuForceMode(ch, VFIM);
        dpin->setCalBusFS(ch, true);
        dpin->setCalBusMon(ch, true);

        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], VLOAD_CMRR/*Vload=+5V*/);
        CSCUtilImpl::DMD_wait(0.005);   // delay=1ms
        DAC_CP1[ch] = adcMeasVolt() * IR_range[4];

        dpin->setVolt(ch, Level_V_VForce, VR_range[VR], 0/*Vload=+0V*/);
        CSCUtilImpl::DMD_wait(0.005);   // delay=1ms
        DAC_CP2[ch] = adcMeasVolt() * IR_range[4];

        dpin->setCalBusMon(ch, false);
        dpin->setCalBusFS(ch, false);

        if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;
    }
    // disconnect 'base' and 'next' group cal bus relays
    m_calUtil->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
    m_calUtil->setPPmuBankRelays(false, 1<<(n_base_ch/numPEGrpCh));

    FOR_EACH_NEXT_GRP_SEL_CH { dpin->setCalBusFS(ch, false); }

    FOR_EACH_GRP_SEL_CH {
        // calculate and store CMRR_gain correction values
        double cmrr_gain;
        if (VLOAD_CMRR == 0) {
           cmrr_gain = 1.0;
           sout << "Warning:  divide by zero, "
              << __FILE__ << " " << __LINE__ << endl;
           m_DCInterface->LogMessage(1,sout);
        }
        else {
           cmrr_gain = -(DAC_CP2[ch]-DAC_CP1[ch]) / VLOAD_CMRR;
        }
        nvm->setPpmuMICmrrCor (ch, cmrr_gain);
//        cout << "ch#" << ch << "  DAC_CP1=" << DAC_CP1[ch] << "  DAC_CP2=" << DAC_CP2[ch]
//             << "  CMRR_gain = " << cmrr_gain << endl;
    }
    nvm->setPpmuMICmrrCalibrated(true);
    dpin->reloadCalValuesLocalCopies();
    adcDisconnect();
    //setExecuted(true);
    if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
        (m_calUtil->getPass() == false))  {
       overallResult = false;
    }

   return(overallResult);

}

#else   // NEW_VERSION_CMRR_ENABLE

bool CSCDCPpmuCalMI_ls::calibrate_CMRR()
{
    CSCDPIN96PlanetATE *        planet;
    IRangeSelect                range;
    bool                        overallResult = true;
    double                      meas1;
    double                      meas2;
    double                      data_lo;
    double                      data_hi;
    double                      cmrr_lo;
    double                      cmrr_hi;
    double                      gain;
    double                      offset;
    const float                 switch_wait_time           = 0.005;  // 5 ms
    const double                pmu_wait_time[(int)NUM_IR] =
                                { 0.2048, 0.1024, 0.0512, 0.0256, 0.0128,
                                  0.0064, 0.0064, 0.0064 };

    unsigned long allPinGrp = dpin96::SIG_SysAll;
    dpin->driverDisable(allPinGrp);

    // setExecuted(false);
    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);       // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);// disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);        // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);        // disconnect all ch from calBus
        // dpin->setIRange(ch, 4/*IR=4, i.e 512uA range*/);
    }

    //*********************************************************************
    //* before start CMRR calibration, set CMRR_gain = 0 (in NVM_image)
    //*********************************************************************
    FOR_EACH_GRP_SEL_CH {
        //*****************************************************************
        //* Initialize NVM data for gain and offset -- CWLEE
        //*****************************************************************
        for (range = IRangeSelect_IR0; range < NUM_IR;
                                   range = (IRangeSelect)(range + 1)) {
            CmrrRecord.CmrrGain[ch][range]   = 0.0;
            CmrrRecord.CmrrOffset[ch][range] = 0.0;
        }
    }

    nvm->setPpmuMICmrrCalibrated(false);
    dpin->reloadCalValuesLocalCopies();
    //    verify_CMRR();   // ... and verify CMRR errors for all group channels

    dpin->doLevelTypeSetup(Level_V_IForce);
    char ss[100];
    sprintf(ss, "CDCPpmuCalMI_CMRR: Calibrate PPMU MI_CMRR = f(Vload)... Chan %d - %d (using ext_PPMU FI (REF=%s))",
            base_ch, end_ch-1, Levels[Level_V_IForce].name);
    sout << ss << endl;
    m_DCInterface->m_dlog->DLogTestMessage(1, ss);

    planet = dpin->getpPate();

    //************************************************************************
    //* Connect monitor to ADC relay
    //************************************************************************
    dpin->setADCRelays(true, monitor_to_adcin);

    //************************************************************************
    //*                 Imax            Rsense
    //*  IR0            2   uA          500K   Ohms
    //*  IR1            8   uA          125K   Ohms
    //*  IR2            32  uA          31.25K Ohms
    //*  IR3            128 uA          7.81K  Ohms
    //*  IR4            512 uA          1.95K  Ohms
    //*  IR5            2   mA          500    Ohms
    //*  IR6            8   mA          125    Ohms
    //*  IR7            32  mA          31.25  Ohms
    //************************************************************************
    for (range = IRangeSelect_IR0; range < NUM_IR;
                                   range = (IRangeSelect)(range + 1)) {
        FOR_EACH_GRP_SEL_CH {
            int         next_ch;

            // Next channel is used to held the voltage
            if (ch % 2)         next_ch = ch - 1;
            else                next_ch = ch + 1;

#           if (!NEW_SETUP_CMRR)
            //******************************************************
            //* Setup for current channel
            //******************************************************
            planet->setPpmuFiFv(ch, 1);         // Force current
            planet->setPpmuPpmuEn(ch, 1);       // Enable PPMU-EN
            planet->setCalBusFS(ch, false);
            planet->setPpmuMiMv(ch, 1);         // MI/MV = 1, measure current
            //planet->setPpmuLoop(ch, 1);         // Enable loop
            planet->setPpmuLoop(ch, 0);         // Enable loop
            planet->setPpmuEnExtForce(ch, 1);
            planet->setPpmuSelMuDiag(ch, 0);    // Sel-MU-Diag = 0
            planet->setPpmuSelMu(ch, 0);        // Sel_MU = 0
            dpin->setCalBusMon(ch, true);       // Connect to monitor

            //******************************************************
            //* Setup for adjancent channel
            //******************************************************
            planet->setPpmuFiFv(next_ch, 0);       // Force voltage
            planet->setPpmuPpmuEn(next_ch, 1);     // Enable PPMU-EN
            planet->setCalBusFS(next_ch, true); // Force on/Sense on/CPU_SV on/
                                                // SEL_RT_SV off
//          planet->setPpmuMiMv(next_ch, 0);    // MI/MV = 0, measure voltage
            planet->setPpmuLoop(next_ch, 1);    // Enable loop

            planet->loadPateData(next_ch, A_PE_PPMU_EXT_F_S,
                                        En_Ext_Force_On  | En_Ext_Sense_Off);
            planet->setPpmuSelMv(next_ch, 0);   // Sel_MV = 0
#           else   // NEW_SETUP_CMRR
            //******************************************************
            //* Setup for current channel
            //******************************************************
            planet->setPpmuFiFv(ch, 0);      // Force voltage
            planet->setPpmuPpmuEn(ch, 1);    // Enable PPMU-EN
            planet->setCalBusFS(ch, false);
            planet->setPpmuMiMv(ch, 1);      // MI/MV = 1, measure current
            planet->loadPateData(ch, A_PE_PPMU_EXT_F_S,
                                     En_Ext_Force_On  | En_Ext_Sense_Off);
            planet->setPpmuLoop(ch, 0);      // Disable loop
            planet->setPpmuSelMv(ch, 0);     // Sel_MV = 0
            planet->setPpmuSelMuDiag(ch, 0); // Sel-MU-Diag = 0
            planet->setPpmuSelMu(ch, 0);     // Sel_MU = 0
            dpin->setCalBusMon(ch, true);    // Connect to monitor
            //******************************************************
            //* Setup for adjancent channel
            //******************************************************
            planet->setPpmuFiFv(next_ch, 1);         // Force current
            planet->setPpmuPpmuEn(next_ch, 1);       // Enable PPMU-EN
            planet->setCalBusFS(next_ch, false);
            planet->loadPateData(next_ch, A_PE_PPMU_EXT_F_S,
                                     En_Ext_Force_On  | En_Ext_Sense_Off);
            planet->setPpmuLoop(next_ch, 1);         // Enable loop
#           endif  // !NEW_SETUP_CMRR

            //******************************************************
            //* Connect bank relays
            //******************************************************
            m_calUtil->setPPmuBankRelays(true, 0x01 << (ch / 24));

            //******************************************************
            //* Connect ADC to monitor
            //******************************************************
            dpin->writePageDPIN96Reg(dpin96::Page_IC_0,
                                A_ANS_ADC_IN_RLY_CNTL, monitor_to_adcin);
            CSCUtilImpl::DMD_wait(switch_wait_time);

#           if (NEW_VERSION_CMRR_DEBUG_ENABLE)
            printf("ch=%d range=%d ", ch, range);
            printf("I=%e R=%e v_lo=%f v_hi=%f\n", IR_range[range] * (-0.5),
                        R_sense[range], vload_low, vload_high);
#           endif // NEW_VERSION_CMRR_DEBUG_ENABLE

            //******************************************************
            //* Set I-Load_0 = -50% * Imax
            //******************************************************
#           if (!NEW_SETUP_CMRR)
            dpin->setPPmuIForce(ch, IR_range[range],
                                         IR_range[range] * (-0.5));
            CSCUtilImpl::DMD_wait(pmu_wait_time[range]);

            dpin->setVolt(next_ch, Level_V_VForce, VR_range[1], vload_low);
            CSCUtilImpl::DMD_wait(pmu_wait_time[range]);
            meas1   = adcMeasVolt();
            data_lo = meas1 / R_sense[range];

            dpin->setVolt(next_ch, Level_V_VForce, VR_range[1], vload_high);
#           else   // NEW_SETUP_CMRR
            dpin->setPPmuIForce(next_ch, IR_range[range],
                                         IR_range[range] * (-0.5));
            CSCUtilImpl::DMD_wait(pmu_wait_time[range]);

            dpin->setVolt(ch, Level_V_VForce, VR_range[1], vload_low);
            dpin->setIRangeByPin(ch, range);
            CSCUtilImpl::DMD_wait(switch_wait_time);
            meas1   = adcMeasVolt();
            data_lo = meas1 / R_sense[range];

            dpin->setVolt(ch, Level_V_VForce, VR_range[1], vload_high);
#           endif   // NEW_SETUP_CMRR

            CSCUtilImpl::DMD_wait(switch_wait_time);
            meas2   = adcMeasVolt();
            data_hi = meas2 / R_sense[range];
            cmrr_lo = (data_hi - data_lo) / (vload_high - vload_low);

#           if (NEW_VERSION_CMRR_DEBUG_ENABLE)
//            printf("1. m1=%e data_lo=%e m2=%e data_hi=%e cmrr_lo=%e\n",
//                                meas1, data_lo, meas2, data_hi, cmrr_lo);
#           endif // NEW_VERSION_CMRR_DEBUG_ENABLE

            //******************************************************
            //* Set I-Load_0 = +50% * Imax
            //******************************************************
#           if (!NEW_SETUP_CMRR)
            dpin->setPPmuIForce(ch, IR_range[range], IR_range[range] * (0.5));
            CSCUtilImpl::DMD_wait(pmu_wait_time[range]);

            dpin->setVolt(next_ch, Level_V_VForce, VR_range[1], vload_low);
            CSCUtilImpl::DMD_wait(pmu_wait_time[range]);
            meas1   = adcMeasVolt();
            data_lo = meas1 / R_sense[range];

            dpin->setVolt(next_ch, Level_V_VForce, VR_range[1], vload_high);
#           else   // NEW_SETUP_CMRR
            dpin->setPPmuIForce(next_ch, IR_range[range],
                                         IR_range[range] * (0.5));
            CSCUtilImpl::DMD_wait(pmu_wait_time[range]);

            dpin->setVolt(ch, Level_V_VForce, VR_range[1], vload_low);
            dpin->setIRangeByPin(ch, range);
            CSCUtilImpl::DMD_wait(switch_wait_time);
            meas1   = adcMeasVolt();
            data_lo = meas1 / R_sense[range];

            dpin->setVolt(ch, Level_V_VForce, VR_range[1], vload_high);
#           endif   // NEW_SETUP_CMRR
            CSCUtilImpl::DMD_wait(switch_wait_time);
            meas2   = adcMeasVolt();
            data_hi = meas2 / R_sense[range];
            cmrr_hi = (data_hi - data_lo) / (vload_high - vload_low);

#           if (NEW_VERSION_CMRR_DEBUG_ENABLE)
//            printf("2. m1=%e data_lo=%e m2=%e data_hi=%e cmrr_hi=%e\n",
//                                meas1, data_lo, meas2, data_hi, cmrr_hi);
#           endif // NEW_VERSION_CMRR_DEBUG_ENABLE

#           if (!NEW_SETUP_CMRR)
            gain    = (cmrr_hi - cmrr_lo) / (IR_range[range]);
            offset  = cmrr_hi - gain * IR_range[range] * (0.5);
#           else // !NEW_SETUP_CMRR
            gain    = (cmrr_lo - cmrr_hi) / (IR_range[range]);
            offset  = cmrr_lo - gain * IR_range[range] * (-0.5);
#           endif // !NEW_SETUP_CMRR

            CmrrRecord.CmrrGain[ch][range]   = gain;
            CmrrRecord.CmrrOffset[ch][range] = offset;

#           if (NEW_VERSION_CMRR_DEBUG_ENABLE)
//            printf("**** gain=%e offset=%e ****\n", gain, offset);
            printf(" gain=%e offset=%e\n", gain, offset);
#           endif // NEW_VERSION_CMRR_DEBUG_ENABLE

            //******************************************************
            //* Restore all the relays under central res
            //******************************************************
            dpin->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL, 0);
            m_calUtil->setPPmuBankRelays(false, 0x01 << (ch / 24));

            planet->setCalBusFS(ch, false);     // Force off/Sense off
            planet->setCalBusFS_ex(next_ch, ForceOffSenseOff);
            planet->setPpmuLoop(ch, 0);         // Enable loop
            dpin->setCalBusMon(ch, false);      // disconnect to monitor
            planet->setPpmuPpmuEn(next_ch, 0);  // Disable PPMU-EN
            planet->setPpmuPpmuEn(ch,      0);  // Disable PPMU-EN
        }
    }
    dpin->driverEnable(allPinGrp);

    nvm->setPpmuMICmrrCalibrated(true);
    overallResult = true;
    sout << "...EXECUTED...: " << (overallResult ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
    m_DCInterface->LogMessage(1,sout);

   return(overallResult);

}       // end CSCDCPpmuCalMI_ls::calibrate_CMRR()

#endif   // NEW_VERSION_CMRR_ENABLE

#if 0
//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_ls::verify_CMRR()
{
    bool overallResult = true;    // pass

    //setExecuted(false);
    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
    m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
    FOR_EACH_SEL_CH {
        dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus
//        dpin->setIRange(ch, 4/*IR=4, i.e 512uA range*/);
    }
    adcToMon(true);                          // connect ADC to CalBusMon

    dpin->doLevelTypeSetup(Level_V_IForce);
    char ss[100];
    sprintf(ss, "CDCPpmuCalMI_CMRR: Verify PPMU MI_CMRR = f(Vload)... Chan %d - %d (using ext_PPMU FI (REF=%s))",
            base_ch, end_ch-1, Levels[Level_V_IForce].name);
    sout << ss << endl;
    m_DCInterface->LogMessage(1,sout);

    dpin->setIRange(ALL_CH, 4/*IR=4, i.e 512uA range*/);
    dpin->setPPmuForceMode(ALL_CH, VFIM); // ALL_CH PPMU mode=FVMI

    // set all next_group channels PPMU in FIMV mode to force +Imax (FI=Imax/numPEGrpCh)
    FOR_EACH_NEXT_GRP_SEL_CH {
        dpin->setPPmuForceMode(ch, IFVM);
        dpin->setCalBusFS(ch, true);
#ifdef USE_ALL_NEXT_GRP_CH
        dpin->setPPmuIForce(ch, IR_range[4], 0/*IR_range[4]/numPEGrpCh*/);
#else
        dpin->setPPmuIForce(ch, IR_range[4], 0/*IR_range[4]/N_VPMU_CH*/);
        if (ch >= N_VPMU_CH) break;
#endif
    }
    REAL_TIME_SET_VOLT();  // wait 300us
    // connect 'base' and 'next' group cal bus relays
    m_calUtil->setPPmuBankRelays(true, 1<<(base_ch/numPEGrpCh));
    m_calUtil->setPPmuBankRelays(true, 1<<(n_base_ch/numPEGrpCh));
    CSCUtilImpl::DMD_wait(0.005);    // delay=5ms //REAL_TIME_SET_VOLT();  // wait 300us
    // measure current (DAC_CP1[ch]) on all channels by ADC
    FOR_EACH_GRP_SEL_CH {
        dpin->setPPmuForceMode(ch, VFIM);
        dpin->setCalBusFS(ch, true);
        dpin->setCalBusMon(ch, true);
        for (int i=-1; i <=6; i++) {
           double Vload = i;
           dpin->setVolt(ch, Level_V_VForce, VR_range[VR], Vload);
           CSCUtilImpl::DMD_wait(0.005);   // delay=1ms
           sout << "ch#" << setw(2) << setfill('0') << ch << setfill(' ');
           sout << " Vload= " << setw(2) << Vload
                << " getMI(ch, range, Vload)= " << setw(10)
                << getMI(ch, 4, Vload)*1e6 << " uA" << endl;
           m_DCInterface->LogMessage(1,sout);
        }
        dpin->setCalBusMon(ch, false);
        dpin->setCalBusFS(ch, false);
    }
    // disconnect 'base' and 'next' group cal bus relays
    m_calUtil->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
    m_calUtil->setPPmuBankRelays(false, 1<<(n_base_ch/numPEGrpCh));

    FOR_EACH_NEXT_GRP_SEL_CH { dpin->setCalBusFS(ch, false); }

    adcDisconnect();
    //setExecuted(true);
    if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
        (m_calUtil->getPass() == false))  {
       overallResult = false;
    }
    sout << "...EXECUTED...: " << (overallResult ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
    m_DCInterface->LogMessage(1,sout);

   return(overallResult);

}

#endif
