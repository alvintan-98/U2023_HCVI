//---------------------------------------------------------------------------
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMV.cpp $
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
// Description: This file describes PpmuMV calibration for DPIN128 board
// VIH (not FV) level is used as REFERENCE because it is the best calibrated one
//             
//
// 01/06/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>
#include "CDCPpmuCalMV.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"

#include "DiagCommonValues.h"
#include "PhxUtils.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
//</SPR_128261>


using namespace std;
using namespace pate;

const int inc_gap = 10;

// This cal is designed to use as reference FV /default/ or VIH
// Use the following line to choose which reference to utilize
#if 0
#   define USE_REF_FV
#else
#   define USE_REF_VIH
#endif

#define OFFSET_COR_MAX  0.05 /* 50 mV */


//---------------------------------------------------------------------------
// class CSCDCPpmuCalMV
//---------------------------------------------------------------------------
CSCDCPpmuCalMV::CSCDCPpmuCalMV(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
   try {
        selChnls = m_DCInterface->GetNumberOfSelectedChannels();
       dpin         = _dpin;
       nvm          = dpin->getNvm();

      /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
      TCdParams  params = {21, 0, 0, 111};
      dpin->cd_setParams(params);
      dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62
      dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

       num_ch       = CSCDCCalCommon::getNumCh();
       ALL_CH       = RT_VP_ALL_CH;
       numPEGrpCh   = dpin->getNumPEGrpCh();
       m_calUtil    = new CSCDCCalUtil();
       m_calUtil->set_name("DCPpmuCalMV");
       m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);    // BJW, 2005-09-22
#ifdef USE_REF_VIH
       volt_type = Level_VIH;
       m_calUtil->set_desc("Do PPMU MV diag/cal/ver (REF=VIH).");
#endif
#ifdef USE_REF_FV
       volt_type = Level_V_VForce;
       m_calUtil->set_desc("Do PPMU MV diag/cal/ver (REF=FV).");
#endif
       m_calUtil->initPPmuBankRelays(dpin);
       VR           = VRangeSelect_VR1;
       f_calibrated = false;
       DAC_CP1      = new double [num_ch];
       DAC_CP2      = new double [num_ch];
       m1           = new double [num_ch];
       m2           = new double [num_ch];
       gainMV       = new double [num_ch];
       offsetMV     = new double [num_ch];
       all_pass     = new bool [num_ch];
       _min         = new double [num_ch];
       _max         = new double [num_ch];
       FOR_EACH_CH  { all_pass[ch] = true; _min[ch] = 1e6; _max[ch] = -1e6; }
       TDCLvlParam *p = &DCLvlParam[volt_type][VR];
       CP1 = p->CP1; CP2 = p->CP2; TP0 = p->TP0; TP1 = p->TP1; TP2 = p->TP2;
   } 
   catch (...)
   {
   }
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EF0156
CSCDCPpmuCalMV::~CSCDCPpmuCalMV()
{
    delete [] DAC_CP1;
    delete [] DAC_CP2;
    delete [] m1;
    delete [] m2;
    delete [] gainMV;
    delete [] offsetMV;
    delete [] all_pass;
    delete [] _min;
    delete [] _max;

    delete m_calUtil;
}


// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCPpmuCalMV::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EF0160
void CSCDCPpmuCalMV::CalcGainOffsetCorrections()
{
const double m_goal = 1.0;
double m1 ;
double CP2_CP1 = CP2 - CP1, TP0_CP1 = TP0 - CP1;
   if (CP2 == CP1)   return;  // ignore 'not used' currect ranges
   
   try {
      FOR_EACH_SEL_CH {
         // m1 = (y2-y1)/(x2-x1);
         // gain_correction = m_goal/m1;
         m1 = (DAC_CP2[ch] - DAC_CP1[ch]) / (CP2_CP1);
         gainMV[ch] = m_goal/m1;
         // offset_TP0 = (DAC_CP1*res+(TP0-CP1)*m1 - TP0);
         // offset_correction = (offset_TP0+range*5.4%)/((2*range*5.4%)/2^16);
         offsetMV[ch] = -( (DAC_CP1[ch]+(TP0_CP1)*m1 - TP0) / m1 );
/*
         if (ch<3) {
             cout << "ch#" << ch << "  DAC_CP1=" << DAC_CP1[ch] << "  DAC_CP2=" << DAC_CP2[ch] 
                  << "  gain_cor = " << gainMV[ch] << "  offset_cor = " << offsetMV[ch] << endl;
         }
*/
		 bool gain_pass =  m_DCInterface->m_dlog->DLog(0, "GainMV Correction", gainMV[ch], GAIN_COR_MIN,  GAIN_COR_MAX, U_NULL, 0, DiagSupportLib::GetSlotNumber(), ch);   
         nvm->update_run_pass(ch, CAL_ITEM_Level_MV, CAL/*test_mode*/, 
                              GAIN/*gain_offset*/, gain_pass/*pass*/);
         if (!gain_pass) {
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
         }
         bool offset_pass =  m_DCInterface->m_dlog->DLog(inc_gap, "OffsetMV Correction", offsetMV[ch], -OFFSET_COR_MAX,  OFFSET_COR_MAX, U_V, 0, DiagSupportLib::GetSlotNumber(), ch);   
         nvm->update_run_pass(ch, CAL_ITEM_Level_MV, CAL/*test_mode*/, 
                              OFFSET/*gain_offset*/, offset_pass/*pass*/);
         if (!offset_pass) {
             m_calUtil->setPass(false);
             m_calUtil->setPass(ch, false);
         }

         if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
      }
   }
   catch(teTaskResult taskResult)
   {
	   throw keTR_ABORTED;
   }
   catch(...)
   {
      char ss[100];
      sprintf(ss, ">>>ERROR: CDCPpmuCalMV, ch=%d", ch);
      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), ss);
   }
}
//---------------------------------------------------------------------------
bool CSCDCPpmuCalMV::Run()
{
    bool overallResult = true;    // pass
    
        
    /*sout << "S" << dpin->getSlot() << " ";
    sout << "DCPpmuCalMV: PPMU MV cal(VIH(or FV) & ADC)..." << endl;
    m_DCInterface->LogMessage(1,sout);*/
    if (previewOnly())    return overallResult;

    m_calUtil->set_details("PPMU MV");

   //check channels
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;
            
      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), msg.c_str());
      overallResult = false;
   }
  else
	try
	{
    
//******************************************
		//set_test_mode(DIAG);
		if (m_calUtil->runPretest(m_DCInterface)){
			FOR_EACH_SEL_CH {
				// just update run_pass status (for now)
				nvm->update_run_pass(ch, CAL_ITEM_Level_MV, DIAG/*test_mode*/, 
									 GAIN/*gain_offset*/, true/*pass*/);
				nvm->update_run_pass(ch, CAL_ITEM_Level_MV, DIAG/*test_mode*/,
									 OFFSET/*gain_offset*/, true/*pass*/);

        //m_DCInterface->SetChannelResult(keTR_PASSED, ch);
        
                if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
			}
		}
/*****************************************/
		//set_test_mode(CAL);
		if (m_calUtil->get_test_mode() == CAL) {
			if (calibrate() == false)  {
				overallResult = false;
			}
			f_calibrated = true;
		}
/*****************************************/
		//set_test_mode(VER);
		if (m_calUtil->get_test_mode() == VER) {
			if (verify(f_calibrated == true) == false)  {
				overallResult = false;
			}
		}
/*****************************************/
	}
	catch(teTaskResult taskResult)
	{
		string str ( DiagSupportLib::GetExternalName() );
		str += " : Aborted by User\n";
		m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
	
		return false;
	}

   if (m_calUtil->checkCommit(overallResult, m_DCInterface) == true)  {
      nvm->set_eeprom();
   }
 
   m_calUtil->enableDrivers(dpin);

   // In DIAG mode print this unique Dlog for not to show 'unrun' in summary
   if (m_calUtil->get_test_mode() == DIAG)
   {
        m_DCInterface->m_dlog->DLog(0, "", 0, 0,  0, U_INT, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   }

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMV::calibrate()
{
	bool overallResult;

	for(;;)
	{
		overallResult = true;    // pass

		FOR_EACH_SEL_CH {
			nvm->update_run_pass(ch, CAL_ITEM_Level_MV, CAL/*test_mode*/, 
								 GAIN/*gain_offset*/, false/*pass*/);
			nvm->update_run_pass(ch, CAL_ITEM_Level_MV, CAL/*test_mode*/, 
								 OFFSET/*gain_offset*/, false/*pass*/);

            if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}

		//setExecuted(false);
		m_calUtil->setPass(true);
		m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
		adcDisconnect();
		dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
		m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch to calBus
		FOR_EACH_SEL_CH {
			dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
			dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus

            if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}
		adcToMon(true);                          // connect ADC to CalBusMon

		dpin->doLevelTypeSetup(Level_VOL_PPMU);
		dpin->doLevelTypeSetup(volt_type);
#ifdef USE_REF_FV
		dpin->setPPmuIForceAllChnls( 2.0e-3/*2mA range*/, +0.0e-3/* I=0mA */);
#endif
		char ss[100];
		sprintf(ss, "Calibrate PPMU MV... (using ADC (REF=%s))",
				::Levels[volt_type].name);
				//m_DCInterface->m_dlog->DLogTestMessage(1, ss );
    
		// set all channels to CP1 voltage
		if ( Level_V_IForce == volt_type ) {
		    dpin->setPPmuIForceAllChnls( VR_range[VR], CP1);
		} else {
		    dpin->setVolt(ALL_CH, volt_type, VR_range[VR], CP1);
		}
		PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 3000);

		// measure voltage (DAC_CP1[ch]) on all channels by ADC
		FOR_EACH_SEL_CH {
			if(m_calUtil->PpmuBankRelayClosed(ch) == false) {
				int a = 1<<(ch/numPEGrpCh);
				m_calUtil->setPPmuBankRelays(true, a);
				m_calUtil->setPPmuBankRelays(false, a>>1);
				PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 10000);
			}
			dpin->setCalBusMon(ch, true);
			PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);

			DAC_CP1[ch] = adcMeasVolt();
			dpin->setCalBusMon(ch, false);

            if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}
		// set all channels to CP2 voltage
		if ( Level_V_IForce == volt_type ) {
		    dpin->setPPmuIForceAllChnls( VR_range[VR], CP2);
		} else {
		    dpin->setVolt(ALL_CH, volt_type, VR_range[VR], CP2);
		}
		PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 3000);

		// measure voltage (DAC_CP2[ch]) on all channels by ADC
		FOR_EACH_SEL_CH {
			if(m_calUtil->PpmuBankRelayClosed(ch) == false) {
				int a = 1<<(ch/numPEGrpCh);
				m_calUtil->setPPmuBankRelays(true, a);
				m_calUtil->setPPmuBankRelays(false, a>>1);
				PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 20000);
			}
			dpin->setCalBusMon(ch, true);
			PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 100);

			DAC_CP2[ch] = adcMeasVolt();
			dpin->setCalBusMon(ch, false);

            if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}
    
		// calculate and store gain & offset correction values
		CalcGainOffsetCorrections();
		if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
			(m_calUtil->getPass() == false))  {
			overallResult = false;    // fail
		}
		FOR_EACH_SEL_CH {
			dpin->storePpmuMVGainCor (ch, gainMV[ch]);
			dpin->storePpmuMVOffsetCor (ch, offsetMV[ch]);

			if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}
		nvm->setPpmuMVCalibrated(true);
		dpin->reloadCalValuesLocalCopies();
		adcDisconnect();
		//setExecuted(true);
		

		if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
			(m_calUtil->getPass() == false))  {
			overallResult = false;
		}
    
     FOR_EACH_SEL_CH{               
               //m_DCInterface->SetChannelResult(m_calUtil->getPass(ch)?keTR_PASSED:keTR_FAILED, ch);
     }

			
#if 1
        int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
            m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
            continue;
        }
        else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
			throw keTR_ABORTED;
        }
		else
			break;
#else
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
			///<SPR_128061> In the original source (see above) "throw" statement is used
			return keTR_ABORTED;
			///</SPR_128061>
		}
#endif		
	}//for(;;)
	
   m_calUtil->enableDrivers(dpin);   
   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCPpmuCalMV::verify(bool apply_offs_cor)
{
	bool overallResult;
	int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
        string   regName;
        STI_UNITS unit = U_V;
        string   buf1;
        char     buf2[20];
        string   buf3;
        string   brdType;
        string   btype;
        int      hdrflag   = 0;
        char     slot[5];
       double guardBandHigh = 100.0;
       double guardBandLow  = 100.0;

       for(;;)
	{
		overallResult = true;    // pass

		FOR_EACH_SEL_CH {
			nvm->update_run_pass(ch, CAL_ITEM_Level_MV, VER/*test_mode*/, 
								 GAIN/*gain_offset*/, false/*pass*/);
			nvm->update_run_pass(ch, CAL_ITEM_Level_MV, VER/*test_mode*/, 
								 OFFSET/*gain_offset*/, false/*pass*/);
			_min[ch] =  1.0E+99;
			_max[ch] = -1.0E+99;
			all_pass[ch] = true;

			if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}

		double Points[3]; Points[0] = TP1; Points[1] = TP2; Points[2] = TP0;
		double error, stdev_, s1[sizeof( Points )/sizeof( Points[0] )], s2[sizeof( Points )/sizeof( Points[0] )];
                double  _min_[sizeof( Points )/sizeof( Points[0] )], e_avg, _max_[sizeof( Points )/sizeof( Points[0] )];
		double point, mm, __min = +1e6, __max = -1e6, __avg = 0;
	        double actual;
		adcDisconnect();
		dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
		m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch to calBus
		FOR_EACH_SEL_CH {
			dpin->setCalBusFS (ch, false);      // disconnect all ch from calBus
			dpin->setCalBusMon(ch, false);      // disconnect all ch from calBus

			if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}
		adcToMon(true);                          // connect ADC to CalBusMon
    
#ifdef USE_REF_FV
		dpin->setPPmuIForceAllChnls( 2.0e-3/*2mA range*/, +0.0e-3/* I=0mA */);
#endif
		dpin->doLevelTypeSetup(Level_VOL_PPMU);
		dpin->doLevelTypeSetup(volt_type);
		char ss[100];
		sprintf(ss, "Verify PPMU MV cal... (using ADC (REF=%s))",
				::Levels[volt_type].name);
				//m_DCInterface->m_dlog->DLogTestMessage(1, ss);

		m_calUtil->setPass(true);
		m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
		for (unsigned int j = 0; j < (sizeof(Points)/sizeof(Points[0])); j++) {
			_min_[j] = 1e6; _max_[j] = -1e6; e_avg = 0;
			point = Points[j];
			// set all channels to Points[j] voltage
			if ( Level_V_IForce == volt_type ) {
			    dpin->setPPmuIForceAllChnls( VR_range[VR], point);
			} else {
			    dpin->setVolt(ALL_CH, volt_type, VR_range[VR], point);
			}
			PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 3000);

			// measure voltage (DAC_CP1[ch]) on all channels by ADC
			s1[j]=0, s2[j]=0;
			double Vmid = TP0;
			FOR_EACH_SEL_CH {
				if(m_calUtil->PpmuBankRelayClosed(ch) == false) {
					int a = 1<<(ch/numPEGrpCh);
					m_calUtil->setPPmuBankRelays(true, a);
					m_calUtil->setPPmuBankRelays(false, a>>1);
					PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 20000);

				}
				dpin->setCalBusMon(ch, true);
				PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 10);

				actual = ( (adcMeasVolt()-Vmid) * nvm->getPpmuMVGainCor(ch) +
						  nvm->getPpmuMVOffsetCor(ch) + Vmid);
				error = actual - point;
				dpin->setCalBusMon(ch, false);
				mm = error/* - GND_OFS*/;
				s1[j] += mm;
				if (_min[ch] > mm)   _min[ch] = mm;
				if (_max[ch] < mm)   _max[ch] = mm;
				if (_min_[j] > mm)      _min_[j] = mm;
				if (_max_[j] < mm)      _max_[j] = mm;
				s2[j] += (mm*mm);
				TLimits limits; 
				nvm->get_limits((TCalItem)(CAL_ITEM_Level_MV), limits);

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
                   		regName = /*buf1 + buf2 +*/ "PMU MV";

				unsigned gbflag = 0;
                   		result = CSCDCCalUtil::compareVerData2( j * inc_gap,
								       ch,
								       ss,
								       unit,
								       point,
								       actual,
								       guardBandHigh,
								       guardBandLow,
								       limits.min,
								       limits.max,
								       hdrflag,
								       gbflag,
								       m_DCInterface);

							/*if(result)
							  m_DCInterface->LogMessage(1,sout);
							else 
						      m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
			*/
                   		if (result == CSC::Diag::keCalDiagFail )  {
                      		    overallResult = false;   // fail
                   		};
                   		all_pass[ch] &= ( !result );

			} // FOR_EACH_SEL_CH

			m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
			if(m_DCInterface->CheckState() == keCMD_STOP)
		          throw keTR_ABORTED;
		} // for (int j = 0; j < (sizeof(Points)/sizeof(Points[0])); j++) { //}

           	 for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {
		     e_avg = stdev_ = 0.0;
		     e_avg = s1[q] / num_ch;
		     stdev_ = sqrt((num_ch*s2[q]-s1[q]*s1[q])/num_ch/(num_ch-1));
		    /* sout << "PPMU MV SUMMARY: (point=" << Points[q]
			  << "[V]) ERROR(min/avg/max/stdev_) = (" << setprecision(1) << _min_[q]
			  << " / " << setprecision(1) << e_avg
			  << " / " << setprecision(1) << _max_[q]
			  << " / " << setprecision(1) << stdev_ << ")" << endl;
			   m_DCInterface->LogMessage(1,sout);*/
		     __avg += e_avg;
		}

		double median = 0.0;
		e_avg = 0.0; __min = +1e6, __max = -1e6;
		FOR_EACH_SEL_CH {
			if (__min > _min[ch])   __min = _min[ch];
			if (__max < _max[ch])   __max = _max[ch];
			if (apply_offs_cor) {
				median = (_min[ch] + _max[ch]) / 2;         
#if APPLY_MEDIAN_OFFSET_CORRECTION
				_min[ch] -= median;
				_max[ch] -= median;
#endif
				e_avg += median;
				// adjust the offset_cor with the errors' median value 
				nvm->setPpmuMVOffsetCor(ch, nvm->getPpmuMVOffsetCor(ch) - median );
			}
			nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_MV), VER/*test_mode*/,
								 GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
			nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_MV), VER/*test_mode*/,
								 OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);
			nvm->set_errorsPerCh(ch, (TCalItem)(CAL_ITEM_Level_MV), 
								 _min[ch], _max[ch]);    

			if(m_DCInterface->CheckState() == keCMD_STOP)
				   throw keTR_ABORTED;
		}

    FOR_EACH_SEL_CH{
      all_pass[ch]&=m_calUtil->getPass(ch);
      //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
    }    
    
		__avg /= (sizeof(Points)/sizeof(Points[0]));
		if (apply_offs_cor) {
			/*sout << ::Levels[volt_type].name 
				<< ": Apply errors' median offset_correction....DONE" << endl;
			m_DCInterface->LogMessage(1,sout);*/
			median = e_avg / num_ch;
			__avg -= median;
		}
		nvm->set_MV_statistic(__min, __avg, __max);
		/*sout << "PPMU MV SUMMARY: (min..max)= (" << setprecision(1) << __min 
		     << ", " << setprecision(1) << __max
		     << ") range=" <<setprecision(1) << __max - __min << endl;
		     m_DCInterface->LogMessage(1,sout);
*/
		//sout << "...EXECUTED...: " << (overallResult ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
		
		//m_DCInterface->m_dlog->DLog(100, "...EXECUTED...", overallResult, 1, 1,U_NULL, "", DiagSupportLib::GetSlotNumber(), -1);
 
 		/*if(overallResult==true)  
			m_DCInterface->LogMessage(1,sout);
		else 
			m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
			*/

/*        int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
            m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
            continue;
        }
        else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
			throw keTR_ABORTED;
        }
		else
			break;
*/     int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                throw keTR_ABORTED;
            }
            else
                break;
		/*bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
			///<SPR_128061> In the original source (see above) "throw" statement is used
			return keTR_ABORTED;
			///</SPR_128061>
		}*/
	}//for(;;)

    adcDisconnect();
    m_calUtil->enableDrivers(dpin);   

   return(overallResult);

}


