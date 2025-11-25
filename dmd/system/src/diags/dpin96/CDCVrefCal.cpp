//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCVrefCal.cpp $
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
// Description: This file describes Vref calibration for DPIN128 board
//             
//
// 12/12/03 EG: Created
//

#include "CDCVrefCal.h"
#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>
#include "CDCMsrLimits.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "UtilImpl.h"


using namespace std;

int id_inc = 0;
//---------------------------------------------------------------------------
// class CDCVrefCal
//---------------------------------------------------------------------------
//##ModelId=4011B7EF021E
CSCDCVrefCal::CSCDCVrefCal(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM,
      CTaskBase *task)
{
    dpin   = _dpin;
    extDMM = _extDMM;
    // CP1 = -0.5, CP2 = +5.5   (volts)
    // TP0 = +2.5, TP1 = -1.5, TP2 = +6.5
#if 0
    CP1=VREF_AND_ADC_CP1; CP2=VREF_AND_ADC_CP2; 
    TP0=VREF_AND_ADC_TP0; TP1=VREF_AND_ADC_TP1; TP2=VREF_AND_ADC_TP2;
#else
    CP1 = -2.0; CP2 = +6.5;
    TP0=VREF_AND_ADC_TP0; TP1=VREF_AND_ADC_TP1; TP2=VREF_AND_ADC_TP2;
    dpin->getNvm()->setVrefCP1(CP1);
    dpin->getNvm()->setVrefCP2(CP2);
#endif
    m_numTP = 0;
    TP[m_numTP++] = VREF_AND_ADC_TP0;
    TP[m_numTP++] = VREF_AND_ADC_TP1;
    TP[m_numTP++] = VREF_AND_ADC_TP2;
    TP[m_numTP++] = 0.0;
    TP[m_numTP++] = 4.0;
    TP[m_numTP++] = 6.0;

    m_DCInterface = task;
    m_calUtil = new CSCDCCalUtil();
    m_calUtil->set_name("DCVrefCal");
    m_calUtil->set_desc("Calibrate DAC using external DMM.");
    m_calUtil->set_details("DAC");
    assert(m_numTP < CSCDCVrefCal::MAX_TP);
}

// dtor
CSCDCVrefCal::~CSCDCVrefCal()
{
   delete m_calUtil;
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EF0229
int CSCDCVrefCal::calibrate(int& testID)
{
   const double m_goal = 1.0;
   double v_CP1, v_CP2, m1, offset_TP0, vref_gain_cor, vref_offset_cor;
   double result;
   teTaskResult resCP1, resCP2;
   int ret(keCMD_CONTINUE), returnValue = keTR_PASSED;
   const int inc_gain = 10;


   m_calUtil->set_test_mode(CAL);
   if(previewOnly())
       return keTR_PASSED;

   dpin->getNvm()->setVrefCor(1.0, 0.0);  // reset calibration values
   dpin->getNvm()->setVrefCalibrated(false);

   dpin->setCalBusFS(RT_VP_ALL_CH, false);    // disconnect all ch
   dpin->setPPmuBankRelays(false, 0xFF);
   dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
   dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
   adcToVref(true); 
   adcToCalBusHigh(true);  // connect VRef to CalBus
   dpin->setBPCalBusRelay(true);      // connect CalBus to DmdCalBus (i.e. to ext DMM)

   if(keCMD_STOP == m_DCInterface->CheckState())
       return keTR_ABORTED;

	TIME_DELAY_us (20);

   if(keCMD_STOP == m_DCInterface->CheckState())
       return keTR_ABORTED;

   // measure v_CP1 voltage
   id_inc += inc_gain;
   do
   {
        dpin->setVRefVolt(CP1);

        TIME_DELAY_us (20);

        if(keCMD_STOP == m_DCInterface->CheckState())
        {
            adcDisconnect();
            dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
            return keTR_ABORTED;
        }

        extDMM->dmdVoltConfig();
        v_CP1 = extDMM->measVoltFH();
        dpin->getNvm()->setVrefCP1(v_CP1);
        /**/   dpin->startADCConversion();
        /**/   dpin->getADCMeasResult(result);
           
        result = v_CP1 - CP1;

        if ( m_DCInterface->m_dlog->DLog(testID++, "Calibrate DAC (using DMM)", result, -MAX_DIFF_VREF_CAL, MAX_DIFF_VREF_CAL, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT)) 
        {
            resCP1 = keTR_PASSED;
        }
        else
        {
            resCP1 = keTR_FAILED;
            returnValue = keTR_FAILED;
        }

        ret = m_DCInterface->ReportMsrmntResult(resCP1);
   } while(ret == keCMD_REPEAT_MEASUREMENT);

   if(ret == keCMD_STOP)
   {
       adcDisconnect();
       dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
       return keTR_ABORTED;
   }
   else if(ret == keCMD_MAX_FAIL)
   {
       adcDisconnect();
       dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
//       return keTR_FAILED;
       returnValue = keTR_FAILED;
   }

// measure v_CP2 voltage
   id_inc += inc_gain;
   do
   {
        dpin->setVRefVolt(CP2);
        TIME_DELAY_us (20);

        if(keCMD_STOP == m_DCInterface->CheckState())
        {
            adcDisconnect();
            dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
            return keTR_ABORTED;
        }

        extDMM->dmdVoltConfig();
        v_CP2 = extDMM->measVoltFH();
        dpin->getNvm()->setVrefCP2(v_CP2);
        /**/   dpin->startADCConversion();
        /**/   dpin->getADCMeasResult(result);
        /**/   sout << "DAC=" << CP2 << " => ADC=" << result <<  " DMM=" << v_CP2;
           
        result = v_CP2 - CP2;

        if ( m_DCInterface->m_dlog->DLog(testID++, "Calibrate DAC (using DMM), Measure result", result, -MAX_DIFF_VREF_CAL, MAX_DIFF_VREF_CAL, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT)) 
        {
            resCP2 = keTR_PASSED;
        }
        else
        {
            resCP2 = keTR_FAILED;
            returnValue = keTR_FAILED;
        }


        ret = m_DCInterface->ReportMsrmntResult(resCP2);
   } while(ret == keCMD_REPEAT_MEASUREMENT);

// calculate corrections (gain_cor and offset_cor)
   offset_TP0      = v_CP1 - CP1 ;
   vref_offset_cor = - offset_TP0;
   m1 = (v_CP2 - v_CP1) / (CP2 - CP1);
   vref_gain_cor = m_goal / m1;

   adcDisconnect();
   dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus

   if(ret == keCMD_STOP)
   {
       return keTR_ABORTED;
   }
   else if(ret == keCMD_MAX_FAIL)
   {
//       return keTR_FAILED;
       returnValue = keTR_FAILED;
   }

   dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_DAC, CAL/*test_mode*/,
                        GAIN/*gain_offset*/, false/*pass*/);
   dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_DAC, CAL/*test_mode*/,
                        OFFSET/*gain_offset*/, false/*pass*/);
	
   bool bool_vref_gain = m_DCInterface->m_dlog->DLog(testID++, "Calibrate DAC (using DMM), for gain", vref_gain_cor, 0.8, 1.2, U_NULL, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT );
   bool bool_vref_offset = m_DCInterface->m_dlog->DLog(testID++, "Calibrate DAC (using DMM), for offset", vref_offset_cor, -VREF_AND_ADC_MAX_OFFSET, VREF_AND_ADC_MAX_OFFSET, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT );
   if ( ! bool_vref_gain || ! bool_vref_offset)
   {
       returnValue = keTR_FAILED;
   }

   bool pass = (returnValue == keTR_PASSED);
   if(keCMD_STOP == m_DCInterface->CheckState())
       return keTR_ABORTED;

    dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_DAC, CAL/*test_mode*/,
                        GAIN/*gain_offset*/, pass);
    dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_DAC, CAL/*test_mode*/,
                        OFFSET/*gain_offset*/, pass);
    // store corrections
    dpin->getNvm()->setVrefCor(vref_gain_cor, vref_offset_cor);
       // not needed - already done
    dpin->getNvm()->setVrefCalibrated(pass);

    // For Vref cal, we will automatically commit cal values in the
    // event that it passed.  We only query the user if cal failed.
    if (m_calUtil->checkCommit(pass, m_DCInterface) == true)
    {
       dpin->getNvm()->set_eeprom();
    }

   return (keCMD_STOP == m_DCInterface->CheckState() ? keTR_ABORTED : returnValue);
}

#define VREF_CHAR 1
#undef  VREF_CHAR

//---------------------------------------------------------------------------
int CSCDCVrefCal::verify(const TVerify verify,int& testID)
{
   double vlow, vhigh;
   double errors[CSCDCVrefCal::MAX_TP];
//   int results[CSCDCVrefCal::MAX_TP];
   double v_TP[CSCDCVrefCal::MAX_TP];
   double vrefGainCor, vrefOffsetCor;
   double result=0;
   double Vmin, Vmax, Vavg;
   //double diff;
   unsigned int  numSamples = 5;
   int i, ret(keCMD_CONTINUE), returnValue = keTR_PASSED;
   double dMeasurLimit = 0;
   //int IDstart = 
   const int inc_gain = 10;

   switch (verify) 
   {
        case PRE_CAL:
            dMeasurLimit = MAX_DIFF_VREF_CAL;
            m_calUtil->set_test_mode(CAL);
            break;
        case POST_CAL:
        default:
            dMeasurLimit = MAX_DIFF_VREF_VERIF;
            m_calUtil->set_test_mode(VER);
            break;
   }


    if(previewOnly())
        return keTR_PASSED;

    if (verify == PRE_CAL)
    {
       vrefGainCor = dpin->getNvm()->getVrefGainCor();       // save old values
       vrefOffsetCor = dpin->getNvm()->getVrefOffsetCor();
       dpin->getNvm()->setVrefCor(1.0, 0.0);  // reset calibration values
       dpin->getNvm()->setVrefCalibrated(false);
    }
    adcDisconnect();
    dpin->setCalBusFS(RT_VP_ALL_CH, false);    // disconnect all ch
    dpin->setPPmuBankRelays(false, 0xFF);
    dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
    dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus

    if(keCMD_STOP == m_DCInterface->CheckState())
    {
        return keTR_ABORTED;
    }

    adcToVref(true); 
    adcToCalBusHigh(true);  // connect VRef to CalBus
    dpin->setBPCalBusRelay(true);      // connect CalBus to DmdCalBus (i.e. to ext DMM)

    if(keCMD_STOP == m_DCInterface->CheckState())
    {
        return keTR_ABORTED;
    }
    
    // measure 'GND' voltage
    vlow = 0;                     /**/

#if defined(VREF_CHAR)
    extDMM->setNPLC(FRes, 0.02);
    extDMM->setNPLC(Volt, 0.02);
       //extDMM->dmdVoltConfig();
    extDMM->setVoltRng(1.0);
    extDMM->setVoltRes(0.000001);

    //for (i=0; i<(int)65536; i++)
    for (i=10486; i<(int)19668; i++)
#else
    for(i=0; i<(int)m_numTP; i++)
#endif
    {
       // measure v_TP0 voltage and store it in TP0
#if defined(VREF_CHAR)
       double Vexpect = -2.5 + (i * 10.0/65535.0);
       dpin->setVRefVolt(Vexpect);
#else
       dpin->setVRefVolt(TP[i]);
#endif
       TIME_DELAY_us (20);
#if !defined(VREF_CHAR)
       extDMM->confVoltRng(tenVolt, numSamples);
#endif
       //extDMM->dmdVoltConfig();
#if defined(VREF_CHAR)
       extDMM->readMeter(vhigh);
       Vmin = Vmax = Vavg = 0.0;
       result = 0.0;
#else
       extDMM->readMeter(vhigh);
       extDMM->getMin(Vmin);
       extDMM->getMax(Vmax);
       extDMM->getAver(Vavg);
       dpin->startADCConversion();
       dpin->getADCMeasResult(result);  // isn't this obsolete? This 'result' value is never used
#endif
#if defined(VREF_CHAR)
       //vhigh = extDMM->measVoltFH();
       v_TP[0] = vhigh - vlow;
       errors[0] = Vexpect - vhigh;
#else
       v_TP[i] = vhigh - vlow;
       errors[i] = v_TP[i] - TP[i];
#endif
#if !defined(VREF_CHAR)
       if (verify == PRE_CAL) 
       {
          switch(i)
          {
            case 0:
                dpin->getNvm()->setVrefTP0(v_TP[0]); break;
            case 1:
                dpin->getNvm()->setVrefTP1(v_TP[1]); break;
            case 2:
                dpin->getNvm()->setVrefTP2(v_TP[2]); break;
            default:
                break;
          }
       }
#endif

#if defined(VREF_CHAR)
       //diff = errors[0];
#else
       //diff = errors[i];
#endif
//       if(diff < 0)
//           diff = -diff;
//
    //the same id_inc offset can be used in both both  "External DC Cal" and External DC Verify
    //since id basees are different
       stringstream comment;
       comment << "Verify DAC (using DMM), TP[" << i<<"]";
       if (! m_DCInterface->m_dlog->DLog(testID++, comment.str().c_str(), v_TP[i], TP[i]-dMeasurLimit, TP[i] + dMeasurLimit, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT)) 
       {
           returnValue = keTR_FAILED;
       }

       ret = m_DCInterface->ReportMsrmntResult((teTaskResult)ret);

       if(ret == keCMD_REPEAT_MEASUREMENT)
	   	{
			i--;
			id_inc=-inc_gain;
		}
       else if(ret == keCMD_STOP  ||  ret == keCMD_MAX_FAIL)
           break;
    }

    //
    // A five second delay after we open the Cal Bus Relay changes the A/D reading of the 
    // D/A at 6.5 volts by one millivolt.  Jeff has persueded Wai-Kong that scheduling
    // considerations preclude finding out why.
    // KRB 2-24-2012
    // 
    double t1 = 5;

    adcDisconnect();
    dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
    CSCUtilImpl::DMD_wait(t1);

    if (verify == PRE_CAL) 
    {
       dpin->getNvm()->setVrefCor(vrefGainCor, vrefOffsetCor);    // restore old vref_cor_values
       dpin->getNvm()->setVrefCalibrated(true);
    }

    if(i < (int)m_numTP)
    {
        if(ret == keCMD_STOP)
        {
            return keTR_ABORTED;
        }
        else
        {
                assert(ret == keCMD_MAX_FAIL);
            return keTR_FAILED;
        }
    }

    if (verify != PRE_CAL)
    {
       double _min=100, _avg=0, _max=-100;
       for (i=0; i<(int)m_numTP; i++)
       {
           double v = errors[i];   
           if (v < _min)           _min = v;
           if (v > _max)           _max = v;
           _avg += v;
       }
       _avg /= m_numTP;
       dpin->getNvm()->set_DAC_statistic (_min, _avg, _max);
       dpin->getNvm()->set_errorsPerCh(0/*ch*/, CAL_ITEM_DAC, _min, _max);
    }


    // (Old comment) Verify does not calculate a pass/fail status at this time.
    //                BJW, 2005-08-31.
    //               always commit Vref Verify, since it doesn't generate a pass/fail result.

    // Now we have pass/fail value in 'returnValue' (Andranik, 2006-03-27)

    if (m_calUtil->checkCommit((returnValue == keTR_PASSED), m_DCInterface) == true)
    {
       dpin->getNvm()->set_eeprom();
    }

    return (keCMD_STOP == m_DCInterface->CheckState() ? keTR_ABORTED : returnValue);
}


