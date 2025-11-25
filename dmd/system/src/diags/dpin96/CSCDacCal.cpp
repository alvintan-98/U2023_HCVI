//****************************************************************************
//* Copyright(c) Credence Systems Inc. , 2006
//*
//* Version:       1.0
//*
//* Date:          June, 08, 2006
//*
//* Author:        Cheng-Wei Lee
//*
//* Description:   This is the file for gain/offset DAC calibration  
//*               
//****************************************************************************
#include <sstream>
#include <fstream>
#include <iostream>
#include <unistd.h>
#include "CDCCalUtil.h"
#include "CDiagController.h"
#include "CDCCalCommon.h"
#include "CSCDacCal.h"
#include "UtilImpl.h"

#define DAC_CAL_DSP_GAIN_ENABLE         0
#define DAC_CAL_DSP_OFFSET_ENABLE       0
#define DAC_CAL_DSP_GAIN_SUM_ENABLE     0
#define DAC_CAL_DSP_OFFSET_SUM_ENABLE   0
#define DAC_CAL_DSP_VOS_ENABLE          0

using namespace   std;
using namespace   pate;
using namespace   dpin96;

const int         apply_vos_val  = 0;

const csc::UINT16 upper_limit[4] = { 0x399A, 0x799A, 0xB99A, 0xF99A};
const csc::UINT16 lower_limit[4] = { 0x0666, 0x4666, 0x8666, 0xC666};
const double      gain_res       = (1.125 - 0.875) / 65535.0;     // 0xFFFF
const double      offset_res     = (0.432 *   2.0) / 65535.0;     // 0xFFFF
const double      vrange1        =  8.0;
const double      vrange2        = 16.0;
const double      vmid           =  3.0;
const double      vmax           =  7.0;
const double      gain_mid       =  1.0;
const float       wait_time      =  0.001;

//****************************************************************************
//*
//****************************************************************************
CSCDacCal::CSCDacCal(unsigned int slot, CTaskBase *iface)
    : m_diagDisplayUtil ( 0 )
{

   string       str = " ";

   dac_cal_slot        = slot;
   dac_cal_interface   = iface;
   dac_cal_msg_iface   = CSCMessageDriverInterface::getInstance();
   dac_cal_brd_offset  = dac_cal_msg_iface->getSlotConfig(slot).get_m_sequence();
   dac_cal_service     = new CSCDPIN96CardImp(dac_cal_msg_iface->getInstInfoObj(slot), slot,str);
   if ( dac_cal_service->getFeature()->getisGoodADC() == 0 ){
     iface->Trace( "\n Invalid Part Number or FPGA Revision\n", keDCTRACE_ALL );
   }
   dac_cal_util        = new CSCDCCalUtil();

   dac_cal_dpin96_nvm = dac_cal_service->getNvm();

   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( iface );

} // end CSCDacCal::CSCDacCal

//****************************************************************************
//*
//****************************************************************************
CSCDacCal::~CSCDacCal(void)
{

   if (dac_cal_service) {
       delete dac_cal_service;
       dac_cal_service = 0;
   }

   delete m_diagDisplayUtil;
   m_diagDisplayUtil = 0;
} // end CSCDacCal::~CSCDacCal


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetCalFVType(csc::UINT32 channel)
{

   dac_cal_service->getPateDataFromHWByPin(channel, A_PE_PPMU_DIAG,
                                     (csc::UINT16&)dac_cal_save_ppmu_diag);
   
   dac_cal_service->loadPateDataByPin(channel, A_PE_PPMU_DIAG, 
                        PATE_MU0_DIAG_WE | PATE_MU0_DIAG_V_FV |
                        PATE_SEL_MU0_TEST_CAL);

} // end CSCDacCal::DacCalSetCalFVType

//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestoreCalFVType(csc::UINT32 channel)
{

   csc::UINT32          temp;

   temp = dac_cal_save_ppmu_diag | PATE_MU0_DIAG_WE | PATE_SEL_MU0_DIAG_MEAS;
   
   dac_cal_service->loadPateDataByPin(channel, A_PE_PPMU_DIAG, temp);

} // end CSCDacCal::DacCalRestoreCalFVType

//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetFvRange(csc::UINT32 channel, csc::UINT32 range)
{

   csc::UINT32          temp1;
   csc::UINT32          temp2;

   dac_cal_service->getPateDataFromHWByPin(channel, A_PE_PPMU_VR,
                                      (csc::UINT16&)dac_cal_save_ppmu_vr);

   switch (range) {
        case 0  : temp1 = PATE_FV_VR0; break;
        case 1  : temp1 = PATE_FV_VR1; break;
        case 2  : temp1 = PATE_FV_VR2; break;
        default : temp1 = PATE_FV_IR;  break;
   }
   temp2 = (dac_cal_save_ppmu_vr & 0x0000FE3F) | temp1;

   dac_cal_service->loadPateDataByPin(channel, A_PE_PPMU_VR, temp2);

} // end CSCDacCal::DacCalSetFvRange

//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestoreFvRange(csc::UINT32 channel)
{

   dac_cal_service->loadPateDataByPin(channel, A_PE_PPMU_VR,
                                dac_cal_save_ppmu_vr | PATE_FV_VR0);

} // end CSCDacCal::DacCalRestoreFvRange


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetDisableVSense(csc::UINT32 channel)
{

   dac_cal_service->getPateDataFromHWByPin(channel, A_PE_PPMU_EXT_F_S,
                                 (csc::UINT16&)dac_cal_save_ppmu_ext_f_s);

   dac_cal_service->loadPateDataByPin(channel, A_PE_PPMU_EXT_F_S,
                     dac_cal_save_ppmu_ext_f_s & PPMU_EN_EXT_SENSE_DISABLE);

} // end CSCDacCal::DacCalSetDisableVSense


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestoreDisableVSense(csc::UINT32 channel)
{

   dac_cal_service->loadPateDataByPin(channel, A_PE_PPMU_EXT_F_S,
                     dac_cal_save_ppmu_ext_f_s | PPMU_EN_EXT_SENSE_DISABLE);

} // end CSCDacCal::DacCalRestoreDisableVSense


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetEnableMonitor(csc::UINT32 channel)
{

   dac_cal_service->getPateDataFromHWByPin(channel, A_PE_CENT_MNTR,
                                 (csc::UINT16&)dac_cal_save_pe_cent_mntr);

   if (channel % 2) {
       dac_cal_service->loadPateDataByPin(channel, A_PE_CENT_MNTR,
                                 PATE_SEL_MONITOR_1 | PATE_MONITOR_OE_ENABLE);
   } else {
       dac_cal_service->loadPateDataByPin(channel, A_PE_CENT_MNTR,
                                 PATE_SEL_MONITOR_0 | PATE_MONITOR_OE_ENABLE);
   }

} // end CSCDacCal::DacCalSetEnableMonitor


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestoreMonitor(csc::UINT32 channel)
{

   dac_cal_service->loadPateDataByPin(channel, A_PE_CENT_MNTR,
                dac_cal_save_pe_cent_mntr | PATE_SEL_MONITOR_0 |
                PATE_MONITOR_OE_DISABLE);

} // end CSCDacCal::DacCalRestoreMonitor


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetAdcRelay(csc::UINT32 relay)
{

   dac_cal_service->readPageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL,
                                        dac_cal_save_adc_in_rly_cntl);
   
   dac_cal_service->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL,
                                        relay);

} // end CSCDacCal::DacCalSetAdcRelay

//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestoreAdcRelay(void)
{

   dac_cal_service->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL,
                                        dac_cal_save_adc_in_rly_cntl);

} // end CSCDacCal::DacCalRestoreAdcRelay


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetPeGrpSel(csc::UINT32 channel)
{

   csc::UINT32          mask = 1;
   int                  shift;

   dac_cal_service->readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL,
                                        dac_cal_save_pe_grp_sel);

   shift = channel / 24;
   mask <<= shift;
   dac_cal_service->writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL, mask);

} // end CSCDacCal::DacCalSetPeGrpSel


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestorePeGrpSel(void)
{

   dac_cal_service->writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL, 
                                        dac_cal_save_pe_grp_sel);
 
} // end CSCDacCal::DacCalRestorePeGrpSel


//****************************************************************************
//* Set gain DAC
//****************************************************************************
void
CSCDacCal::DacCalSetPinGain(csc::UINT32 channel, csc::UINT16 gain)
{

   dac_cal_service->getPateDataFromHWByPin(channel, A_PE_GN_V_FV,
                                        dac_cal_save_pin_gain);

   dac_cal_service->loadPateDataByPin(channel, A_PE_GN_V_FV, gain);

} // end CSCDacCal::DacCalSetPinGain

//****************************************************************************
//* Restore gain DAC
//****************************************************************************
void
CSCDacCal::DacCalRestorePinGain(csc::UINT32 channel)
{

   dac_cal_service->loadPateDataByPin(channel, A_PE_GN_V_FV,
                                                dac_cal_save_pin_gain);

} // end CSCDacCal::DacCalRestorePinGain

//****************************************************************************
//* Set offset DAC
//****************************************************************************
void
CSCDacCal::DacCalSetPinOffset(csc::UINT32 channel, csc::UINT16 offset)
{

   dac_cal_service->getPateDataFromHWByPin(channel, A_PE_OFS_V_FV,
                                        dac_cal_save_pin_offset);

   dac_cal_service->loadPateDataByPin(channel, A_PE_OFS_V_FV, offset);

} // end CSCDacCal::DacCalSetPinOffset

//****************************************************************************
//* Restore offset DAC
//****************************************************************************
void
CSCDacCal::DacCalRestorePinOffset(csc::UINT32 channel)
{

   dac_cal_service->loadPateDataByPin(channel, A_PE_OFS_V_FV,
                                                dac_cal_save_pin_offset);

} // end CSCDacCal::DacCalRestorePinOffset


//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalSetForceDac(csc::UINT32 channel, double range, double force)
{

   csc::UINT32          pinGroup;

   dac_cal_service->getVForce(channel, dac_cal_save_vforce);

   pinGroup = channel + dac_cal_brd_offset * CSCDCCalCommon::getNumCh();
   dac_cal_service->setVForce(pinGroup, range, force);

} // end CSCDacCal::DacCalSetForceDac

//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalRestoreForceDac(csc::UINT32 channel, double range)
{

   csc::UINT32          pinGroup;

   pinGroup = channel + dac_cal_brd_offset * CSCDCCalCommon::getNumCh();
   dac_cal_service->setVForce(pinGroup, range, dac_cal_save_vforce);

} // end CSCDacCal::DacCalRestoreForceDac

//****************************************************************************
//*
//****************************************************************************
int
CSCDacCal::DacCalGainCal(void)
{

   stringstream         sout;
   csc::UINT32          channel;
   csc::UINT32          index;
   double               high;
   double               low;
   double               meas;
   double               gain;
   double               offset;
   double               vos;
   int                  ret;

   ret = true;

   DacCalSetAdcRelay(MONITOR_TO_ADCIN);
   for (channel = 0; channel < CSCDCCalCommon::getNumCh(); channel += 2) {
       DacCalSetPeGrpSel(channel);
       DacCalSetCalFVType(channel);              // Set MU-Diag=4 Sel-MU-Diag=1
       DacCalSetFvRange(channel, 1);             // Set to VR1
       DacCalSetDisableVSense(channel);          // Set Sel-MU to 0
       DacCalSetEnableMonitor(channel);          // Set Sel-MOD=0 Mon-OE=1
       DacCalSetForceDac(channel, vrange1, vmax);// Set force to 7.0 V
       DacCalSetPinOffset(channel, 0x7FFF);      // Set offset to 0.0 V

#      if (DAC_CAL_DSP_GAIN_ENABLE)
       printf("Channel=%ld Gain\n", channel);
#      endif

       if (apply_vos_val) {
           vos = dac_cal_offset_array[channel / 2];
       }
       else {
           vos = 0.0;
       }

       //*********************************************************************
       //* Calculate the data for 4 segments
       //*********************************************************************
       for (index = 0; index < 4; index++) {
           DacCalSetPinGain(channel, lower_limit[index]);
           CSCUtilImpl::DMD_wait(wait_time);   // 1 msec
           meas   = dac_cal_service->cd_adcMeasVolt(20);
           low    = (meas - vmid - vos) / (vmax - vmid);

#          if (DAC_CAL_DSP_GAIN_ENABLE)
           printf("   Idx=%ld\n", index);
           printf("      meas_lo=%f meas_exp=%f gain_lo=%f gain_exp=%f\n", meas,
                        (vmax -3.0)*(gain_res * lower_limit[index] + 0.875)+3.0,
                        low, gain_res * lower_limit[index] + 0.875);
#          endif

           DacCalSetPinGain(channel, upper_limit[index]);
           CSCUtilImpl::DMD_wait(wait_time);   // 1 msec
           meas = dac_cal_service->cd_adcMeasVolt(20);
           high = (meas - vmid - vos) / (vmax - vmid);

#          if (DAC_CAL_DSP_GAIN_ENABLE)
           printf("      meas_hi=%f meas_exp=%f gain_hi=%f gain_exp=%f\n", meas,
                        (vmax - 3.0)*(gain_res*upper_limit[index] + 0.875)+3.0,
                        high, gain_res * upper_limit[index] + 0.875);
#          endif

           gain = (high - low)  / 
                        (gain_res * (upper_limit[index] - lower_limit[index]));

           offset = (high - gain_mid) - gain *
                        (gain_res * upper_limit[index] + 0.875 - gain_mid);

           dac_cal_dpin96_nvm->setGainDacGainCor(channel, index, (float)gain);
           dac_cal_dpin96_nvm->setGainDacOffsetCor(channel,index,(float)offset);

#          if (DAC_CAL_DSP_GAIN_ENABLE)
           printf("      gain_gain=%f gain_offset=%f\n", gain, offset);
#          endif
       }
       DacCalRestorePinOffset(channel);
       DacCalRestoreForceDac(channel, vrange1);
       DacCalRestoreMonitor(channel);
       DacCalRestoreDisableVSense(channel);
       DacCalRestoreFvRange(channel);
       DacCalRestoreCalFVType(channel);
       DacCalRestorePeGrpSel();
   }
   DacCalRestoreAdcRelay();

#  if (DAC_CAL_DSP_GAIN_SUM_ENABLE)
   for (channel = 0; channel < CSCDCCalCommon::getNumCh(); channel += 2) {
       printf("Channel=%ld\n", channel);
       for (index = 0; index < 4; index++) {
           printf("index=%ld G_Gain=%f G_Offset=%f\n", index,

                dac_cal_dpin96_nvm->getGainDacGainCor(channel, index),
                dac_cal_dpin96_nvm->getGainDacOffsetCor(channel, index));
       }
   }
#  endif

   return(ret);

} // end CSCDacCal::DacCalGainCal

//****************************************************************************
//*
//****************************************************************************
int
CSCDacCal::DacCalOffsetCal(void)
{

   csc::UINT32          channel;
   csc::UINT32          index;
   double               high;
   double               low;
   double               meas;
   double               gain;
   double               offset;
   int                  ret;

   ret = true;

   DacCalSetAdcRelay(MONITOR_TO_ADCIN);
   for (channel = 0; channel < CSCDCCalCommon::getNumCh(); channel += 2) {
       DacCalSetPeGrpSel(channel);
       DacCalSetCalFVType(channel);              // Set MU-Diag=4 Sel-MU-Diag=1
       DacCalSetFvRange(channel, 1);             // Set to VR1
       DacCalSetDisableVSense(channel);          // Set Sel-MU to 0
       DacCalSetEnableMonitor(channel);          // Set Sel-MOD=0 Mon-OE=1
       DacCalSetForceDac(channel, vrange1, vmid);// Set force to 3.0 V
       DacCalSetPinGain(channel, 0x7FFF);        // Set gain to 1.0

       if (apply_vos_val) {
           DacCalSetPinOffset(channel, 0x7FFF);  // Set offset to 0.0 V
           CSCUtilImpl::DMD_wait(wait_time);             // 1 msec
           dac_cal_offset_array[channel / 2] =
                            dac_cal_service->cd_adcMeasVolt(20) - vmid;
       }

#      if (DAC_CAL_DSP_OFFSET_ENABLE)
       printf("Channel=%ld Offset\n", channel);
#      endif

       //*********************************************************************
       //* Calculate the data for 4 segments
       //*********************************************************************
       for (index = 0; index < 4; index++) {
           DacCalSetPinOffset(channel, lower_limit[index]);
           CSCUtilImpl::DMD_wait(wait_time);   // 1 msec
           meas   = dac_cal_service->cd_adcMeasVolt(20);
           low    = meas - vmid;
#          if (DAC_CAL_DSP_OFFSET_ENABLE)
           {
              float     data;

              if (lower_limit[index] < 0x7FFF) {
                 data = (-1.0) * offset_res * (0x7FFF - lower_limit[index]);
              }
              else {
                 data = offset_res * (lower_limit[index] - 0x7FFF);
              }
              printf("   index=%ld\n", index);
              printf("      meas_lo=%f expect_lo=%f offset=%f offset_lo=%f\n",
                        meas, vmid + data, data, low);
           }
#          endif

           DacCalSetPinOffset(channel, upper_limit[index]);
           CSCUtilImpl::DMD_wait(wait_time);   // 1 msec
           meas = dac_cal_service->cd_adcMeasVolt(20);
           high = meas - vmid;
#          if (DAC_CAL_DSP_OFFSET_ENABLE)
           {
              float     data;

              if (upper_limit[index] < 0x7FFF) {
                 data = (-1.0) * offset_res * (0x7FFF - upper_limit[index]);
              }
              else {
                 data = offset_res * (upper_limit[index] - 0x7FFF);
              }
              printf("      meas_hi=%f expect_hi=%f offset=%f offset_hi=%f\n",
                        meas, vmid + data, data, high);
           }
#          endif

           gain = (high - low)  / 
                  (offset_res * (upper_limit[index] - lower_limit[index]));

           if (upper_limit[index] < 0x7FFF) {
              offset = high + gain * offset_res * (0x7FFF - upper_limit[index]);
           }
           else {
              offset = high - gain * offset_res * (upper_limit[index] - 0x7FFF);
           }

           dac_cal_dpin96_nvm->setOffsetDacGainCor(channel, index, (float)gain);
           dac_cal_dpin96_nvm->setOffsetDacOffsetCor(channel, index,
                                                                (float)offset);

#          if (DAC_CAL_DSP_OFFSET_ENABLE)
           printf("      offset_gain=%f offset_offset=%f\n", gain, offset);
#          endif

       }
       DacCalRestorePinGain(channel);
       DacCalRestoreForceDac(channel, vrange1);
       DacCalRestoreMonitor(channel);
       DacCalRestoreDisableVSense(channel);
       DacCalRestoreFvRange(channel);
       DacCalRestoreCalFVType(channel);
       DacCalRestorePeGrpSel();
   }
   DacCalRestoreAdcRelay();

#  if (DAC_CAL_DSP_VOS_ENABLE)
   for (index = 0; index < NUM_CH_D96 / 2; index++) {
       printf("Index=%ld Vos=%f\n", index, dac_cal_offset_array[index]);
   }
#  endif

#  if (DAC_CAL_DSP_OFFSET_SUM_ENABLE)
   for (channel = 0; channel < CSCDCCalCommon::getNumCh(); channel += 2) {
       printf("Channel=%ld\n", channel);
       for (index = 0; index < 4; index++) {
           printf("index=%ld O_Gain=%f O_Offset=%f\n", index,
                dac_cal_dpin96_nvm->getOffsetDacGainCor(channel, index),
                dac_cal_dpin96_nvm->getOffsetDacOffsetCor(channel, index));
       }
   }
#  endif

   return(ret);

} // end CSCDacCal::DacCalOffsetCal

//****************************************************************************
//*
//****************************************************************************
void
CSCDacCal::DacCalInit(void)
{

   //*************************************************************************
   //* disconnect all ch from calBus
   //*************************************************************************
   // dac_cal_util->setPPmuBankRelays(false, 0xFF);

   //*************************************************************************
   //* disconnect all ch from calBus
   //*************************************************************************
   dac_cal_service->setCalBusFS(RT_VP_ALL_CH, false);

   //*************************************************************************
   //* disconnect all res from calBus
   //*************************************************************************
   dac_cal_service->setCalResRelays(false, 0xFF);

   //*************************************************************************
   //* Disconnect Vref DAC from ADC
   //*************************************************************************
   dac_cal_service->setADCRelays(false, 0xFFFFFF);

   //*************************************************************************
   //* connect ADC to CalBus SH  
   //*************************************************************************
   dac_cal_service->setADCRelays(true, cal_sh_to_adcin);

   TIME_DELAY_us(10000);

} // end CSCDacCal::DacCalInit

//****************************************************************************
//*
//****************************************************************************
int
CSCDacCal::DacCalRunCalibration(void)
{

   int          ret1;
   int          ret2;

   DacCalInit();

   dac_cal_dpin96_nvm->initGainOffsetDac();

   ret1 = DacCalOffsetCal();
   ret2 = DacCalGainCal();

   //*************************************************************************
   //* Flush the data
   //*************************************************************************
   dac_cal_dpin96_nvm->set_eeprom();

   if ((ret1 != true) || (ret2 != true)) {
       return(false);
   }
   else {
       return(true);
   }

} // end CSCDacCal::DacCalRunCalibration
