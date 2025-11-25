//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCLevelFV16Cal.cpp $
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
// Description: This file describe DrvLevel calibration for DPIN128 board
//             
//
// 11/08/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include <cmath>
#include "CDCLevelFV16Cal.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "DiagCommonValues.h"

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

//---------------------------------------------------------------------------
// class CDCLevelFV16Cal
//---------------------------------------------------------------------------
CSCDCLevelFV16Cal::CSCDCLevelFV16Cal(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
   selChnls = m_DCInterface->GetNumberOfSelectedChannels();
   dpin     = _dpin;
   nvm      = dpin->getNvm();
   num_ch   = CSCDCCalCommon::getNumCh();
   num_pate = num_ch / 2;
   ALL_CH   = RT_VP_ALL_CH;

   // Pasted here by   BJW, 2005-09-08.
   /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
   TCdParams  params = {21, 0, 0, 111};
   dpin->cd_setParams(params);
   dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
   dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

   numPEGrpCh = dpin->getNumPEGrpCh();
   m_calUtil = new CSCDCCalUtil();
   //setExecuted(false);
   m_calUtil->setPass(true);
   m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);    // BJW, 2005-09-22
   f_calibrated = false;
   m_calUtil->set_name("DCLevelFV16Cal");
   m_calUtil->set_desc("Do PPMU FV16 cal.");
   m_calUtil->initPPmuBankRelays(dpin);
   try {
       DAC_CP1  = new double [num_ch];
       DAC_CP2  = new double [num_ch];
       m1       = new double [num_ch];
       m2       = new double [num_ch];
       m3       = new double [num_ch];
       gain     = new csc::UINT16 [num_ch];
       offset   = new csc::UINT16 [num_ch];
       all_pass = new bool [num_ch];
       _min     = new double [num_ch];
       _max     = new double [num_ch];
       FOR_EACH_CH  { all_pass[ch] = true; _min[ch] = 1e6; _max[ch] = -1e6; }
   } 
   catch (...)
   {
   }
}

//---------------------------------------------------------------------------
CSCDCLevelFV16Cal::~CSCDCLevelFV16Cal()
{
    delete [] DAC_CP1;
    delete [] DAC_CP2;
    delete [] m1;
    delete [] m2;
    delete [] m3;
    delete [] gain;
    delete [] offset;
    delete [] all_pass;
    delete [] _min;
    delete [] _max;

    delete m_calUtil;
}

// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCLevelFV16Cal::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}

//---------------------------------------------------------------------------
bool CSCDCLevelFV16Cal::Run()
{
static Level_Type DCDrvLevels[] = { Level_V_VForce };
bool overallResult = true;      // pass
const unsigned num_levels = sizeof(DCDrvLevels)/sizeof(DCDrvLevels[0]);
int      hdrflag   = 0;
//check channels
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;
            
      m_DCInterface->m_dlog->DLogTestMessage(1, msg.c_str());
      overallResult = false;
   }
  else

    try        
    {

    if (previewOnly())    return overallResult;

    m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
    dpin->setCalBusFS(ALL_CH, false);       // disconnect all ch from calBus
    dpin->setCalResRelays(false, 0xFF);     // disconnect all res from calBus
    adcToCalBusSHigh(true);                 // connect ADC to CalBus SH  
    sout << dec;
    
    VR = VRangeSelect_VR2;
    for (unsigned int j = 0; j < num_levels; j++) {
        volt_type = DCDrvLevels[j];
        m_calUtil->set_details("FV16");
        dpin->doLevelTypeSetup(volt_type);
        TDCLvlParam *p = &DCLvlParam[volt_type][VR];
        CP1 = p->CP1; CP2 = p->CP2;
        TP0 = p->TP0; TP1 = p->TP1; TP2 = p->TP2;
        if (volt_type == Level_V_VForce) {
            dpin->setPPmuIForceAllChnls( 2.0e-3/*2mA range*/, +0.0e-3/* I=0mA */);
        }
//******************************************
      //set_test_mode(DIAG);
      if (m_calUtil->runPretest(m_DCInterface)){
          FOR_EACH_SEL_CH {
             // just update run_pass status (for now)
             nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16), 
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, true/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, true/*pass*/);

			 if(m_DCInterface->CheckState() == keCMD_STOP)
				throw keTR_ABORTED;

        //m_DCInterface->SetChannelResult(keTR_PASSED, ch);

          }
          // nvm->set_eeprom();  Checkers should not change EEPROM KRB 6-29-2011
      }
/*****************************************/
        //set_test_mode(CAL);
        if (m_calUtil->get_test_mode() == CAL) {
            if (calibrate(volt_type) == false)  {
               overallResult = false;
            }
            f_calibrated = true;
        }
/*****************************************/
        //set_test_mode(VER);
        if (m_calUtil->get_test_mode() == VER) {
            if (verify( volt_type, f_calibrated == true, hdrflag ) == false )  {
               overallResult = false;
            }
	   hdrflag = 1;
        }
/*****************************************/
    }
    }
    catch(teTaskResult taskResul)
    {
    	overallResult = false;
		string str ( DiagSupportLib::GetExternalName() );
    	str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
    }

	adcDisconnect();
	dpin->setCalBusFS(ALL_CH, false);       
	dpin->setCalResRelays(false, 0xFF);     
	m_calUtil->setPPmuBankRelays(false, 0xFF);   
        m_calUtil->enableDrivers(dpin);   

	for (unsigned int j = 0; j < num_levels; j++) {
	    if ( Level_V_IForce == DCDrvLevels[j] ) {
		dpin->setPPmuIForceAllChnls( VR_range[VR], 0.0);
	    } else {
       dpin->setVolt(RT_VP_ALL_CH, DCDrvLevels[j], VR_range[VR], 0.0);
	}
	}

    if (m_calUtil->checkCommit(overallResult, m_DCInterface) == true)  {
       nvm->set_eeprom();
    }

    // In DIAG mode print this unique Dlog for not to show 'unrun' in summary
    if (m_calUtil->get_test_mode() == DIAG)
    {
        m_DCInterface->m_dlog->DLog(0, "", 0, 0,  0, U_INT, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);
    }

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCLevelFV16Cal::calibrate(Level_Type volt_type)
{
int cor;
double _cor;
bool overallResult = true;      // pass
const int inc_gain = 10;

	for(;;)
	{
        overallResult = true;

            FOR_EACH_SEL_CH {
                nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16),
                                     CAL/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
                nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16),
                                     CAL/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);

                all_pass[ch] = true;

            }
            

            // Instruct the services functions NOT to apply cal values when
            // changing range.  Cal software does not want the cal DAC's
            // changing during calibration.
            dpin->getpPate()->setApplyCalWithRangeChange(false);

            
             nvm->setLevelFV16Calibrated(false);
            m_calUtil->setPass(false);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, false);
            
            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
            // meas & calc gain
            dpin->setGain(ALL_CH, volt_type, 0x3FFF);
            MeasGain(m1);
            dpin->setGain(ALL_CH, volt_type, 0xBFFF);
            MeasGain(m2);
            FOR_EACH_SEL_CH {
                _cor = ((1 - m1[ch]) / (m2[ch] - m1[ch]));
	        _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
                cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                csc::UINT16 gain_cor = 0x3FFF +
                   m_calUtil->check_correction_value(inc_gain, "gain correction, PPMU FV16", volt_type, ch, cor, m_DCInterface);
                dpin->setGain(ch, volt_type, gain_cor);            // apply gain cor !!!
//                dpin->storeLevelGainCor (ch, volt_type, gain_cor, pate::VRangeSelect_VR1);   // store gain cor 
                nvm->setLevelFV16GainCor (ch, gain_cor);   // store gain cor 
//                if (ch<5) {cout << "ch# " << ch << "   gain_cor (m1=" << m1[ch] << ",m2=" << m2[ch] << ") = " << gain_cor << endl;}
            }
			
            // characterize the above applied gain_cor...
            MeasGain(m3);
            // ...and recalculate gain_cor modifying the m_goal from 1.0 to 1/m3
            FOR_EACH_SEL_CH {
                _cor = ((1.0/m3[ch] - m1[ch]) / (m2[ch] - m1[ch]));
	        _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
                cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                csc::UINT16 gain_cor = 0x3FFF +
                   m_calUtil->check_correction_value(inc_gain + 1, "recalculated gain correction, PPMU FV16", volt_type, ch, cor, m_DCInterface);
                dpin->setGain(ch, volt_type, gain_cor);            // apply gain cor !!!
//                dpin->storeLevelGainCor (ch, volt_type, gain_cor, pate::VRangeSelect_VR1);   // store gain cor 
                nvm->setLevelFV16GainCor (ch, gain_cor);   // store gain cor 
//                if (ch<5) {cout << "ch# " << ch << "  gain_cor (m3=" << m3[ch] << ") = " << gain_cor << endl;}
                m_calUtil->setDUT_GND(ch, 0.0);  // the real gnd_offset per channel
                bool result = gain_cor != 0 && gain_cor != 0xFFFF && (m_calUtil->getPass(ch) == true);

                if (result == false)  {
                   overallResult = false;      // fail
                }
                nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16),
                                     CAL/*test_mode*/, GAIN/*gain_offset*/, 
                                     result/*pass*/);
               all_pass[ch] = result;
            }
			
            // characterize the above applied gain_cor
//            MeasGain(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  m3=" << m3[ch] << endl;}
//            }
            
            // meas & calc offset
            dpin->setOffset(ALL_CH, volt_type, 0x3FFF);
            MeasOffset(DAC_CP1);
            dpin->setOffset(ALL_CH, volt_type, 0xBFFF);
            MeasOffset(DAC_CP2);
    
//            cout << "ofs = (-GND_OFS-m_calUtil->getDUT_GND(ch)-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch])" << endl;
            FOR_EACH_SEL_CH {
		if ( dpin->getFeature()->getisDD109632Dash10() ){
		    //GND_OFS for DD1093-10 and newer is 0
		    _cor= (-m_calUtil->getDUT_GND(ch)-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);  
		}else{
                _cor= (-GND_OFS-m_calUtil->getDUT_GND(ch)-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
		}
	         _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
                cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                csc::UINT16 offset_cor = 0x3FFF +
                   m_calUtil->check_correction_value(inc_gain + 2, "offset correction, PPMU FV16", volt_type, ch, cor, m_DCInterface);
                dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
//                dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
                nvm->setLevelFV16OffsetCor (ch, offset_cor);   // store offset cor 
//                if (ch<5) {cout << "ch# " << ch << "  offset_cor (m3=" << m3[ch] << ") = " << offset_cor << endl;}
            }
			
            // characterize the above applied offset_cor...
            MeasOffset(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }
//            cout << "ofs = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch])" << endl;
            // ...and recalculate offset_cor modifying the offset_goal from 0 to -m3
            FOR_EACH_SEL_CH {
                _cor = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
	        _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
                cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                csc::UINT16 offset_cor = 0x3FFF +
                   m_calUtil->check_correction_value(inc_gain + 3, "recalculated offset correction, PPMU FV16", volt_type, ch, cor, m_DCInterface);
                dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
//                dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
                nvm->setLevelFV16OffsetCor (ch, offset_cor);   // store offset cor 
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
                bool result = offset_cor != 0 && offset_cor != 0xFFFF && (m_calUtil->getPass(ch) == true);

                if (result == false)  {
                   overallResult = false;      // fail
                }
                nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16),
                                     CAL/*test_mode*/, OFFSET/*gain_offset*/, 
                                     result/*pass*/);
                
                all_pass[ch] &= result;                    
                //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
            }
			
            // characterize the above applied offset_cor...
//            MeasOffset(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }



            nvm->setLevelFV16Calibrated(true);
            dpin->getpPate()->setApplyCalWithRangeChange(true);

            //setExecuted(true);
        
            if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
                (m_calUtil->getPass() == false))  {
               overallResult = false;      // fail
            }

            int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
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
bool CSCDCLevelFV16Cal::verify(Level_Type volt_type, bool apply_offs_cor, int hdrflag)
{
int cor;
double _cor;
bool overallResult = true;      // pass
int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
string   regName;
STI_UNITS unit = U_V;
string   buf1;
char     buf2[20];
string   buf3;
string   brdType;
string   btype;
char     slot[5];
double guardBandHigh = 100.0;
double guardBandLow  = 100.0;
const int inc_gain = 10;

    for(;;)
    {
        overallResult = true;   // pass
           // sout << "VERIFY: check calibration for FV16" << endl;
            //m_DCInterface->LogMessage(1,sout);

            FOR_EACH_SEL_CH {
               nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16), 
                                    VER/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16), 
                                    VER/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);
               _min[ch] =  1.0E+99;
               _max[ch] = -1.0E+99;
               all_pass[ch] = true;
            }
            m_calUtil->setPass(false);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, false);

            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
            dpin->applyLevelFV16Cal();

            double Points[] = { TP1, TP2, TP0 };
            double error, stdev_, s1[sizeof( Points )/sizeof( Points[0] )], s2[sizeof( Points )/sizeof( Points[0] )];
            double  e_avg, _min_[sizeof( Points )/sizeof( Points[0] )], _max_[sizeof( Points )/sizeof( Points[0] )];
            double point, mm, __min = +1e6, __max = -1e6, __avg = 0.0;
	    double actual;
            for (unsigned int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {
                point = Points[p];
		if ( Level_V_IForce == volt_type ) {
		    dpin->setPPmuIForceAllChnls( VR_range[VR], point);
		} else {
                dpin->setVolt(ALL_CH, volt_type, VR_range[VR], point);
		}
                REAL_TIME_SET_VOLT();  // wait 300us
                _min_[p] = 1e6; _max_[p] = -1e6; e_avg = 0; s1[p] = 0.0; s2[p] = 0.0;
                FOR_EACH_SEL_CH {
                   if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                       int a = 1<<(ch/numPEGrpCh);
                       m_calUtil->setPPmuBankRelays(true, a);
                       m_calUtil->setPPmuBankRelays(false, a>>1);
                       REAL_TIME_SET_VOLT();  // wait 300us
                       TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
                   }
                   dpin->setCalBusFS(ch, true);
                   REAL_TIME_SET_VOLT();  // wait 300us
		   actual = adcMeasVolt();
		   error = actual - point;
//                   cout << "ch#" << setw(2) << ch << "  error = " << error << endl;
                   dpin->setCalBusFS(ch, false);
		   if ( dpin->getFeature()->getisDD109632Dash10() ){
		       //GND_OFS for DD1093-10 and newer is 0
		       mm = error;
		   }else{
                   mm = error - GND_OFS;
		   }
                   s1[p] += mm;
                   if (_min[ch] > mm)   _min[ch] = mm;
                   if (_max[ch] < mm)   _max[ch] = mm;
                   if (_min_[p] > mm)      _min_[p] = mm;
                   if (_max_[p] < mm)      _max_[p] = mm;
   //                cout << "ch#" << setw(2) << ch << "  m1= " << m1[ch] << endl;
                   s2[p] += (mm*mm);
                   TLimits limits; 
                   nvm->get_limits((TCalItem)(CAL_ITEM_Level_V_VForce16), limits);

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
                   regName = /*buf1 + buf2 + */"  Check calibration for FV16";

		   unsigned gbflag = 0;
                result = CSCDCCalUtil::compareVerData2( p * inc_gain,
							  ch,
							  regName,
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

                   if (result == 1 )  {
                      overallResult = false;   // fail
                   };
                   all_pass[ch] &= ( !result );

                }
		
		if(m_DCInterface->CheckState() == keCMD_STOP)
		  throw keTR_ABORTED;
		 // m_DCInterface->LogMessage(1,sout);

            } // for (int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) { // }

	    for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {
		e_avg = stdev_ = 0.0;
                e_avg = s1[q] / num_ch;
                stdev_ = sqrt((num_ch*s2[q]-s1[q]*s1[q])/num_ch/(num_ch-1));
                m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
		/*sout << "FV16 SUMMARY: (point=" << point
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
                   _cor = (-median-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
                   cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                   csc::UINT16 offset_cor = 0x3FFF +
                      m_calUtil->check_correction_value(0, 0, volt_type, ch, cor, m_DCInterface);
                   dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
                   nvm->setLevelFV16OffsetCor (ch, offset_cor);
               }
               nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16), 
                     VER/*test_mode*/, GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16), 
                     VER/*test_mode*/, OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);
               nvm->set_errorsPerCh(ch, (TCalItem)(CAL_ITEM_Level_V_VForce16), 
                                    _min[ch], _max[ch]);
               //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
            }
            __avg = __avg / (sizeof(Points)/sizeof(Points[0]));
            if (apply_offs_cor) {
               /*sout 
                    << "FV16: Apply errors' median offset_correction....DONE" << endl;
                    m_DCInterface->LogMessage(1,sout);*/
               median = e_avg / num_ch;
               __avg -= median;
            }
            
	 /*    sout << "FV16 SUMMARY: (min..max)= (" << setprecision(1) << __min 
                << ", " << setprecision(1) << __max
		 << ") range=" << setprecision(1) << __max - __min << endl;
            //setExecuted(true);*/
            if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
                (m_calUtil->getPass() == false))  {
               overallResult = false;      // fail
            }
          //  sout << "...EXECUTED...: " << (overallResult ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
            //m_DCInterface->LogMessage(1,sout);
			//m_DCInterface->m_dlog->DLog(100, "...EXECUTED...", overallResult, 1, 1,U_NULL, "", DiagSupportLib::GetSlotNumber(), -1);

            nvm->set_lvl_FV16_statistic(__min, __avg, __max);

            int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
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
void CSCDCLevelFV16Cal::MeasGain(double *m)
{
         // set all channels to CP1 voltage
         if ( Level_V_IForce == volt_type ) {
	     dpin->setPPmuIForceAllChnls ( VR_range[VR], CP1);
	 } else {
         dpin->setVolt(ALL_CH, volt_type, VR_range[VR], CP1);
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage (DAC_CP1[ch]) on all channels by ADC
         FOR_EACH_SEL_CH {
            if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                int a = 1<<(ch/numPEGrpCh);
                m_calUtil->setPPmuBankRelays(true, a);
                m_calUtil->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_VOLT();  // wait 300us
            DAC_CP1[ch] = adcMeasVolt();
            dpin->setCalBusFS(ch, false);
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
         // set all channels to CP2 voltage
         if ( Level_V_IForce == volt_type ) {
	     dpin->setPPmuIForceAllChnls ( VR_range[VR], CP2);
	 } else {
         dpin->setVolt(ALL_CH, volt_type, VR_range[VR], CP2);
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage (DAC_CP2[ch]) on all channels by ADC
         FOR_EACH_SEL_CH {
             if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                int a = 1<<(ch/numPEGrpCh);
                m_calUtil->setPPmuBankRelays(true, a);
                m_calUtil->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_VOLT();  // wait 300us
            DAC_CP2[ch] = adcMeasVolt();
            dpin->setCalBusFS(ch, false);
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus

		 if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;

   try {
      FOR_EACH_SEL_CH {
         m[ch] = (DAC_CP2[ch] - DAC_CP1[ch]) / (CP2 - CP1);
//         cout << "MasGain: ch# " << setw(2) << ch << "  DAC_CP1[ch] = " << DAC_CP1[ch]
//                  << "  DAC_CP2[ch] = " << DAC_CP2[ch] << "  m=" << m[ch] << endl;
      }
   } catch(...) {
      char ss[100];
      sprintf(ss, ">>>ERROR#1: CDCLeveFV16Cal, ch=%d", ch);
      sout << ss << endl;
      m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
      //AddLine(ss);
   }
}

//---------------------------------------------------------------------------
void CSCDCLevelFV16Cal::MeasOffset(double *DAC_CP)
{
         // set all channels to voltage = TP0
         if ( Level_V_IForce == volt_type ) {
	     dpin->setPPmuIForceAllChnls ( VR_range[VR], TP0);
	 } else {
         dpin->setVolt(ALL_CH, volt_type, VR_range[VR], TP0);
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage (DAC_CP1[ch]) on all channels by ADC
         FOR_EACH_SEL_CH {
             if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                int a = 1<<(ch/numPEGrpCh);
                m_calUtil->setPPmuBankRelays(true, a);
                m_calUtil->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_VOLT();  // wait 300us
            DAC_CP[ch] = adcMeasVolt() - TP0;
            dpin->setCalBusFS(ch, false);
//            cout << "MeasOffset: ch# " << setw(2) << ch << "  offset = " << DAC_CP[ch] << endl;
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus

		 if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;
}



