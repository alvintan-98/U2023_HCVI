//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCDrvLevelCalParallel.cpp $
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
// Description: This file describe DrvLevelParallel calibration for DPIN128 board
//             
//
// 01/05/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>
#include "CDCDrvLevelCalParallel.h"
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
// class CSCDCDrvLevelCalParallel
//---------------------------------------------------------------------------
CSCDCDrvLevelCalParallel::CSCDCDrvLevelCalParallel(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
   selChnls    = m_DCInterface->GetNumberOfSelectedChannels(); 
   num_ch   = CSCDCCalCommon::getNumCh();
   nvm      = dpin->getNvm();

   /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
   uint32_t samplenum;
   if ( dpin->getFeature()->getisDD109632Dash10() ){
       samplenum = 10;
   }else{
       samplenum = 111;
   }
   TCdParams  params = {21, 0, 0, samplenum};
   dpin->cd_setParams(params);
   dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
   dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

   ALL_CH   = RT_VP_ALL_CH;
   VR       = VRangeSelect_VR1;
   BS_CMP_READ_SAMPLES   = dpin->cd_getCmpReadParams();
   BS_PDF_LO             = 0.5 - 1.0/BS_CMP_READ_SAMPLES;
   BS_PDF_HI             = 0.5 + 1.0/BS_CMP_READ_SAMPLES;
   //setExecuted(false);
   m_calUtil = new CSCDCCalUtil();
   m_calUtil->setPass(true);
   m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);    // BJW, 2005-09-22
   f_calibrated = false;
   m_calUtil->set_name("DCDrvLevelCalParallel");
   m_calUtil->set_desc("Do CLAMP levels (CLL, CLH) cal (REF=VOH, use parallel binary search).");
   
   m_calUtil->initPPmuBankRelays(dpin);
   try {
       DAC_CP1  = new double [num_ch];
       DAC_CP2  = new double [num_ch];
       m1       = new double [num_ch];
       m2       = new double [num_ch];
       m3       = new double [num_ch];
       lo       = new double [num_ch];
       hi       = new double [num_ch];
       done     = new bool   [num_ch];
       pass     = new bool   [num_ch];
       gain     = new csc::UINT16 [num_ch];
       offset   = new csc::UINT16 [num_ch];
       cmpOut   = new double [num_ch];
       _min     = new double [num_ch];
       _max     = new double [num_ch];
       all_pass = new bool [num_ch];
       FOR_EACH_CH  { all_pass[ch] = true; _min[ch] = 1e6; _max[ch] = -1e6; }
   } 
   catch (...)
   {
   }
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE0372
CSCDCDrvLevelCalParallel::~CSCDCDrvLevelCalParallel()
{
    delete [] DAC_CP1;
    delete [] DAC_CP2;
    delete [] m1;
    delete [] m2;
    delete [] m3;
    delete [] lo;
    delete [] hi;
    delete [] done;
    delete [] pass;
    delete [] gain;
    delete [] offset;
    delete [] cmpOut;
    delete [] _min;
    delete [] _max;
    delete [] all_pass;

    delete m_calUtil;
}


// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCDrvLevelCalParallel::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCalParallel::Run()
{
bool overallResult = true;    // pass
    
    if (previewOnly())    return overallResult;
    return DCDrvCal();
}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCalParallel::DCDrvCal()
{
bool overallResult = true;    // pass
static Level_Type DCDrvLevels[] = {Level_V_ClampHi, Level_V_ClampLo};
const unsigned num_levels = sizeof(DCDrvLevels)/sizeof(DCDrvLevels[0]);
int hdrflag   = 0;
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

try{

   m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
   dpin->setCalResRelays(false, 0xFF);   // disconnect all res from calBus
    
   int testID = 0;
   for (unsigned int j = 0; j < num_levels; j++) {
      m_volt_type = DCDrvLevels[j];
      m_calUtil->set_details(::Levels[m_volt_type].name);
      TDCLvlParam *p = &DCLvlParam[m_volt_type][VR];
      CP1 = p->CP1; CP2 = p->CP2;
      TP0 = p->TP0; TP1 = p->TP1; TP2 = p->TP2;
      dpin->doLevelTypeSetup(m_volt_type);
      FOR_EACH_SEL_CH dpin->setVolt(ch, Level_VOH, VR_range[VR], 3.0);
      
      if(m_DCInterface->CheckState() == keCMD_STOP)
        throw keTR_ABORTED;

//******************************************
      //set_test_mode(DIAG);
      if (m_calUtil->runPretest(m_DCInterface)){
          if (!diag(m_volt_type, testID)) {
              if (j != num_levels-1) continue;
              else      overallResult = false;
          }
      }
/*****************************************/
      //set_test_mode(CAL);
      if (m_calUtil->get_test_mode() == CAL) {
          // calibration itself
            if (_DCDrvCal(VR, m_volt_type, j) == false)  {
               overallResult = false;
            }
          f_calibrated = true;
      }
//******************************************
      //set_test_mode(VER);
      if (m_calUtil->get_test_mode() == VER) {
         if (verify( m_volt_type, f_calibrated == true/*apply_offs_cor*/, false/*f_disp*/, hdrflag ) == false ) {
            overallResult = false;
         }
      hdrflag = 1;
      }
/*****************************************/
    } // end for()

   if (m_calUtil->get_test_mode() == CAL) {
       //set_test_mode(CAL);
       nvm->setDrvLevelsCalibrated(true);
   }

    if (m_calUtil->checkCommit(overallResult, m_DCInterface) == true)  {
       nvm->set_eeprom();
    }
   }
  catch(teTaskResult taskResul)
  {
   	overallResult = false;
	string str ( DiagSupportLib::GetExternalName() );
	  str += " : Aborted by User\n";
    m_DCInterface->LogMessage(1,sout);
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
  
  return(overallResult);
}

//---------------------------------------------------------------------------
//##ModelId=415DDC510324
bool CSCDCDrvLevelCalParallel::diag(pate::Level_Type volt_type, int& testID)
{
bool overallResult = true;    // pass
bool fail, hw_fail = false;
	for(;;)
	{
    overallResult = true;
		hw_fail = false;

          // pretest
          string comment = string("check hardware for ") + string(::Levels[volt_type].name) + string( " calibration..."); 
          FOR_EACH_SEL_CH {
             // update 'diag' run_pass status
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);
          }

          FOR_EACH_SEL_CH pass[ch] = true; 
          FOR_EACH_SEL_CH w_setVolt(ch, volt_type, VR_range[VR], 1.0);

          if(m_DCInterface->CheckState() == keCMD_STOP)
              throw keTR_ABORTED;

          REAL_TIME_SET_VOLT();  // wait 300us
          dpin->getCmpOuts(cmpOut, Level_VOH); // get cmp_out for all ch
//      cout << endl; for (i=0;i<num_ch;i++) cout << dec << (int)(cmpOut[i]+.5);
          fail = false; 
          FOR_EACH_SEL_CH
          {
              m_DCInterface->m_dlog->DLog(testID, comment.c_str(), cmpOut[ch], 0.0,  0.0, U_INT, "", DiagSupportLib::GetSlotNumber(), ch) ;
              if (cmpOut[ch] != 0.0) 
              {
                 fail = true; 
                 pass[ch] = false; 
              }
          }
          //sout; 

//          m_calUtil->out_ch_metric(sout, m_DCInterface);
//          m_calUtil->out_val(sout, cmpOut, 0.0);

//          m_DCInterface->LogMessage(1,sout);
          if (fail) {
              hw_fail = true;
          }
    
          FOR_EACH_SEL_CH w_setVolt(ch, volt_type, VR_range[VR], 5.0);
          
          if(m_DCInterface->CheckState() == keCMD_STOP)            
            throw keTR_ABORTED;
          
          sleep(1);
          REAL_TIME_SET_VOLT();  // wait 300us
          dpin->getCmpOuts(cmpOut, Level_VOH); // get cmp_out for all ch
//      cout << endl; for (i=0;i<num_ch;i++) cout << dec << (int)(cmpOut[i]+.5);
          fail = false; 
          FOR_EACH_SEL_CH
          {
              m_DCInterface->m_dlog->DLog(testID + 1, comment.c_str(), cmpOut[ch], 1.0,  1.0, U_INT, "", DiagSupportLib::GetSlotNumber(), ch) ;
              if (cmpOut[ch] != 1.0) 
              {
                  fail = true; 
                  pass[ch] = false; 
              }
          }
          testID = testID + 2;

          //sout; 
//          m_calUtil->out_val(sout, cmpOut, 1.0);  
//          m_DCInterface->LogMessage(1,sout);
          if (fail) {
              hw_fail = true;
          }
//      cout << endl; for (i=0;i<num_ch;i++) cout << dec << pass[i];
          FOR_EACH_SEL_CH {
             // update 'diag' run_pass status
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, pass[ch]/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, pass[ch]/*pass*/);
             if (pass[ch] == false) {
                overallResult = false;     // fail
             }

             //m_DCInterface->SetChannelResult(pass[ch]?keTR_PASSED:keTR_FAILED, ch);
          }
          if (hw_fail) {
              overallResult = false;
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
			m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
			///<SPR_128061> In the original source (see above) "throw" statement is used
			return keTR_ABORTED;
			///</SPR_128061>
		}
#endif		
  }

          return overallResult;
}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCalParallel::verify(pate::Level_Type volt_type, bool apply_offs_cor,
                                        bool f_disp, int hdrflag)
{
bool overallResult = true;    // pass
int cor;
double _cor;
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
	overallResult = true;   
        // characterize drv-cmp noise
       // sout << "VERIFY: check calibration for " << ::Levels[volt_type].name << endl;
        //m_DCInterface->LogMessage(1,sout);

        FOR_EACH_SEL_CH {
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                         VER/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                         VER/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);
            _min[ch] =  1.0E+99;
            _max[ch] = -1.0E+99;
            all_pass[ch] = true;
        }

        dpin->applyLevelCal(volt_type);
        
        double Points[] = { TP1, TP2, TP0 };
        double stdev_, s1[sizeof( Points )/sizeof( Points[0] )], s2[sizeof( Points )/sizeof( Points[0] )];
        double  e_avg, _min_[sizeof( Points )/sizeof( Points[0] )], _max_[sizeof( Points )/sizeof( Points[0] )];
        double point, mm, __min = +1e6, __max = -1e6, __avg = 0.0;
        for (unsigned int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {
            point = Points[p];
            FOR_EACH_SEL_CH dpin->setVolt(ch, Level_VOH, VR_range[VR], point);
	    int endpoint;
	    if ( dpin->getFeature()->getisDD109632Dash10() ){
		endpoint = 140;
	    }else{
		endpoint = 21;
	    }
	    double volts[endpoint], pdf[96][endpoint];
            _min_[p] = 1e6; _max_[p] = -1e6; e_avg = 0; s1[p] = 0.0; s2[p] = 0.0;

            for (int j=0; j<endpoint; j++) {
	        if ( dpin->getFeature()->getisDD109632Dash10() ){
		    volts[j] = (point - 0.350) + j * 0.005;
		}else{
		    volts[j] = (point - 0.050) + j * 0.005;
		}
               FOR_EACH_SEL_CH w_setVolt(ch, volt_type, VR_range[VR], volts[j]);
               REAL_TIME_SET_VOLT();  // wait 300us
               dpin->getCmpOuts(cmpOut, Level_VOH); // get cmp_out for all ch
               FOR_EACH_SEL_CH {
                   pdf[ch][j] = cmpOut[ch];
               }
                if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;
            }
            
            FOR_EACH_SEL_CH {
                if (f_disp) {
                   sout << "CHANNEL #" << dec << ch << endl;
                   m_DCInterface->LogMessage(1,sout);
                }
		if ( dpin->getFeature()->getisDD109632Dash10() ){
		    char ss[140]; sprintf(ss, "PDF(%s, 140steps*10mV)", ::Levels[volt_type].name);
		    m_calUtil->chartLevel(ss, pdf[ch], volts, 140, 0.1, f_disp, m_DCInterface);
		}else{
		    char ss[100]; sprintf(ss, "PDF(%s, 21steps*5mV)", ::Levels[volt_type].name);
		    m_calUtil->chartLevel(ss, pdf[ch], volts, 21, 0.1, f_disp, m_DCInterface);
		}
		mm = m_calUtil->getError();
                s1[p] += mm;
                if (_min[ch] > mm)   _min[ch] = mm;
                if (_max[ch] < mm)   _max[ch] = mm;
                if (_min_[p] > mm)      _min_[p] = mm;
                if (_max_[p] < mm)      _max_[p] = mm;
   //                cout << "ch#" << setw(2) << ch << "  m1= " << m1[ch] << endl;
                s2[p] += (mm*mm);
                TLimits limits; 
                nvm->get_limits((TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type), limits);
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
		int i = 0;
	    	if ( volt_type == Level_V_ClampHi )
            	   regName = " Check calibration for CLH ";
			   else if ( volt_type == Level_V_ClampLo ){
					regName =  " Check calibration for CLL ";
					i = 100;
			   }
		unsigned gbflag = 0;
            	result = CSCDCCalUtil::compareVerData2( p * inc_gain + i,
						       ch,
						       regName,
						       unit,
						       m_calUtil->getHalfdata(),
						       m_calUtil->getCenter(),
						       guardBandHigh,
						       guardBandLow,
						       limits.min,
						       limits.max,
						       hdrflag,
						       gbflag,
						       m_DCInterface);

                all_pass[ch] &= ( !result );
                if (all_pass[ch] == false) {
                   overallResult = false;
                }
            }    
            //m_DCInterface->LogMessage(1,sout);
        } // for (int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {  // }

	for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {
	    e_avg = stdev_ = 0.0;
            e_avg = s1[q] / num_ch;
            stdev_ = sqrt((num_ch*s2[q]-s1[q]*s1[q])/num_ch/(num_ch-1));
          /*  sout << ::Levels[volt_type].name << " SUMMARY: (point=" << Points[q] 
		<< "[V]) ERROR(min/avg/max/stdev_) = (" << setprecision(1) << _min_[q]
		 << " / " << setprecision(1) << e_avg
		 << " / " << setprecision(1) << _max_[q]
		 << " / " << setprecision(1) << stdev_ << ")";	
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
               m_calUtil->check_correction_value(-inc_gain, 0, volt_type, ch, cor, m_DCInterface);
               dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
#if 0
               // Do NOT store any cal constants during the verify phase!
               //                   BJW, 2005-10-31
               dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
#endif
           }
           nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                 VER/*test_mode*/, GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
           nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                 VER/*test_mode*/, OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);
           nvm->set_errorsPerCh(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                _min[ch], _max[ch]);

           //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
        }

        __avg = __avg / (sizeof(Points)/sizeof(Points[0]));
        if (apply_offs_cor) {
            sout << ::Levels[volt_type].name 
                 << ": Apply errors' median offset_correction....DONE" << endl;
            m_DCInterface->LogMessage(1,sout);
            median = e_avg / num_ch;
           __avg -= median;
        }
        
	/*sout << ::Levels[volt_type].name << " SUMMARY: (min..max)= (" << setprecision(1) << __min 
	     << ", " << setprecision(1) << __max 
	     << ") range=" << setprecision(1) << __max - __min << endl;
	     m_DCInterface->LogMessage(1,sout);*/
        //setExecuted(true);
        if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
            (m_calUtil->getPass() == false))  {
           overallResult = false;
        }
        
        /**/
        FOR_EACH_SEL_CH{
               all_pass[ch]&=m_calUtil->getPass(ch);
               //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
            }
        /**/

        //sout << "...EXECUTED...: " << (overallResult ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
	//	m_DCInterface->m_dlog->DLog(200, "...EXECUTED...", overallResult, 1, 1,U_NULL, "", DiagSupportLib::GetSlotNumber(), -1);

        /*if (overallResult)  
          m_DCInterface->LogMessage(1,sout);
		else 
		  m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
*/
        nvm->set_lvl_statistic(volt_type, __min, __avg, __max);
		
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
/*            
        _avg /= num_ch;
        cout << endl << Levels[volt_type].name << " SUMMARY: ERROR(min/avg/max) = (" 
             << _min_ << " / " << _avg << " / " << _max_ << ")" << endl;
        nvm->set_lvl_statistic(volt_type, _min_, _avg, _max_);
*/        /*
        bool reset_pushed = DiagSupportLib::DiagUserReset();
        if (reset_pushed) {
            string str = DiagSupportLib::GetExternalName();
            str += " Interrupted by User\n";
            m_DCInterface->LogMessage(1,sout);
        }*/

	} 

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCalParallel::_DCDrvCal(pate::VRangeSelect vr, pate::Level_Type volt_type, unsigned int call_count_index)
{
bool overallResult = true;    // pass
         int cor;
         double _cor;
         const int inc_gain = 8;
         //AddLine(ss);
         string level_name = "Calibrate " + string(::Levels[volt_type].name) + string(" (using Level_VOH) & Binary Search ");
         string comment;
	for(;;)
	{
//         sout<< ss << endl;
//         m_DCInterface->LogMessage(1,sout);
         overallResult = true;   // pass

         m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);

         FOR_EACH_SEL_CH {
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  CAL/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/); 
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  CAL/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/); 
             all_pass[ch] = true;
         }
         //setExecuted(false);

         VR = vr;
         // meas & calc gain
         FOR_EACH_SEL_CH dpin->setGain (ch, volt_type, 0x3FFF);
         MeasGain(m1);
         FOR_EACH_SEL_CH dpin->setGain (ch, volt_type, 0xBFFF);
         MeasGain(m2);

         comment = string("gain correction, ") + level_name;
         FOR_EACH_SEL_CH {
            cor = 0;
            if (m1[ch] != m2[ch]) {
                _cor = ((1-m1[ch])/(m2[ch]-m1[ch]));
	        _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
                cor = static_cast<int>(0x8000 * _cor + ((_cor>0) ? .5 : -.5));
            }
            else {
               sout << "Warning! m1 == m2 for gain, " << level_name;
               //chenal information is inserted in LogFail function
               m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, call_count_index*inc_gain, DiagSupportLib::GetExternalName(), sout);
            }
           
            csc::UINT16 gain_cor = 0x3FFF + m_calUtil->check_correction_value(call_count_index*inc_gain + 1, comment.c_str(), volt_type, ch, cor, m_DCInterface, true);
            dpin->setGain (ch, volt_type, gain_cor);   // apply gain cor !!!
            gain[ch] = gain_cor;
//            if (ch<1) cout << "gain_cor[" << ch <<"]= 0x" << hex << gain_cor << dec << endl;
         }
         // characterize the above applied gain_cor...
         MeasGain(m3);
         // ...and recalculate gain_cor modifying the m_goal from 1.0 to 1/m3

         comment = string("recalculated gain correction, ") + level_name;
         FOR_EACH_SEL_CH {
             if (m1[ch] == m2[ch]) {
                sout << "Warning! m1 == m2 for recalculated gain, " << level_name;
                //chenal information is inserted in LogFail function
                m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, call_count_index*inc_gain + 2, DiagSupportLib::GetExternalName(), sout);
                _cor = 0;
             }
             else {
                _cor = ((1.0/m3[ch] - m1[ch]) / (m2[ch] - m1[ch]));
	        _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
             }
             cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
             csc::UINT16 gain_cor = 0x3FFF + m_calUtil->check_correction_value(call_count_index*inc_gain + 3, comment.c_str(), volt_type, ch, cor, m_DCInterface, true);
             dpin->setGain(ch, volt_type, gain_cor);            // apply gain cor !!!
             gain[ch] = gain_cor;
             dpin->storeLevelGainCor (ch, volt_type, gain_cor, pate::VRangeSelect_VR1);   // store gain cor 
//                if (ch<5) {cout << "ch# " << ch << "  gain_cor (m3=" << m3[ch] << ") = " << gain_cor << endl;}
         }

         // meas & calc offset
         FOR_EACH_SEL_CH dpin->setOffset (ch, volt_type, 0x3FFF);
         MeasOffset(DAC_CP1);
         FOR_EACH_SEL_CH dpin->setOffset (ch, volt_type, 0xBFFF);
         MeasOffset(DAC_CP2);

         comment = string("offset correction, ") + level_name;
         FOR_EACH_SEL_CH {
            int cor;
            if (DAC_CP2[ch] == DAC_CP1[ch]) {
               cor = 0;
               sout << "Warning! DAC_CP1 == DAC_CP2 for offset, " << level_name;
               //chenal information is inserted in LogFail function
               m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, call_count_index*inc_gain + 4, DiagSupportLib::GetExternalName(), sout);
            }
            else {
#              if (0) // Add code to handle gain/offset DAC calibration
               cor = static_cast<int>(0x8000*(-DAC_CP1[ch]/(DAC_CP2[ch]-DAC_CP1[ch]))+.5) ;
#              else
               _cor = (-DAC_CP1[ch]/(DAC_CP2[ch]-DAC_CP1[ch]));
	       _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
               cor = static_cast<int>(0x8000*(_cor)+.5) ;
#              endif
            }
            csc::UINT16 offset_cor = 0x3FFF +
            m_calUtil->check_correction_value(call_count_index*inc_gain + 5, comment.c_str(), volt_type, ch, cor, m_DCInterface, true);
            dpin->setOffset(ch, volt_type, offset_cor); // apply offset cor
            offset[ch] = offset_cor;
//            if (ch<1) cout << "offset_cor[" << ch <<"]= " << hex << offset_cor << dec << endl;
         }
         // characterize the above applied offset_cor...
         MeasOffset(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }
//            cout << "ofs = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch])" << endl;
         // ...and recalculate offset_cor modifying the offset_goal from 0 to -m3

         comment = string("recalculated offset correction, ") + level_name;
         FOR_EACH_SEL_CH {
             if (DAC_CP2[ch] == DAC_CP1[ch]) {
                _cor = 0;
                sout << "Warning! DAC_CP1 == DAC_CP2 for recalculated offset, " << level_name;
                m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, call_count_index*inc_gain + 6, DiagSupportLib::GetExternalName(), sout);
             }
             else {
                _cor = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
	        _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
             }
             cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
             csc::UINT16 offset_cor = 0x3FFF +
             m_calUtil->check_correction_value(call_count_index*inc_gain + 7, comment.c_str(), volt_type, ch, cor, m_DCInterface, true);
             offset[ch] = offset_cor;
             dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
             dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
         }

         // verify visually by setting all volatges to +5V
         FOR_EACH_SEL_CH {
             //dpin->storeLevelGainCor(ch, volt_type, gain[ch], pate::VRangeSelect_VR1);
             //dpin->storeLevelOffsetCor(ch, volt_type, offset[ch], pate::VRangeSelect_VR1);
             bool result = gain[ch] != 0 && gain[ch] != 0xFFFF && (m_calUtil->getPass(ch) == true);

             if (result == false) {
                overallResult = false;    // fail
             }
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  CAL/*test_mode*/, GAIN/*gain_offset*/, 
                                  result/*pass*/);
             all_pass[ch] = result;

             result = offset[ch] != 0 && offset[ch] != 0xFFFF && (m_calUtil->getPass(ch) == true);
 
             if (result == false) {
                overallResult = false;    // fail
             }
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  CAL/*test_mode*/, OFFSET/*gain_offset*/, 
                                  result/*pass*/);
             all_pass[ch] &= result;
         }
         //setExecuted(true);

         if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
             (m_calUtil->getPass() == false))  {
            overallResult = false;
         }

        FOR_EACH_SEL_CH{
               all_pass[ch]&=m_calUtil->getPass(ch);
               //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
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
		        m_DCInterface->LogMessage(1,sout);
			return keTR_ABORTED;
		}
#endif		
	} 


   return(overallResult);

}

//---------------------------------------------------------------------------
//##ModelId=40EB4546004C
bool CSCDCDrvLevelCalParallel::w_setVolt(const csc::UINT32 grpID,
         const pate::Level_Type level_type, const double range, const double value)
{
    int ch = grpID;
    bool status;
    if ( Level_V_IForce == level_type ) {
	status = dpin->setPPmuIForce(ch, range, value);
    } else {
	status = dpin->setVolt(ch, level_type, range, value);
    }
    switch (level_type) {
        case Level_V_ClampLo:
            status &= dpin->setPPmuIForce(ch, 2.0e-3/*2mA range*/, -2.0e-3/* Imin=-2mA */);
            // Set the other clamp level "out of the way"
            status &= dpin->setVolt(ch, Level_V_ClampHi, VR_range[VR], VR_min[VR]+VR_range[VR]-0.1);
            break;
        case Level_V_ClampHi:
            status &= dpin->setPPmuIForce(ch, 2.0e-3/*2mA range*/, +2.0e-3/* Imax=+2mA */);
            // Set the other clamp level "out of the way"
            status &= dpin->setVolt(ch, Level_V_ClampLo, VR_range[VR], VR_min[VR]+0.1);
            break;
        case Level_V_VForce:
        case Level_VIL:
        case Level_VTT:
            status &= dpin->setPPmuIForce(ch, 2.0e-3/*2mA range*/, +0.0e-3/* I=0mA */);
            break;
        default:
            break;
    }
    return status;
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE03D5
void CSCDCDrvLevelCalParallel::MeasGain(double *m)
{
   FOR_EACH_SEL_CH w_setVolt(ch, m_volt_type, VR_range[VR], CP1);
   REAL_TIME_SET_VOLT();  // wait 300us
   if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;

   BSDrvCal(m_volt_type, VR, CP1-BS_dV/*lo*/, CP1+BS_dV/*hi*/, BS_LSB/*lsb*/, DAC_CP1/*out*/);

   FOR_EACH_SEL_CH w_setVolt(ch, m_volt_type, VR_range[VR], CP2);
   REAL_TIME_SET_VOLT();  // wait 300us

   if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;

   BSDrvCal(m_volt_type, VR, CP2-BS_dV/*lo*/, CP2+BS_dV/*hi*/, BS_LSB/*lsb*/, DAC_CP2/*out*/);

   try {
//      cout << "MeasGain:" << endl;
      FOR_EACH_SEL_CH {
         if ((CP2 - CP1) == 0)  {
            m[ch] = 0;
            sout << "div by zero! " <<__FILE__<< " " <<__LINE__<< endl;
            m_DCInterface->LogMessage(1,sout);
         }
         else {
            m[ch] = (DAC_CP2[ch] - DAC_CP1[ch]) / (CP2 - CP1);
         }
//         if (ch<1)  cout << "ch=" << ch << " \tm=" << m[ch] << " \tDAC_CP1 = " << DAC_CP1[ch] << " \tDAC_CP2 = " << DAC_CP2[ch] << endl;
      }
   } catch(...) {
      char ss[100];
      sprintf(ss, ">>>ERROR#1: CSCDCDrvCal4Parallel, ch=%d", ch);
      //AddLine(ss);
   }
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE03DF
void CSCDCDrvLevelCalParallel::MeasOffset(double *DAC_CP)
{
   FOR_EACH_SEL_CH w_setVolt(ch, m_volt_type, VR_range[VR], 0);
   REAL_TIME_SET_VOLT();  // wait 300us
   BSDrvCal(m_volt_type, VR, 0-BS_dV/*lo*/, 0+BS_dV/*hi*/, BS_LSB/*lsb*/, DAC_CP/*out*/);
//   cout << "MeasOffset:" << endl; FOR_EACH_SEL_CH { if (ch<1)  cout << "ch=" << ch << " \tofs=" << DAC_CP[ch] << endl; }
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE0390
double *CSCDCDrvLevelCalParallel::BSDrvCal(pate::Level_Type volt_type, pate::VRangeSelect vr,
                                    double _lo, double _hi, double _lsb, double *mid)
{
   bool search_again = true;
   FOR_EACH_SEL_CH { done[ch] = false; lo[ch] = _lo, hi[ch] = _hi; }
   while (search_again) {
      search_again = false;
      FOR_EACH_SEL_CH {   // execute the common action. i.e. set levels and wait to settle
         mid[ch] = (lo[ch] + hi[ch]) / 2;
         dpin->setVolt(ch, Level_VOH, VR_range[vr], mid[ch]);
		 if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;
      }
      REAL_TIME_SET_VOLT();  // wait 300us
      REAL_TIME_SET_VOLT();  // wait 300us
      dpin->getCmpOuts(cmpOut, Level_VOH/*volt_type*//*which comparator*/); // get cmp_out for all ch
      FOR_EACH_SEL_CH {   //
         if (hi[ch]-lo[ch] > _lsb) {
            switch (BSWhatNext(ch)) {
               case LOOK_UP:     lo[ch] = mid[ch]; break;
               case LOOK_DOWN:   hi[ch] = mid[ch]; break;
               case DONE:        lo[ch] = hi[ch] = mid[ch]; done[ch] = true; break;
            }
         } else {
            lo[ch] = hi[ch] = mid[ch]; done[ch] = true;
         }
      }
      FOR_EACH_SEL_CH { if (done[ch] == false) { search_again = true; break; } }
   }
   return mid;
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE03CB
TBSWhatNext CSCDCDrvLevelCalParallel::BSWhatNext(const csc::UINT32 ch)
{
    double result = cmpOut[ch];
    if       (result <= BS_PDF_LO)      return LOOK_DOWN;
    else if  (result >= BS_PDF_HI)      return LOOK_UP;
    else                                return DONE;
}





