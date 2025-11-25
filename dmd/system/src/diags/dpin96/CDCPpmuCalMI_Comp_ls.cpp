
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMI_Comp_ls.cpp $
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

#include "CDCPpmuCalMI_Comp_ls.h"
#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include <cmath>
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "PhxUtils.h"

#include "DiagCommonValues.h"
#include "DcvDlogControl.h"


using namespace std;
using namespace pate;
using namespace CSC::DMD;

#define N_VPMU_CH   1
//#define USE_ALL_NEXT_GRP_CH
#undef USE_ALL_NEXT_GRP_CH

static const char *GRPNames[] = { "ch#0..23", "ch#23..47", "ch#48..71", "ch#72..95" };

static const double OFFSET_COR_MAX[8] = {// 10% of Imax
    0.2e-6, 0.8e-6, 3.2e-6, 12.8e-6, 51.2e-6, 0.2e-3, 0.8e-3, 3.2e-3};

#if 0 && defined(DEBUG_MODE)
static double FI_DLY = 800.0e-6;
#endif

//---------------------------------------------------------------------------
CSCDCPpmuCalMI_Comp_ls::CSCDCPpmuCalMI_Comp_ls(TDpinCard* _dpin, unsigned _base_ch,
   unsigned _N, CTaskBase *taskWrapper, CSCDCCalUtil *calUtil)
   : dpin(_dpin), m_DCInterface(taskWrapper), m_calUtil(calUtil)
{
    selChnls = 0;//m_DCInterface->GetNumberOfSelectedChannels();
    dpin        = _dpin;
    nvm         = dpin->getNvm();

    // ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES
    TCdParams  params = {21, 0, 0, 31};
    dpin->cd_setParams(params);

    //dpin->init(0);  // init() is called in CSCDCPpmuCalMI_Comp class

    num_ch      = CSCDCCalCommon::getNumCh();
    num_pate    = num_ch / 2;
    ALL_CH      = RT_VP_ALL_CH;
    numPEGrpCh  = dpin->getNumPEGrpCh();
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

    m_calUtil->set_name("DCPpmuCalMI_Comp_ls");
    m_calUtil->set_desc("Do PPMU MI-Comparator diag/cal/ver for all current ranges (4 group x 24 channels).");
    Vmeas1      = new double [num_ch];
    Vmeas2      = new double [num_ch];
    DAC_CP1_VOH = new double [num_ch];
    DAC_CP2_VOH = new double [num_ch];
    DAC_CP1_VOL = new double [num_ch];
    DAC_CP2_VOL = new double [num_ch];
    m1          = new double [num_ch];
    m2          = new double [num_ch];
    gainMI_voh_correction        = new double [num_ch];
    gainMI_vol_correction        = new double [num_ch];
    offsetMI_voh_correction      = new double [num_ch];
    offsetMI_vol_correction      = new double [num_ch];
    all_pass    = new bool [num_ch];
    offset_per_ch      = new double [num_ch];
    _min_offset_per_ch = new double [num_ch];
    _max_offset_per_ch = new double [num_ch];
    _min_gain_per_ch   = new double [num_ch];
    _max_gain_per_ch   = new double [num_ch];
    _min_imeas_err_per_ch   = new double [num_ch];
    _max_imeas_err_per_ch   = new double [num_ch];
    BS_CMP_READ_SAMPLES   = dpin->cd_getCmpReadParams();
    BS_PDF_LO             = 0.5 - 1.0/BS_CMP_READ_SAMPLES;
    BS_PDF_HI             = 0.5 + 1.0/BS_CMP_READ_SAMPLES;

    FOR_EACH_CH  {
       all_pass[ch] = true;
       _min_offset_per_ch[ch] =  1e99;
       _max_offset_per_ch[ch] = -1e99;
       _min_gain_per_ch[ch]   =  1e99;
       _max_gain_per_ch[ch]   = -1e99;
       _min_imeas_err_per_ch[ch]   =  1e99;
       _max_imeas_err_per_ch[ch]   = -1e99;
    }

    volt_type = Level_V_IForce;   // TODO
    VR = VRangeSelect_VR1;         // BJW
    TDCLvlParam *p = &DCLvlParam[volt_type][VRangeSelect_VR1];   // TODO
    CP1 = p->CP1; CP2 = p->CP2; TP0 = p->TP0;
}

//---------------------------------------------------------------------------
CSCDCPpmuCalMI_Comp_ls::~CSCDCPpmuCalMI_Comp_ls()
{
    delete [] Vmeas1;
    delete [] Vmeas2;
    delete [] DAC_CP1_VOH;
    delete [] DAC_CP2_VOH;
    delete [] DAC_CP1_VOL;
    delete [] DAC_CP2_VOL;
    delete [] m1;
    delete [] m2;
    delete [] gainMI_voh_correction;
    delete [] gainMI_vol_correction;
    delete [] offsetMI_voh_correction;
    delete [] offsetMI_vol_correction;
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
void CSCDCPpmuCalMI_Comp_ls::CalcGainOffsetCorrections()
{
double gain=1.0;
double offset=0.0;
double Vmid = 0.0;

const int inc_gain = 4;
   stringstream common;
   common << "Calibrate PPMU Go/No-Go MI" << IR;
   common << " using PPMU FI (REF=" << Levels[Level_V_IForce].name << "))";

   try {
      FOR_EACH_GRP_SEL_CH {

         // gain = (Vmeas2 ? Vmeas1) / (Vth2 ? Vth1)
         // offset = (Vmeas2 ? Vmid) - gain * (Vth2 ? Vmid)
         if( DAC_CP2_VOH[ch] - DAC_CP1_VOH[ch])
         {
            gain = ((-CP2) - (-CP1)) / (DAC_CP2_VOH[ch] - DAC_CP1_VOH[ch]) ;
            offset = ((-CP2) - Vmid) - gain * (DAC_CP2_VOH[ch] - Vmid);
         }
         else
         {
             sout << "Warning: divide by zero in file " << __FILE__
                  << " line " << __LINE__
                  << " chan " << ch << endl;
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
             m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, 0, DiagSupportLib::GetExternalName(), sout);
             gain=1.0;
             offset=0.0;
         }
         gainMI_voh_correction[ch] = 1.0 / gain;
         offsetMI_voh_correction[ch] = -1.0 * offset / gain;

         if( DAC_CP2_VOL[ch] - DAC_CP1_VOL[ch])
         {
            gain = ((-CP2) - (-CP1)) / (DAC_CP2_VOL[ch] - DAC_CP1_VOL[ch]) ;
            offset = ((-CP2) - Vmid) - gain * (DAC_CP2_VOL[ch] - Vmid);
         }
         else
         {
             sout << "Warning: divide by zero in file " << __FILE__
                  << " line " << __LINE__
                  << " chan " << ch << endl;
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
             m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, 0, DiagSupportLib::GetExternalName(), sout);
             gain=1.0;
             offset=0.0;
         }
         gainMI_vol_correction[ch] = 1.0 / gain;
         offsetMI_vol_correction[ch] = -1.0 * offset / gain;

         string comment;

         comment = string("GainMI VOH Correction, ") + common.str();
         DCV::DcvDlogControl::SetStdfEnable(false); //don't log these DAC values in the STDF
	 bool gain_mi_voh_pass =  m_DCInterface->m_dlog->DLog(inc_gain*IR, comment.c_str(), gainMI_voh_correction[ch], GAIN_COR_MIN,  GAIN_COR_MAX, U_NULL, 0, DiagSupportLib::GetSlotNumber(), ch);


         comment = string("GainMI VOL Correction, ") + common.str();
         bool gain_mi_vol_pass =  m_DCInterface->m_dlog->DLog(inc_gain*IR + 1, comment.c_str(), gainMI_vol_correction[ch], GAIN_COR_MIN,  GAIN_COR_MAX, U_NULL, 0, DiagSupportLib::GetSlotNumber(), ch);

         bool gain_pass  = gain_mi_voh_pass && gain_mi_vol_pass;
         nvm->update_run_pass(ch,
            (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), CAL/*test_mode*/,
            GAIN/*gain_offset*/, gain_pass/*pass*/);
         if (gain_pass == false) {
             // Reset to default value.
             gainMI_voh_correction[ch] = gainMI_vol_correction[ch] = 1.0;
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
         }

         // Is calculated offset > 10% of range?
         //if ((fabs(offsetMI_voh_correction[ch]) > OFFSET_COR_MAX[IR]) ||
         //    (fabs(offsetMI_vol_correction[ch]) > OFFSET_COR_MAX[IR]) )
         // 5.4% of FS --- 0.054 * 2 = 0.108
         comment = string("Offset VOH Correction, ") + common.str();
         bool offset_mi_voh_pass =  m_DCInterface->m_dlog->DLog(inc_gain*IR + 2, comment.c_str(), offsetMI_voh_correction[ch], -0.108,  0.108, U_V, 0, DiagSupportLib::GetSlotNumber(), ch);

         comment = string("Offset VOL Correction, ") + common.str();
         bool offset_mi_vol_pass =  m_DCInterface->m_dlog->DLog(inc_gain*IR + 3, comment.c_str(), offsetMI_vol_correction[ch], -0.108,  0.108, U_V, 0, DiagSupportLib::GetSlotNumber(), ch);

         bool offset_pass = offset_mi_voh_pass && offset_mi_vol_pass;
         nvm->update_run_pass(ch,
            (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), CAL/*test_mode*/,
            OFFSET/*gain_offset*/, offset_pass/*pass*/);
         if (offset_pass == false) {
             // Reset to default value.
             offsetMI_voh_correction[ch] = offsetMI_vol_correction[ch] = 0.0;
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
         }
         DCV::DcvDlogControl::SetStdfEnable(true); //Resume STDF data collection
      }

   }
   catch (...) {
      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), ch, 0, DiagSupportLib::GetExternalName(),"ERROR: CDCPpmuCalMI_Comp_ls, CalcGainOffsetCorrections");
   }
}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_Comp_ls::Run( int hdrflag )
{
    bool overallResult = true;    // pass

//******************************************
    if (m_calUtil->runPretest(m_DCInterface)){

        for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {

            m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
            m_calUtil->add_details(IRNames[IR]);

            FOR_EACH_GRP_SEL_CH {
               // just update run_pass status (for now)
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR),
                         DIAG/*test_mode*/, GAIN/*gain_offset*/, true/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR),
                         DIAG/*test_mode*/, OFFSET/*gain_offset*/, true/*pass*/);
            }
        }

    }
/*****************************************/
    if (m_calUtil->get_test_mode() == CAL) {
        bool result = calibrate();
        if (result == false) {
           overallResult = false;    // fail
        }
    }
/*****************************************/
    if (m_calUtil->get_test_mode() == VER) {
        bool result = verify( hdrflag );
        if (result == false) {
           overallResult = false;    // fail
        }
    }
/*****************************************/
//   char ss[100];
//   sprintf(ss, "PPMU MI HW... Chan %d - %d",base_ch, end_ch-1);

   return(overallResult);

}


//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_Comp_ls::calibrate()
{
    bool overallResult = true;    // pass
    bool result;

    for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {
    //IR = IRangeSelect_IR5;  {
        m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
        m_calUtil->add_details(IRNames[IR]);
        result = calibrate_Comp_IR(IR);
        if (result == false) {
           overallResult = false;
        }
    }

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_Comp_ls::verify( int hdrflag )
{
    bool overallResult = true;    // pass
    bool result;


    for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {
    //IR = IRangeSelect_IR5;  {
        m_calUtil->set_details(GRPNames[base_ch/numPEGrpCh]);
        m_calUtil->add_details(IRNames[IR]);
        result = verify_Comp_IR( IR, hdrflag );
        if (result == false) {
           overallResult = false;
        }
	hdrflag = 1;
    }

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_Comp_ls::calibrate_Comp_IR(pate::IRangeSelect IR)
{
    bool overallResult = true;    // pass

    // In order to reduce the number of non-sense binary search, double the
    // checking limit is fine.
    double bitWeight    = (1 - (-1)) / 65536.0 * 2;


    for(;;)
    {
    overallResult = true;    // pass

    FOR_EACH_GRP_SEL_CH {
       nvm->update_run_pass(ch,
          (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), CAL/*test_mode*/,
          GAIN/*gain_offset*/, false/*pass*/);
       nvm->update_run_pass(ch,
          (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), CAL/*test_mode*/,
          OFFSET/*gain_offset*/, false/*pass*/);
    }

    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
    dpin->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
    FOR_EACH_CH {
        dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
        dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus
    }

#if 0 && defined(DEBUG_MODE)
    adcToMon(true);                          // connect ADC to CalBusMon
#endif

    csc::UINT32 grpID = dpin96::SIG_SysAll; // RT_VP_ALL_CH

    // Select the VIR range for the PPMU comparators.
    dpin->getpPate()->loadPateData(grpID, A_PE_PPMU_VR, Set_Ppmu_VRange_IR );
    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 50.0E-06);

    char ss[100];
    sprintf(ss, "Calibrate PPMU Go/No-Go MI%d... Chan %d - %d (using PPMU FI (REF=%s))",
          IR, base_ch, end_ch-1, Levels[volt_type].name);

    TDCLvlParam *p = &DCLvlParam[volt_type][VR];
    // VR1 {CP1 = -0.3, CP2 = 0.8,  TP0 = 0.0, TP1 = -0.3, TP2 = 0.8 },
    CP1 = p->CP1; CP2 = p->CP2; TP0 = p->TP0;

    dpin->setIRange(ALL_CH, IR);
    dpin->setVolt(ALL_CH, Level_V_VForce, VR_range[VR], 5.0);

    // set all next_group channels PPMU in FIMV mode to force CP1 ((FI=CP1)/numPEGrpCh)
    //FOR_EACH_NEXT_GRP_CH
    {
        // Set up IForce on chan n+24 for first cal point.
        dpin->setPPmuForceMode(n_base_ch, IFVM);

#ifdef USE_ALL_NEXT_GRP_CH
        dpin->setPPmuIForce(n_base_ch, IR_range[IR], CP1*IR_range[IR]/numPEGrpCh);
#else
        dpin->setPPmuIForce(n_base_ch, IR_range[IR], CP1*IR_range[IR]/N_VPMU_CH);
#endif
        dpin->turnOnPPmu(n_base_ch, true);
        dpin->setCalBusFS(n_base_ch, true);
    }
    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);
    // connect 'base' and 'next' group cal bus relays
    dpin->setPPmuBankRelays(true, 1<<(base_ch/numPEGrpCh));
    dpin->setPPmuBankRelays(true, 1<<(n_base_ch/numPEGrpCh));
    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);


    dpin->getpPate()->loadPateData(grpID, A_PE_GN_CVA_PPMU, 0x7FFF );
    dpin->getpPate()->loadPateData(grpID, A_PE_GN_CVB_PPMU, 0x7FFF );
    dpin->getpPate()->loadPateData(grpID, A_PE_OFS_CVA_PPMU, 0x7FFF );
    dpin->getpPate()->loadPateData(grpID, A_PE_OFS_CVB_PPMU, 0x7FFF );

    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 50.0E-06);

    FOR_EACH_GRP_SEL_CH {

      //  applyCompMICal(ch, IR, volt_type);

        // Set up IMeas on chan 'n' for first cal point.
        dpin->setPPmuForceMode(ch, VFIM);
        dpin->turnOnPPmu(ch, true);
        dpin->setCalBusFS(ch, true );
        // BJW, 2006-09-21   Close the Ext Force and SV switches, but leave
        // Ext-Sense open.
        dpin->loadPateDataByPin(ch, A_PE_PPMU_EXT_F_S, En_Ext_Sense_Off);

#if 0 && defined(DEBUG_MODE)
        dpin->setCalBusMon(ch, true);
    	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), FI_DLY * (2<<(7-IR)));
        // Get ADC (analog) reading for each channel.
        Vmeas1[ch]  =  1 * adcMeasVolt();
        cout << "ch = " << ch << ", ADC meas = " << Vmeas1[ch] << " V" << endl;
#endif

        // Find PPMU-VOH and PPMU-VOL Comparator level for each channel.
        //double lowBoundary  = CP1*IR_range[IR] - 0.1*IR_range[IR];
        //double highBoundary = CP1*IR_range[IR] + 0.1*IR_range[IR];
        //double bitWeight    = (2*IR_range[IR]) / 65536.0;
        // A 300 mV search window should be plenty for a VIR range = -1 .. +1V
        double lowBoundary  = -CP1 - 0.15;
        double highBoundary = -CP1 + 0.15;
        //double lowBoundary  = -1.0;
        //double highBoundary =  1.0;

        BSCmpCal( ch, Level_VOH_PPMU,
               IR,
               lowBoundary, highBoundary,
               bitWeight,
               DAC_CP1_VOH[ch]);
        BSCmpCal( ch, Level_VOL_PPMU,
               IR,
               lowBoundary, highBoundary,
               bitWeight,
               DAC_CP1_VOL[ch]);
#if 0 && defined(DEBUG_MODE)
        cout << "Ch = " << ch << "  DAC_CP1_VOH,VOL = " << DAC_CP1_VOH[ch]
             << ", " << DAC_CP1_VOL[ch] << endl;

        dpin->setCalBusMon(ch, false);
#endif

        dpin->setCalBusFS(ch, false);
        dpin->turnOffPPmu(ch, false);
    }
    // set all channels to CP2 voltage
    //FOR_EACH_NEXT_GRP_CH
    {
        // Set up IForce on chan n+24 for second cal point.
#ifdef USE_ALL_NEXT_GRP_CH
        dpin->setPPmuIForce(n_base_ch, IR_range[IR], CP2*IR_range[IR]/numPEGrpCh);
#else
        dpin->setPPmuIForce(n_base_ch, IR_range[IR], CP2*IR_range[IR]/N_VPMU_CH);
#endif
    }
    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);
    // measure voltage (DAC_CP2[ch]) on all channels by ADC
    FOR_EACH_GRP_SEL_CH {
        // Set up IMeas on chan 'n' for second cal point.

      dpin->turnOnPPmu(ch, true);
        dpin->setCalBusFS(ch, true );
        // BJW, 2006-09-21   Close the Ext Force and SV switches, but leave
        // Ext-Sense open.
        dpin->loadPateDataByPin(ch, A_PE_PPMU_EXT_F_S, En_Ext_Sense_Off);

#if 0 && defined(DEBUG_MODE)
        dpin->setCalBusMon(ch, true);
        PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), FI_DLY * (2<<(7-IR)));
        Vmeas2[ch]  =  1 * adcMeasVolt();
        cout << "ch = " << ch << ", ADC meas = " << Vmeas2[ch] << " V" << endl;
#endif

        // Find PPMU-VOH and PPMU-VOL Comparator level for each channel.
        //double lowBoundary  = CP2*IR_range[IR] - 0.1*IR_range[IR];
        //double highBoundary = CP2*IR_range[IR] + 0.1*IR_range[IR];
        //double bitWeight    = (7 - (-1)) / 65536.0;
        // A 300 mV search window should be plenty for a VIR range = -1 .. +1V
        double lowBoundary  = -CP2 - 0.15;
        double highBoundary = -CP2 + 0.15;
        //double lowBoundary  = -1.0;
        //double highBoundary =  1.0;

        BSCmpCal( ch, Level_VOH_PPMU,
               IR,
               lowBoundary, highBoundary,
               bitWeight,
               DAC_CP2_VOH[ch]);
        BSCmpCal( ch, Level_VOL_PPMU,
               IR,
               lowBoundary, highBoundary,
               bitWeight,
               DAC_CP2_VOL[ch]);

#if 0 && defined(DEBUG_MODE)
       cout << "Ch = " << ch << "  DAC_CP2_VOH,VOL = " << DAC_CP2_VOH[ch]
            << ", " << DAC_CP2_VOL[ch] << endl;

        dpin->setCalBusMon(ch, false);
#endif
        dpin->turnOffPPmu(ch, false);
        dpin->setCalBusFS(ch, false);
    }
    // disconnect 'base' and 'next' group cal bus relays
    dpin->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
    dpin->setPPmuBankRelays(false, 1<<(n_base_ch/numPEGrpCh));

    //FOR_EACH_NEXT_GRP_CH { dpin->setCalBusFS(ch, false); }
    //FOR_EACH_NEXT_GRP_CH
    {
      dpin->turnOffPPmu(n_base_ch, false);
        dpin->setCalBusFS(n_base_ch, false);
    }

    // calculate and store gain & offset correction values
    CalcGainOffsetCorrections();
    FOR_EACH_GRP_SEL_CH {
        // TODO
        nvm->setPpmuMIGainCompCor (ch, IR, gainMI_voh_correction[ch], gainMI_vol_correction[ch] );
        nvm->setPpmuMIOffsetCompCor (ch, IR, offsetMI_voh_correction[ch], offsetMI_vol_correction[ch] );
    }
    adcDisconnect();
    if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
        (m_calUtil->getPass() == false))  {
       overallResult = false;
    }
    nvm->setPpmuMICompCalibrated(overallResult);
    dpin->reloadCalValuesLocalCopies();

    int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
    if (ret == keCMD_REPEAT_MEASUREMENT) {
       // m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
        m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the measurement");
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
bool CSCDCPpmuCalMI_Comp_ls::verify_Comp_IR(pate::IRangeSelect IR, int hdrflag )
{
    bool overallResult = true;    // pass

    // In order to reduce the number of non-sense binary search, double the
    // checking limit is fine.
    double bitWeight    = (1 - (-1)) / 65536.0 * 2;

    int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
    string   regName;
    STI_UNITS unit = (IR <= 4) ? U_uA : U_mA;
    string   buf1;
    char     buf2[20];
    string   buf3;
    string   brdType;
    string   btype;
    char     slot[5];
    //double imeasChnl[24]={0};

    FOR_EACH_GRP_SEL_CH  {
	all_pass[ch] = true;
       _min_offset_per_ch[ch] =  1e99;
       _max_offset_per_ch[ch] = -1e99;
       _min_gain_per_ch[ch] =  1e99;
       _max_gain_per_ch[ch] = -1e99;
       _min_imeas_err_per_ch[ch] =  1e99;
       _max_imeas_err_per_ch[ch] = -1e99;
    }
    double total_error;

    double point, mm, Ipoint;

	double  &__min_offset_all_points = min_offset_all_points[IR];
	double  &__max_offset_all_points = max_offset_all_points[IR];
    double  &__min_gain_all_points = min_gain_all_points[IR];
	double  &__max_gain_all_points = max_gain_all_points[IR];
    double  &__avg_offset_all_points = avg_offset_all_points[IR];
	double  &__avg_gain_all_points = avg_gain_all_points[IR];
    double  &__min_imeas_err_all_points = min_imeas_err_all_points[IR];
    double  &__max_imeas_err_all_points = max_imeas_err_all_points[IR];
    double  &__avg_imeas_err_all_points = avg_imeas_err_all_points[IR];

    overallResult = true;    // pass

    FOR_EACH_GRP_SEL_CH {
       nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), VER/*test_mode*/,
                            GAIN/*gain_offset*/, false/*pass*/);
       nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), VER/*test_mode*/,
                            OFFSET/*gain_offset*/, false/*pass*/);
    }
#if 1
    static double Points[3]={0.0, -0.4,  0.9};

#else
    static double Points[] = {
       // Must test the 0.0 current point first, because we need to measure
       // offset before measuring gain.
        0.0 *IR_range[IR],
       -0.4 *IR_range[IR],
        0.9 *IR_range[IR],
    };
#endif

    double        /*stdev_offset,*/ s1_offset[sizeof( Points )/sizeof( Points[0] )], s2_offset[sizeof( Points )/sizeof( Points[0] )];
    double        /*stdev_gain,*/   s1_gain[sizeof( Points )/sizeof( Points[0] )],   s2_gain[sizeof( Points )/sizeof( Points[0] )];
    double        /*stdev_imeas_err,*/   s1_imeas_err[sizeof( Points )/sizeof( Points[0] )],   s2_imeas_err[sizeof( Points )/sizeof( Points[0] )];
    double _min_offset_all_chans[sizeof( Points )/sizeof( Points[0] )], avg_offset_all_chans;
    double _max_offset_all_chans[sizeof( Points )/sizeof( Points[0] )];
    double _min_gain_all_chans[sizeof( Points )/sizeof( Points[0] )],   avg_gain_all_chans;
    double _max_gain_all_chans[sizeof( Points )/sizeof( Points[0] )];
    double _min_imeas_err_all_chans[sizeof( Points )/sizeof( Points[0] )],   avg_imeas_err_all_chans;
    double _max_imeas_err_all_chans[sizeof( Points )/sizeof( Points[0] )];
    double guardBandHigh = 100.0;
    double guardBandLow  = 100.0;

    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);

    adcDisconnect();

    dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
    dpin->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
    FOR_EACH_CH {
      dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
      dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus
    }

#if 0 && defined(DEBUG_MODE)
    adcToMon(true);                          // connect ADC to CalBusMon
#endif

    csc::UINT32 grpID = dpin96::SIG_SysAll; // RT_VP_ALL_CH

    // Select the VIR range for the PPMU comparators.
    dpin->getpPate()->loadPateData(grpID, A_PE_PPMU_VR, Set_Ppmu_VRange_IR );
    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 50.0E-06);

    char ss[100];
    //sprintf(ss, "CDCPpmuCalMI_Comp: Verify PPMU MI%d cal... Chan %d - %d (using PPMU FI (REF=%s))",
           //IR, base_ch, end_ch-1, Levels[Level_V_IForce].name);
   // m_DCInterface->Trace(sout, keDCTRACE_MODERATE);
    //m_DCInterface->m_dlog->DLogTestMessage(1, ss);

    dpin->setIRange(ALL_CH, IR);
    dpin->setVolt(ALL_CH, Level_V_VForce, VR_range[VR], 5.0);


    // These variables keep track of min, max & average over all channels,
    // but for all test points.
    avg_offset_all_chans  = avg_gain_all_chans  =  0;
    __min_offset_all_points = __min_gain_all_points = __min_imeas_err_all_points = 1e99;
    __max_offset_all_points = __max_gain_all_points = __max_imeas_err_all_points = -1e99;
    __avg_offset_all_points = __avg_gain_all_points = __avg_imeas_err_all_points = 0;
    TLimits offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits;

    for (unsigned int j = 0; j < (sizeof(Points)/sizeof(Points[0])); j++) {
	if ( j == 1 ){
	    continue;
	}
      point = Points[j];
      Ipoint = point*IR_range[IR];
      //      sout << endl;
      //sout << " Test point = " << point << " V"<< endl;

      _min_offset_all_chans[j] = _min_gain_all_chans[j] = _min_imeas_err_all_chans[j] = 1e99;
      _max_offset_all_chans[j] = _max_gain_all_chans[j] = _max_imeas_err_all_chans[j] = -1e99;
      nvm->get_enhanced_limits((TCalItem)(+CAL_ITEM_FIRST_COMP_MI+IR),
			       offset_limits, gain_limits, FI_limits, MI_limits, CMI_limits);

      //FOR_EACH_NEXT_GRP_CH
      {
        // Set up the reference current (FI) on channel n+24.
        dpin->setPPmuForceMode(n_base_ch, IFVM);
#ifdef USE_ALL_NEXT_GRP_CH
        dpin->setPPmuIForce(n_base_ch, IR_range[IR], Ipoint/numPEGrpCh);
#else
        dpin->setPPmuIForce(n_base_ch, IR_range[IR], Ipoint/N_VPMU_CH);
#endif
        dpin->turnOnPPmu(n_base_ch, true);
        dpin->setCalBusFS(n_base_ch, true);
        // BJW, 2006-09-21   Close the Ext Force and SV switches, but leave
        // Ext-Sense open.
        dpin->loadPateDataByPin(ch, A_PE_PPMU_EXT_F_S, En_Ext_Sense_Off);
      }
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);
      // connect 'base' and 'next' group cal bus relays
      dpin->setPPmuBankRelays(true, 1<<(base_ch/numPEGrpCh));
      dpin->setPPmuBankRelays(true, 1<<(n_base_ch/numPEGrpCh));
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);



      s1_offset[j]=0, s2_offset[j]=0;
      s1_gain[j]=0,   s2_gain[j]=0;
       s1_imeas_err[j]=0, s2_imeas_err[j]=0;
      FOR_EACH_GRP_SEL_CH {
        dpin->setPPmuImeas(ch, IR);   // apply DC Comp MI cal values.
        dpin->setPPmuForceMode(ch, VFIM);
        dpin->turnOnPPmu(ch, true);
        dpin->setCalBusFS(ch, true );
        // BJW, 2006-09-21   Close the Ext Force and SV switches, but leave
        // Ext-Sense open.
        dpin->loadPateDataByPin(ch, A_PE_PPMU_EXT_F_S, En_Ext_Sense_Off);


#if 0 && defined(DEBUG_MODE)
        dpin->setCalBusMon(ch, true);
        PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), FI_DLY * (2<<(7-IR)));
        // Get ADC (analog) reading for each channel.
        Vmeas1[ch]  =  1 * adcMeasVolt();
        cout << "ch = " << ch << ", ADC meas = " << Vmeas1[ch] << " V" << endl;
#endif


        double lowBoundary  = -point - 0.15;
        double highBoundary = -point + 0.15;
        //double lowBoundary  = -1.0;
        //double highBoundary =  1.0;

        BSCmpCal( ch, Level_VOH_PPMU,
               IR,
               lowBoundary, highBoundary,
               bitWeight,
               DAC_CP1_VOH[ch]);
        BSCmpCal( ch, Level_VOL_PPMU,
               IR,
               lowBoundary, highBoundary,
               bitWeight,
               DAC_CP1_VOL[ch]);

#if 0
        sout << "Ch = " << ch;

        sout << "  DAC_VOH,VOL = " << DAC_CP1_VOH[ch]
             << ", " << DAC_CP1_VOL[ch] ;

        sout << "  Error = " << -point - DAC_CP1_VOH[ch]
             << ", " << -point - DAC_CP1_VOL[ch];

        sout << endl;
#endif
        double vmeas = ((-DAC_CP1_VOH[ch]) + (-DAC_CP1_VOL[ch]))/2;
        double imeas = vmeas*IR_range[IR];
        //imeasChnl[ch%24] = imeas;

        total_error = imeas - Ipoint; // error
        mm = total_error/* - GND_OFS*/;

#if 0 && defined(DEBUG_MODE)
        sout << "offset_limits.min = " << offset_limits.min<<endl;
        sout << "offset_limits.max = " << offset_limits.max<<endl;

        sout << "gain_limits.min = " << gain_limits.min<<endl;
        sout << "gain_limits.max = " << gain_limits.max<<endl;

#endif

        btype = " ";
        sprintf(slot,   "s%-3u",dpin->getSlot()  );//32_to_64 porting
        brdType = btype + slot;   //build name
            if ( ch < 10 ){
           buf1 =  brdType + "0";
           sprintf(buf2, "%-2d", ch);
        }else{
           buf1 =  brdType;
           sprintf(buf2, "%-2d ", ch);
        }
	    if (IR <= 4) {  //switch to display in uA units
	        unit = U_A;
	    }else{
	        unit = U_A;
	    }
		char ss[100];
		sprintf(ss, "Verify PPMU MI%d cal... (using PPMU FI (REF=%s)) CMI",
				IR,  Levels[Level_V_IForce].name);
	    regName = ss;
	    unsigned int gbflag = 0;
#if 1
        if (point == 0.0)  {
           offset_per_ch[ch] = mm;
           s1_offset[j] += mm;
           s2_offset[j] += (mm*mm);
           if (_min_offset_per_ch[ch] > mm) {  _min_offset_per_ch[ch] = mm;}
           if (_max_offset_per_ch[ch] < mm) {  _max_offset_per_ch[ch] = mm;}
           if (_min_offset_all_chans[j]  > mm) {  _min_offset_all_chans[j]  = mm;}
           if (_max_offset_all_chans[j]  < mm) {  _max_offset_all_chans[j]  = mm;}
	  result = CSCDCCalUtil::compareIVerData2( j*10 + 100 * IR,
                                                    ch,
                                                    regName,
                                                    unit,
                                                    Ipoint,
                                                    imeas,
						    guardBandHigh,
						    guardBandLow,
                                                    offset_limits.min,
                                                    offset_limits.max,
                                                    hdrflag,
                                                    gbflag,
                                                    m_DCInterface);
        }
        else {
           double gn = ((imeas - offset_per_ch[ch]) / Ipoint);
           total_error =  (gn - 1.0);
	    double imeas_err = imeas - Ipoint; // error
           s1_gain[j] += total_error;
	   s1_imeas_err[j] += imeas_err;
           s2_gain[j] += (total_error*total_error);  // sum of squares
	    s2_imeas_err[j] += (imeas_err*imeas_err);
           if (_min_gain_per_ch[ch]   > gn) {  _min_gain_per_ch[ch] = gn;}
           if (_max_gain_per_ch[ch]   < gn) {  _max_gain_per_ch[ch] = gn;}
           if (_min_gain_all_chans[j]    > gn) {  _min_gain_all_chans[j]  = gn;}
           if (_max_gain_all_chans[j]    < gn) {  _max_gain_all_chans[j]  = gn;}
	   if (_min_imeas_err_per_ch[ch]   > imeas_err) {  _min_imeas_err_per_ch[ch] = imeas_err;}
           if (_max_imeas_err_per_ch[ch]   < imeas_err) {  _max_imeas_err_per_ch[ch] = imeas_err;}
	   if (_min_imeas_err_all_chans[j]    > imeas_err) {  _min_imeas_err_all_chans[j]  = imeas_err;}
           if (_max_imeas_err_all_chans[j]    < imeas_err) {  _max_imeas_err_all_chans[j]  = imeas_err;}


	    //regName =/* buf1 + buf2 + */"   CMI";
	  //display measurements in datalogger as per Ted and manufacturing
		result = CSCDCCalUtil::compareIVerData2(j*10 + 1000 + 100 * IR,
						     ch,
						     regName,
						     unit,
						     Ipoint,
						     imeas,
						     guardBandHigh,
						     guardBandLow,
						     Ipoint + CMI_limits.min,
						     Ipoint + CMI_limits.max,
						     hdrflag,
						     gbflag,
						     m_DCInterface);
        }
#else
        static const double ThresholdErr = 0.008; // 8mV

        error = max(fabs((-point) - DAC_CP1_VOH[ch]), fabs((-point) - DAC_CP1_VOL[ch]));

        result = ( (error <= ThresholdErr) );
#endif

	all_pass[ch] &= ( !result );

          if ( CSC::Diag::keCalDiagFail == result ) {
             overallResult = false;    // fail
          }
          //m_DCInterface->LogMessage(sout, ( CSC::Diag::keCalDiagPass == result )
			//	    ? keDCLOG_PASS : keDCLOG_FAIL);

          int ret = m_DCInterface->ReportMsrmntResult(( CSC::Diag::keCalDiagPass == result )
						      ? keTR_PASSED : keTR_FAILED);
          if (ret == keCMD_REPEAT_MEASUREMENT) {
              ch--;
              m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the measurement");
              continue;
          }
          else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
              dpin->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
              dpin->setPPmuBankRelays(false, 1<<(n_base_ch/numPEGrpCh));
              dpin->turnOffPPmu(n_base_ch, false);
              dpin->setCalBusFS(n_base_ch, false);
              adcDisconnect();
              throw keTR_ABORTED;
          }

	  dpin->setCalBusMon(ch, false);
	  dpin->setCalBusFS(ch, false);
	  dpin->turnOffPPmu(ch, false);

      } // FOR_EACH_GRP_SEL_CH

     // m_DCInterface->Trace(sout, keDCTRACE_EXPANDED);
      // These counters keep track of min, max & avg over all channels, and
      // for all test points.
      if (__min_offset_all_points > _min_offset_all_chans[j])
         { __min_offset_all_points = _min_offset_all_chans[j];}
      if (__max_offset_all_points < _max_offset_all_chans[j])
         { __max_offset_all_points = _max_offset_all_chans[j];}
      if (__min_gain_all_points > _min_gain_all_chans[j])
         { __min_gain_all_points = _min_gain_all_chans[j];}
      if (__max_gain_all_points < _max_gain_all_chans[j])
         { __max_gain_all_points = _max_gain_all_chans[j];}
      if (__min_imeas_err_all_points > _min_imeas_err_all_chans[j])
	  { __min_imeas_err_all_points = _min_imeas_err_all_chans[j];}
      if (__max_imeas_err_all_points < _max_imeas_err_all_chans[j])
	  { __max_imeas_err_all_points = _max_imeas_err_all_chans[j];}

    } // for (int j = 0; j < (sizeof(Points)/sizeof(Points[0])); j++) {  // }
    // disconnect 'base' and 'next' group cal bus relays

    dpin->setPPmuBankRelays(false, 1<<(base_ch/numPEGrpCh));
    dpin->setPPmuBankRelays(false, 1<<(n_base_ch/numPEGrpCh));
    dpin->turnOffPPmu(n_base_ch, false);
    dpin->setCalBusFS(n_base_ch, false);

    for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {

	if  ( q == 1 ){
	    continue;
	}

        point = Points[q];
	Ipoint = point*IR_range[IR];
	avg_offset_all_chans = avg_gain_all_chans = avg_imeas_err_all_chans =0.0;
	//stdev_offset = stdev_gain = stdev_imeas_err = 0.0;
        avg_offset_all_chans = s1_offset[q] / N;
        avg_gain_all_chans   = s1_gain[q]   / N;
	avg_imeas_err_all_chans   = s1_imeas_err[q]   / N;
        //stdev_offset = ( N>1 ) ? sqrt( ( N*s2_offset[q]-s1_offset[q]*s1_offset[q] )/N/( N-1 ) ) : 0;
        //stdev_gain   = ( N>1 ) ? sqrt( ( N*s2_gain[q]-s1_gain[q]*s1_gain[q] )/N/( N-1 ) ) : 0;
	//stdev_imeas_err   = ( N>1 ) ? sqrt( ( N*s2_imeas_err[q]-s1_imeas_err[q]*s1_imeas_err[q] )/N/( N-1 ) ) : 0;

        if ( point == 0.0) {
	  /*  sout << "PPMU MI" << dec << IR << " SUMMARY: (point=" << setprecision(3) << Ipoint <<
		"[A]) offset ERROR(min/avg/max/stdev_) = (" << setprecision(3) << _min_offset_all_chans[q]
		 << " / " <<setprecision(3) << avg_offset_all_chans
		 <<  " / " << setprecision(3) << _max_offset_all_chans[q]
		 << " / " << setprecision(3) << stdev_offset << ")" << endl;
        }
        else {
	    sout << "PPMU MI" << dec << IR << " SUMMARY: (point=" << setprecision(3) << Ipoint <<
		"[A]) imeas_err ERROR(min/avg/max/stdev_) = (" << setprecision(3) << _min_imeas_err_all_chans[q]
		 << " / " << setprecision(3) << avg_imeas_err_all_chans
		 << " / " << setprecision(3)<< _max_imeas_err_all_chans[q]
		 << " / " << setprecision(3)<< stdev_imeas_err << ")" << endl;
        */}
	//m_DCInterface->Trace( sout, keDCTRACE_VERBOSE );
        __avg_offset_all_points += avg_offset_all_chans;
        __avg_gain_all_points   += avg_gain_all_chans;
	__avg_imeas_err_all_points   += avg_imeas_err_all_chans;
    }

    FOR_EACH_GRP_SEL_CH {
      nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), VER/*test_mode*/,
                           GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
      nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR), VER/*test_mode*/,
                           OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);

      //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);

      TLimits offset_errors = {static_cast<float>(_min_offset_per_ch[ch]), static_cast<float>(_max_offset_per_ch[ch])};
      //TLimits gain_errors;
       TLimits imeas_err_errors;
      //gain_errors.min = _min_gain_per_ch[ch] - 1.0;
      //gain_errors.max = _max_gain_per_ch[ch] - 1.0;
      imeas_err_errors.min = _min_imeas_err_per_ch[ch];
      imeas_err_errors.max = _max_imeas_err_per_ch[ch];
      nvm->set_enhanced_errorsPerCh(ch, (TCalItem)(+CAL_ITEM_FIRST_COMP_MI + IR),
				    offset_errors, imeas_err_errors);
    }


    // The average for offset is based on 1 test point (0.0 A).  The avg for
    // gain is based on the measurements for all other test points.
    __avg_offset_all_points /= 1;
    __avg_gain_all_points   /= (sizeof(Points)/sizeof(Points[0])) - 1;
    __avg_imeas_err_all_points   /=1;
  /*  sout << "PPMU MI" << dec << IR << " offset SUMMARY: (min..max)= ("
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
    adcDisconnect();

   return(overallResult);
}



//---------------------------------------------------------------------------
TBSWhatNext CSCDCPpmuCalMI_Comp_ls::BSWhatNext(const csc::UINT32 ch)
{
    double result = cmpOut;
    if       (result <= BS_PDF_LO)      return LOOK_DOWN;
    else if  (result >= BS_PDF_HI)      return LOOK_UP;
    else                                return DONE;
}

//---------------------------------------------------------------------------
// Binary search for comparator threshold.
// We can't search all channels in parallel here, because the PMU bus is
// used for forcing current from channel N+24.
double CSCDCPpmuCalMI_Comp_ls::BSCmpCal(
      unsigned int ch,                 // channel
      pate::Level_Type volt_type,      // Level_VOH_PPMU or Level_VOL_PPMU
      pate::IRangeSelect IR,
      double _lo, double _hi,          // boundaries of the binary search
      double _lsb,                     // bit-weight of the DAC LSB.
      double& mid)                     // return value (array)
{
    pate::VRangeSelect vr = VRangeSelect_IR;
    double  lo = _lo;
    double  hi = _hi;
    bool done = false;

    while (!done)
    {
        // execute common action. i.e. set levels and wait to settle
        mid = (lo + hi) / 2;
        if ( Level_V_IForce == volt_type ) {
           dpin->setPPmuIForce ( ch, VR_range[vr], mid );;
        } else {
           dpin->setVolt(ch, volt_type, VR_range[vr], mid);
        }
#       if 0 && defined(DEBUG_MODE)
        cout << "BSCmpCal:  ch=" << ch << " \tVmid = " << mid
             << "  (lo,hi) = " << lo << ", " << hi << endl;
#       endif

    	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0e-6 * (4<<(7-IR)));
		if (IR == 0)
		{
    		PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0e-6 * 150);
		}

        dpin->getOneChanDiagCmpOut(ch, cmpOut, volt_type);
        if (hi-lo > _lsb) {
           switch (BSWhatNext(ch)) {
               case LOOK_UP:     lo = mid; break;
               case LOOK_DOWN:   hi = mid; break;
               case DONE:        lo = hi = mid; done = true; break;
           }
        } else {
           lo = hi = mid; 
           done = true;
        }
    }
#if 0 &&  defined(DEBUG_MODE)
    cout << "BSCmpCal:  ch=" << ch << " \tcmpOut = " << cmpOut  << endl;
#endif
	return mid;
}
