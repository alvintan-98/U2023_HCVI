//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCAdcCal.cpp $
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
// Description: This file describe Adc calibration for DPIN128 board
//             
//
// 12/12/03 EG: Created
//

#include "CDCAdcCal.h"
#include <math.h>                       // sqrt()
#include "CDCMsrLimits.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"

#include "TestIDRegistry_chk.h"

using namespace std;

extern int id_inc;

static const int inc_gain = 10;
//---------------------------------------------------------------------------
// class CDCAdcCal
//---------------------------------------------------------------------------
CSCDCAdcCal::CSCDCAdcCal(TDpinCard* _dpin, CTaskBase *task)
{
    dpin = _dpin;
#if 0
    CP1=VREF_AND_ADC_CP1; CP2=VREF_AND_ADC_CP2; 
    TP0=VREF_AND_ADC_TP0; TP1=VREF_AND_ADC_TP1; TP2=VREF_AND_ADC_TP2;
#else
    // I changed the cal points to match those used in Vref cal.  The ADC cal
    // algorithm will fail if they don't match.   B. White, 2006-01-24.
    CP1=-2.0; CP2=6.5; 
    TP0=VREF_AND_ADC_TP0; TP1=VREF_AND_ADC_TP1; TP2=VREF_AND_ADC_TP2;
#endif

    m_numTP = 0;
    TP[m_numTP++] = VREF_AND_ADC_TP0;
    TP[m_numTP++] = VREF_AND_ADC_TP1;
    TP[m_numTP++] = VREF_AND_ADC_TP2;
    TP[m_numTP++] = 0.0;
    TP[m_numTP++] = 3.0;
    TP[m_numTP++] = 4.0;
    TP[m_numTP++] = 5.0;
#if 0
    // The current DPIN96 hdw does not perform well at 7V.  BJW, 2006-03-16
    TP[m_numTP++] = 7.0;
#endif

    m_DCInterface = task;
    m_calUtil = new CSCDCCalUtil();
    m_calUtil->set_name("DCAdcCal");
    m_calUtil->set_desc("Calibrate ADC (using DAC as REFERENCE).");
    m_calUtil->set_details("DAC");
    assert(m_numTP < CSCDCAdcCal::MAX_TP);
}

// dtor
CSCDCAdcCal::~CSCDCAdcCal()
{
   delete m_calUtil;
}

//---------------------------------------------------------------------------
//##ModelId=4011B7ED00E5
double CSCDCAdcCal::measAdc(bool printHeaders)
{
// enable comments '//' & do ADC_NUM_MEAS = 10000 to allow histogram display
    const int ADC_NUM_MEAS = 100;
    double ret, result, _max, _min, ave=0.0;
    double s2=0.0;
//    double y_data[ADC_NUM_MEAS];
    TIME_DELAY_us ( ADC_DELAY_PRE );
    for (int i=0; i<ADC_NUM_MEAS; i++) {
        dpin->startADCConversion();
        TIME_DELAY_us ( ADC_DELAY_SAMPLE );
        if (!dpin->getADCMeasResult(result) ) {
            sout << "\nERROR: !!!!!!!!!!!!!!! ADC WAS BUSY !!!!!!!!!!!!!!!!!\n" ;
            m_DCInterface->LogMessage(1,sout);
            continue;
        }        
//        y_data[i] = result;
        if (i==0) { 
            _max = _min = result;
        } else {
            if (result > _max) _max = result;
            if (result < _min) _min = result;
        }
        ave += result;
        s2  += result*result;
    }
    ret = ave/ADC_NUM_MEAS;
    int N = ADC_NUM_MEAS;
    ave = ave/N;
    double stdev_ = sqrt((s2 - (N*ave*ave)) / (N-1));

#if 0
    if (printHeaders == true) {
       sout << setw(12) << "Min" << setw(12) << "Avg" << setw(12) << "Max"
            << setw(12) << "Range" << setw(12) << "Std Dev" << endl;
    }
    sout.precision(5);
    sout << setw(12) << _min
         << setw(12) << ave
         << setw(12) << _max
         << setw(12) << (_max - _min)
         << setw(12) << stdev_
         << endl;

    m_DCInterface->LogMessage(1,sout);
#endif
//    hist("=== DAC->ADC noise histogram (10000 meas) ===", y_data, ADC_NUM_MEAS);
    return ret;
}

//---------------------------------------------------------------------------
//##ModelId=4011B7ED00DB
int CSCDCAdcCal::calibrate(int& testID)
{
   const double m_goal = 1.0;
   double v_CP1, v_CP2, m1, offset_TP0;
   double vref_CP1, vref_CP2, gain_cor, offset_cor;
   double diff;
   teTaskResult resCP1, resCP2;
   int ret, returnValue = keTR_PASSED;

   m_calUtil->set_test_mode(CAL);
//   m_DCInterface->m_dlog->DLogTestMessage(1, "ADC: calibrate...");
   if (previewOnly())
       return keTR_PASSED;

   double vrefGainCor = dpin->getNvm()->getVrefGainCor();   // save old vref_cor_values
   double vrefOffsetCor = dpin->getNvm()->getVrefOffsetCor();
   // I think we want to use the calibrated Vref values during ADC cal.
   //   BJW, 2006-01-24.
   // No, we don't.  We should program un-calibrated Vref values, and the
   // correction is applied when calculating gain & offset, below (for
   // example, see vref_CP1).
   //   BJW, 2006-09-19.
   // We're back to using calibrated Vref values, since I had to disable the call(s)
   // to getVrefCP*(), below (see comment 2007-JAN-11).   BJW.  
#if 0
   dpin->getNvm()->setVrefCor(1.0, 0.0);  // reset vref_cor_values
   dpin->getNvm()->setVrefCalibrated(false);
#endif
   dpin->getNvm()->setAdcCor(1.0, 0.0);   // reset adc_cor_values
   dpin->getNvm()->setAdcCalibrated(false);
   dpin->reloadCalValuesLocalCopies();                        // ...

   adcDisconnect();   // ADC disconnect all

   id_inc += inc_gain;
   ret = keCMD_REPEAT_MEASUREMENT;
   while(ret == keCMD_REPEAT_MEASUREMENT)
   {
	   // measure v_CP1 voltage
	   dpin->setVRefVolt(CP1);
	   adcToVref(true);     // connect VRef to Adc
	   v_CP1 = measAdc(true);

	   diff = v_CP1 - CP1;
	   //        if(diff < 0)
	   //            diff = -diff;

	   // All max diff tests should use the same id in "External DC Cal" task since among all, the
	   // values of MAX_DIFFs (low/hight  limits) coincide too (0.1)
	   resCP1 = m_DCInterface->m_dlog->DLog(testID++, "ADC: calibrate", diff, -MAX_DIFF_ADC_CAL , MAX_DIFF_ADC_CAL, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT) 
		   ?   keTR_PASSED  :  keTR_FAILED; 


	   ret = m_DCInterface->ReportMsrmntResult(resCP1);
   }

   if(ret == keCMD_STOP)
   {
	   return keTR_ABORTED;
   }
   else if(ret == keCMD_MAX_FAIL)
   {
	   //       return keTR_FAILED;
	   returnValue = keTR_FAILED;
   }

   id_inc += inc_gain;
   ret = keCMD_REPEAT_MEASUREMENT;
   while(ret == keCMD_REPEAT_MEASUREMENT)
   {
	   // measure v_CP2 voltage
	   dpin->setVRefVolt(CP2);
	   TIME_DELAY_us (20);
	   v_CP2 = measAdc(true);

	   diff = v_CP2 - CP2;
	   //   =     if(diff < 0)
	   //            diff = -diff;

	   resCP2 = m_DCInterface->m_dlog->DLog(testID ++, "ADC: calibrate after some calculation", diff, -MAX_DIFF_ADC_CAL , MAX_DIFF_ADC_CAL, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT) 
		   ?   keTR_PASSED  :  keTR_FAILED; 

	   ret = m_DCInterface->ReportMsrmntResult(resCP2);
   }

   if(ret == keCMD_STOP)
   {
	   return keTR_ABORTED;
   }
   else if(ret == keCMD_MAX_FAIL)
   {
	   //       return keTR_FAILED;
	   returnValue = keTR_FAILED;
   }

   // What happened?  Did somebody re-arrange the cal points?  The 2 lines
   // below no longer work.    BJW, 2007-JAN-11
#if 0
   vref_CP1 = dpin->getNvm()->getVrefCP1() + (-0.000);//adc->addNoise();
   vref_CP2 = dpin->getNvm()->getVrefCP2() + (+0.000);//adc->addNoise();
#else
   vref_CP1 = CP1;
   vref_CP2 = CP2;
#endif
   // calculate corrections (gain_cor and offset_cor)
   // m1 = (y2-y1)/(x2-x1);
   // gain_correction = (m_goal/m1);
   m1 = (v_CP2 - v_CP1) / (vref_CP2 - vref_CP1);
   gain_cor = m_goal / m1;
   // offset_TP0 = (DAC_CP1*res+(TP0-vref_CP1)*m1 - TP0) / m1;
   // offset_correction = -offset_TP0;
   offset_TP0 = (v_CP1+(TP[0] - vref_CP1)*m1 - TP[0]) / m1;
   offset_cor = -offset_TP0;
   dpin->getNvm()->setVrefCor(vrefGainCor, vrefOffsetCor);  // restore old values
   dpin->getNvm()->setVrefCalibrated(true);
   adcDisconnect();   // ADC disconnect all
   sout << "   ADC_CAL_VALUES: gainCor=" << gain_cor << "  offsetCor=" << offset_cor << endl;
   dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_ADC, CAL/*test_mode*/,
		   GAIN/*gain_offset*/, false/*pass*/);
   dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_ADC, CAL/*test_mode*/,
		   OFFSET/*gain_offset*/, false/*pass*/);

   bool bool_gain =  m_DCInterface->m_dlog->DLog(testID++, "ADC: calibrate for gain", gain_cor, 0.8, 1.2, U_NULL, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT );
   bool bool_offset = m_DCInterface->m_dlog->DLog(testID++, "ADC: calibrate for offset", offset_cor, -VREF_AND_ADC_MAX_OFFSET, VREF_AND_ADC_MAX_OFFSET, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   if ( ! bool_gain || ! bool_offset )
   {
	   //       m_DCInterface->LogMessage(sout, (ret==0) ? keDCLOG_PASS : keDCLOG_FAIL);
	   returnValue = keTR_FAILED;   // return error
   }
   //   m_DCInterface->CheckState();


   //@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
   // QUESTION!!! Shall update_run_pass() function be given 'pass'==FALSE also if measured value
   // differs from expected value more than by MAX_DIFF_ADC_CAL
   // (i.e. resCP1 == keTR_FAILED  or  resCP2 == keTR_FAILED)
   // or only if ADC_CAL_VALUES are out of limit?
   //@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

   bool pass = (returnValue == keTR_PASSED);
   dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_ADC, CAL/*test_mode*/,
		   GAIN/*gain_offset*/, pass);
   dpin->getNvm()->update_run_pass(0/*ch*/, CAL_ITEM_ADC, CAL/*test_mode*/,
		   OFFSET/*gain_offset*/, pass);
   // store corrections
   dpin->getNvm()->setAdcCor(gain_cor, offset_cor);
   dpin->getNvm()->setAdcCalibrated(true);
   dpin->reloadCalValuesLocalCopies();

   // For ADC cal, we will automatically commit cal values in the
   // event that it passed.  We only query the user if cal failed.
   if (m_calUtil->checkCommit(pass, m_DCInterface) == true)  {
	   dpin->getNvm()->set_eeprom();
   }

   // adjust return value
   if(resCP1 == keTR_FAILED  ||  resCP2 == keTR_FAILED)
	   returnValue = keTR_FAILED;

   // check if STOP command received from the User during the time after last call
   // to ReportMsrmntResult()
   return (keCMD_STOP == m_DCInterface->CheckState()  ?  keTR_ABORTED   :  returnValue);
}

//---------------------------------------------------------------------------
//##ModelId=4011B7ED00DC
int CSCDCAdcCal::verify(const TVerify verify, int& testID)
{
	double v_TP[CSCDCAdcCal::MAX_TP];
	double adcGainCor, adcOffsetCor;
	static double errors[CSCDCAdcCal::MAX_TP];
	//static int errResult[CSCDCAdcCal::MAX_TP];

	teTaskResult b;
	int i, ret(keCMD_CONTINUE), retValue = keTR_PASSED;
	double dMeasurLimit = 0;

	switch (verify) {
		case PRE_CAL:
			dMeasurLimit = MAX_DIFF_ADC_CAL;
			m_calUtil->set_test_mode(CAL);
			break;
		case POST_CAL:
		default:
			dMeasurLimit = MAX_DIFF_ADC_VERIF;
			m_calUtil->set_test_mode(VER);
			break;
	}
//	m_DCInterface->m_dlog->DLogTestMessage(1, "ADC: verify...");
	if (previewOnly())
		return keTR_PASSED;

	double vrefGainCor = dpin->getNvm()->getVrefGainCor();       // save old vref_cor_values
	double vrefOffsetCor = dpin->getNvm()->getVrefOffsetCor();
	if (verify == PRE_CAL) {
		dpin->getNvm()->setVrefCor(1.0, 0.0);  // reset calibration values
		dpin->getNvm()->setVrefCalibrated(false);
		adcGainCor = dpin->getNvm()->getAdcGainCor();         // save old adc_cor_values
		adcOffsetCor = dpin->getNvm()->getAdcOffsetCor();
		dpin->getNvm()->setAdcCor(1.0, 0.0);  // reset calibration values
		dpin->getNvm()->setAdcCalibrated(false);
		dpin->reloadCalValuesLocalCopies();
	}


	adcDisconnect();   // ADC disconnect all 
	adcToVref(true);  // connect VRef to Adc

	bool printHeaders = true;
	for (i=0; i<(int)m_numTP; i++)  
	{
		assert (i < (int)CSCDCAdcCal::MAX_TP);
		// measure v_TPx voltage
		dpin->setVRefVolt(TP[i]);
		TIME_DELAY_us (20);
		v_TP[i] = measAdc(printHeaders);
		printHeaders = false;
		errors[i] = v_TP[i] - TP[i];

		// Call m_DCInterface->ReportMsrmntResult() for flow control support
		if(errors[i] >= 0)
		{
			b = (errors[i] < dMeasurLimit   ?   keTR_PASSED  :  keTR_FAILED);
		}
		else
		{
			b = (-errors[i] < dMeasurLimit   ?   keTR_PASSED  :  keTR_FAILED);
		}

		ret = m_DCInterface->ReportMsrmntResult(b);

		//errResult[i] = b;

		// Set adjust return value
		if(b == keTR_FAILED)
			retValue = keTR_FAILED;

		// React on m_DCInterface->ReportMsrmntResult() return value
		if(ret == keCMD_REPEAT_MEASUREMENT)
		{
			// Implement "LOOP ON RESULT"  or "Repeat measurement" features
			i--;
		}
		else if(ret == keCMD_STOP  ||  ret == keCMD_MAX_FAIL)
		{
			// Implement task stopping in case of "Abort task", "Stop on N failures", "Stop session" features
			break;
		}
	}

	adcDisconnect();

	int nMeasurements = i;  // i would be m_numTP or less if task was aborted
	// Output results for measurements made:
	for (i=0; i<nMeasurements; i++)
	{
		/*sout << setw(4) << i
			<< setw(12) << "Vexpect" << setw(12) << setprecision(5) << TP[i]
			<< setw(12) << "Vmeas" << setw(12) << setprecision(5) << v_TP[i] << endl;

		m_DCInterface->LogMessage(1,sout);
*/
		// This call should have replaced the condition in the PASS/FAIL conditional statement in the above for cycle but the repeated 
		// measurements that come from the return value of keCMD_REPEAT_MEASUREMENT of  ReportMsrmntResult() whold have 
		// resulted in output of redundant logs of the repeated measurements not included in the logs of the original test
		// Here, the return value is ignored since PASS/FAIL is being assiged in the above conditinal statement though another check
		// is performed inside Dlog.
		stringstream comment;
		comment << "ADC: verify, TP[" << i << "]";
		m_DCInterface->m_dlog->DLog(testID++, comment.str().c_str(), v_TP[i], TP[i]-dMeasurLimit, TP[i] + dMeasurLimit, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT); 
	}


	if (verify == PRE_CAL)
	{
		dpin->getNvm()->setVrefCor(vrefGainCor, vrefOffsetCor);    // restore old vref_cor_values
		dpin->getNvm()->setVrefCalibrated(true);
		dpin->reloadCalValuesLocalCopies();
		dpin->getNvm()->setAdcCor(adcGainCor, adcOffsetCor);  // restore old adc_cor_values
		dpin->getNvm()->setAdcCalibrated(true);
		dpin->reloadCalValuesLocalCopies();
	}

	// Stop the task if SMC flow control requires
	if(ret == keCMD_STOP   ||   keCMD_STOP == m_DCInterface->CheckState())
	{
		return keTR_ABORTED;
	}
	else if(ret == keCMD_MAX_FAIL)
	{
		return keTR_FAILED;
	}

	if(verify != PRE_CAL)
	{ // verify = POST_CAL
		double _min=1E99, _avg=0, _max=-1E99;
		for (unsigned int i=0; i<m_numTP; i++) {
			double v = errors[i];   
			if (v < _min)           _min = v;
			if (v > _max)           _max = v;
			_avg += v;
		}
		_avg /= m_numTP;
		dpin->getNvm()->set_ADC_statistic (_min, _avg, _max);
		dpin->getNvm()->set_errorsPerCh(0/*ch*/, CAL_ITEM_ADC, _min, _max);
	}

	// commit ADC Verify, depending on pass/fail result.
	if (m_calUtil->checkCommit(retValue == keTR_PASSED, m_DCInterface) == true)
	{
		dpin->getNvm()->set_eeprom();
	}

	// Verify should return a keTR_PASSED, keTR_FAILED  or  keTR_ABORTED result.
	// Call m_DCInterface->CheckState() to see if task was not stopped by User
	// after last call of m_DCInterface->CheckState() or m_DCInterface->ReportMsrmntResult()
	return (keCMD_STOP == m_DCInterface->CheckState()  ?  keTR_ABORTED   :  retValue);
}



int CSCDCAdcCal::measureGnd(const TVerify verify, int& testID)
{
	double Vmeas;
	double Vexpect = 0.0;
	double adcGainCor, adcOffsetCor;
	const unsigned int  numTP = 1;
	double errors[numTP];
	teTaskResult results[numTP];
	int ret(keCMD_CONTINUE), nMeasurements, i, returnValue = keTR_PASSED;

//	m_DCInterface->m_dlog->DLogTestMessage(1, "measure GND at ADC input Mux ...");
	if(previewOnly())
		return keTR_PASSED;

	double vrefGainCor = dpin->getNvm()->getVrefGainCor();       // save old vref_cor_values
	double vrefOffsetCor = dpin->getNvm()->getVrefOffsetCor();
	if(verify == PRE_CAL)
	{
		dpin->getNvm()->setVrefCor(1.0, 0.0);  // reset calibration values
		dpin->getNvm()->setVrefCalibrated(false);
		adcGainCor = dpin->getNvm()->getAdcGainCor();         // save old adc_cor_values
		adcOffsetCor = dpin->getNvm()->getAdcOffsetCor();
		dpin->getNvm()->setAdcCor(1.0, 0.0);  // reset calibration values
		dpin->getNvm()->setAdcCalibrated(false);
		dpin->reloadCalValuesLocalCopies();
	}

	if(keCMD_STOP == m_DCInterface->CheckState())
		return keTR_ABORTED;

	//adcDisconnect();   // ADC disconnect all 

	if(keCMD_STOP == m_DCInterface->CheckState())
		return keTR_ABORTED;

	adcToVref(true);  // connect VRef to Adc
	// Disconnect all
	dpin->setADCRelays(false, 0xFFFFFF);
	dpin->setADCRelays(true, dpin96::ANALOG_GND_TO_ADCIN);
	TIME_DELAY_us (20);
	if(keCMD_STOP == m_DCInterface->CheckState())
		return keTR_ABORTED;

	bool printHeaders = true;
	for (i=0; i<(int)numTP; i++)
	{
		Vmeas = measAdc(printHeaders);
		printHeaders = false;
		errors[i] = Vexpect - Vmeas;

		if(errors[i] >= 0)
			results[i] = (errors[i] < MAX_DIFF_ADC_GND ? keTR_PASSED : keTR_FAILED);
		else
			results[i] = (-errors[i] < MAX_DIFF_ADC_GND ? keTR_PASSED : keTR_FAILED);

		if(results[i] == keTR_FAILED)
		{
			returnValue = keTR_FAILED;
		}

		ret = m_DCInterface->ReportMsrmntResult(results[i]);
		if(ret == keCMD_REPEAT_MEASUREMENT)
			i--;
		else if(ret == keCMD_STOP  ||  ret == keCMD_MAX_FAIL)
			break;
	}

	adcDisconnect();

	nMeasurements = i;

	for (i=0; i<nMeasurements; i++)
	{
//		sout << setw(4) << i
////			<< setw(12) << "Vexpect" << setw(12) << setprecision(5) << Vexpect 
//			<< setw(12) << "Vmeas" << setw(12) << setprecision(5) << Vmeas << endl;

//		m_DCInterface->LogMessage(1,sout);

		// This call should have replaced the condition in the PASS/FAIL conditional statement in the above for cycle but the repeated 
		// measurements that come from the return value of keCMD_REPEAT_MEASUREMENT of  ReportMsrmntResult() whold have 
		// resulted in output of redundant logs of the repeated measurements.
		// Here, the return value is ignored since PASS/FAIL is being assiged in the above conditinal statement though another check
		// is performed inside Dlog.
		m_DCInterface->m_dlog->DLog(testID++, "measure GND at ADC input Mux", Vmeas, Vexpect-MAX_DIFF_ADC_GND, Vexpect + MAX_DIFF_ADC_GND, U_V, 0, DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   }
   if (verify == PRE_CAL) 
   {
      dpin->getNvm()->setVrefCor(vrefGainCor, vrefOffsetCor);    // restore old vref_cor_values
      dpin->getNvm()->setVrefCalibrated(returnValue == keTR_PASSED);
      dpin->reloadCalValuesLocalCopies();
      dpin->getNvm()->setAdcCor(adcGainCor, adcOffsetCor);  // restore old adc_cor_values
      dpin->reloadCalValuesLocalCopies();
   }
//           T h i s   p a r t   i s   n o t   n e c e s s a r y   h e r e
//   else
//   { // verify = POST_CAL
//       double _min=1E99, _avg=0, _max=-1E99;
//       for (i=0; i<(int)numTP; i++) 
//       {
//           double v = errors[i];   
//           if (v < _min)
//               _min = v;
//           if (v > _max)
//               _max = v;
//           _avg += v;
//       }
//       _avg /= numTP;
//   }

   // Return immediately keTR_ABORTED if the User had stopped the task
//   if(nMeasurements < (int)numTP
   if(ret == keCMD_STOP
       ||  keCMD_STOP == m_DCInterface->CheckState())
   {
       return keTR_ABORTED;
   }
   else if(ret == keCMD_MAX_FAIL)
   {
       return keTR_FAILED;
   }

   // ??? always commit ADC Verify, since it doesn't generate a pass/fail result.

   // measureGnd should return a pass/fail result.
   return returnValue;
}


