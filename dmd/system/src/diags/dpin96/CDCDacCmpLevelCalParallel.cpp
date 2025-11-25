
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCDacCmpLevelCalParallel.cpp $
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
// Description: This file describe DacCmpLevelParallel calibration for DPIN board
//             
//
// 06/28/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>
#include "CDCDacCmpLevelCalParallel.h"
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


//---------------------------------------------------------------------------
// class CSCDCDacCmpLevelCalParallel
//---------------------------------------------------------------------------
CSCDCDacCmpLevelCalParallel::CSCDCDacCmpLevelCalParallel
    (TDpinCard* _dpin, CTaskBase *taskWrapper, TTestMode mode) 
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
   selChnls    = 0;//m_DCInterface->GetNumberOfSelectedChannels();
   num_ch      = CSCDCCalCommon::getNumCh();
   nvm         = dpin->getNvm();
   ALL_CH      = RT_VP_ALL_CH; //num_ch;
   VR          = VRangeSelect_VR1;

   // Pasted here by   BJW, 2005-09-08.
   /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
   uint32_t samplenum;
   if ( dpin->getFeature()->getisDD109632Dash10() ){
       if (CAL ==  mode)
           samplenum = 50;
       else
           samplenum = 10;
   }else{
       samplenum = 111;
   }
   TCdParams  params = {21, 0, 0, samplenum};
   dpin->cd_setParams(params);
   dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
   dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

   BS_CMP_READ_SAMPLES   = dpin->cd_getCmpReadParams();
   BS_PDF_LO             = 0.5 - 1.0/BS_CMP_READ_SAMPLES;
   BS_PDF_HI             = 0.5 + 1.0/BS_CMP_READ_SAMPLES;
   m_calUtil = new CSCDCCalUtil();
   //m_calUtil->setExecuted(false);
   m_calUtil->setPass(true);
   m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
   m_calUtil->set_test_mode(mode);
   f_calibrated = false;
   m_calUtil->set_name("DCDacCmpLevelCalParallel");
   m_calUtil->set_desc("Do CMP levels (VOL, VOH, VOLP, VOHP) cal (REF=DAC, use parallel binary search).");
      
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
//##ModelId=4106A4410275
CSCDCDacCmpLevelCalParallel::~CSCDCDacCmpLevelCalParallel()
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

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool CSCDCDacCmpLevelCalParallel::Run()
{
    bool overallResult = true;   // pass
    //set_test_mode(DIAG);
   // sout << "DCDacCmpLevelCalParallel::Run()..." << endl;
    //m_DCInterface->LogMessage(1,sout);	
//    cout << "BS_CMP_READ_SAMPLES = " << BS_CMP_READ_SAMPLES << endl;
    if (previewOnly())    return overallResult;
    return DCCmpCal();
}

//---------------------------------------------------------------------------
bool CSCDCDacCmpLevelCalParallel::DCCmpCal()
{
static Level_Type DCCmpLevels[] = {Level_VOL, Level_VOH, Level_VOL_PPMU, Level_VOH_PPMU};
const unsigned num_levels = sizeof(DCCmpLevels)/sizeof(DCCmpLevels[0]);
bool overallResult = true;   // pass
bool ret;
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

   adcDisconnect();
   dpin->setCalResRelays(false, 0xFF);              // disconnect all res from calBus
   m_calUtil->setPPmuBankRelays(false, 0xFF);            // disconnect all ch from calBus
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1.0);
   adcToCalBusSLow(true);                          // connect ADC to CAL_SL
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1.0e-3);

 //  sout << "CAL_SL = " << adcMeasVolt() << endl;
   //m_DCInterface->LogMessage(1,sout);
   adcToCalBusSLow(false);                          // disconnect ADC from CAL_SL
   adcToCalBusSHigh(true);                          // connect ADC to CAL_SH
   adcToVref(true);                                 //
   dpin->setCalBusFS_ex(ALL_CH, ForceOffSenseOn);   // connect all ch's ExtSense to calBus
   m_calUtil->setPPmuBankRelays(true, 0xFF);             // connect all ch to calBus
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 1.0);
   int testID = 0;
   for (unsigned int j = 0; j < num_levels; j++) {
      volt_type = DCCmpLevels[j];
      m_calUtil->set_details(::Levels[volt_type].name);

      dpin->doLevelTypeSetup(volt_type);
      // Supplementary setup for Venus2.  Set the comparator bypass mux to 0
      // (no bypass), so both the hi-speed and PMU comparators can connect to
      // the COMP_A/B output pins.
      // Write a '0' (no bypass) to PE_CMP_CFG bit 11 (Sel-C0-BP).
      //     BJW, 2005-11-01
      csc::UINT32 grpID = dpin96::SIG_SysAll; // RT_VP_ALL_CH
      const unsigned int Sel_C0_BP = 0x1000;
      dpin->getpPate()->loadPateData(grpID, A_PE_COMP_CFG, Sel_C0_BP);


      TDCLvlParam *p = &DCLvlParam[volt_type][VR];
      CP1 = p->CP1; CP2 = p->CP2;
      TP0 = p->TP0; TP1 = p->TP1; TP2 = p->TP2;

      if(m_DCInterface->CheckState() == keCMD_STOP)
          throw keTR_ABORTED;

//******************************************
      //set_test_mode(DIAG);
      if (m_calUtil->runPretest(m_DCInterface) /*&&  execute(this)*/){
          if (!diag(volt_type, testID)) {
              if (j != num_levels-1) continue;
              else      //return false;
              overallResult = false;
          }
      }
/*****************************************/
      //set_test_mode(CAL);
      if (m_calUtil->get_test_mode() == CAL) {
         // calibration itself

        // Instruct the services functions NOT to apply cal values when
        // changing range.  Cal software does not want the cal DAC's
        // changing during calibration.
         dpin->getpPate()->setApplyCalWithRangeChange(false);

         if (_DCCmpCal(VR, volt_type, j) == false) {
            overallResult = false;
         }

         dpin->getpPate()->setApplyCalWithRangeChange(true);
         nvm->setCmpLevelsCalibrated(true);
         f_calibrated = true;
      }
//******************************************
      //set_test_mode(VER);
      if (m_calUtil->get_test_mode() == VER) {
         ret = verify( volt_type, f_calibrated == true/*apply_offs_cor*/, false/*f_disp*/, hdrflag );
         if (ret == false) {
            overallResult = false;
         }
      hdrflag   = 1;
      }
/*****************************************/
   }    // end for()
   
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
	if ( Level_V_IForce == DCCmpLevels[j] ) {
	    dpin->setPPmuIForceAllChnls( VR_range[VR], 0.0);
	} else {
	    dpin->setVolt(RT_VP_ALL_CH, DCCmpLevels[j], VR_range[VR], 0.0);
	}
    }

   if (m_calUtil->checkCommit(overallResult, m_DCInterface) == true)  {
      nvm->set_eeprom();
   }
   return(overallResult);
}

//---------------------------------------------------------------------------
//##ModelId=415DDC490124
bool CSCDCDacCmpLevelCalParallel::diag(pate::Level_Type volt_type, int& testID)
{
bool fail, hw_fail;
          // pretest
	for(;;)
	{
		hw_fail = false;
          string comment = string("check hardware for ") + string(::Levels[volt_type].name) + string(" calibration.");
          FOR_EACH_SEL_CH {
             // update 'diag' run_pass status
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);
          }

          FOR_EACH_SEL_CH pass[ch] = true;
	  if ( Level_V_IForce == volt_type ) {
	      dpin->setPPmuIForceAllChnls( VR_range[VR], 3.0);
	  } else {
	      dpin->setVolt(RT_VP_ALL_CH, volt_type, VR_range[VR], 3.0);
	  }
          dpin->setVRefVolt(0.0);
	  PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

//          cout << "DAC = " << adcMeasVolt() << endl;
          dpin->getCmpOuts(cmpOut, volt_type); // get cmp_out for all ch
//          cout << endl; for (i=0;i<num_ch;i++) cout << dec << (int)(cmpOut[i]+.5);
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
 //         m_calUtil->out_ch_metric(sout, m_DCInterface);
//          m_calUtil->out_val(sout, cmpOut, 0.0);

          if (fail) {
              hw_fail = true;
          }

          //m_DCInterface->CheckState();
		  sout.str("");
          dpin->setVRefVolt(6.0);
	  PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

//          cout << "DAC = " << adcMeasVolt() << endl;
          dpin->getCmpOuts(cmpOut, volt_type); // get cmp_out for all ch
//          cout << endl; for (i=0;i<num_ch;i++) cout << dec << (int)(cmpOut[i]+.5);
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
          testID = testID  + 2;
          //sout; 
//          m_calUtil->out_val(sout, cmpOut, 1.0);  

          if (fail) {
              hw_fail = true;
          }
          

          m_DCInterface->CheckState();
		  sout.str("");

          FOR_EACH_SEL_CH {
             // update 'diag' run_pass status
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, pass[ch]/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, pass[ch]/*pass*/);

             //m_DCInterface->SetChannelResult(pass[ch]?keTR_PASSED:keTR_FAILED, ch);
          }
          if (hw_fail) {
              return !hw_fail;
          }

#if 1		
		int ret = m_DCInterface->ReportMsrmntResult((hw_fail == false) ? keTR_PASSED : keTR_FAILED);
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
	}


          return !hw_fail;
}

//---------------------------------------------------------------------------
bool CSCDCDacCmpLevelCalParallel::verify(pate::Level_Type volt_type, bool apply_offs_cor,
                                        bool f_disp, int hdrflag)
{
#if 0
int cor;
double _cor;
#endif
bool  overallResult = true;   // pass
int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
string   regName;
STI_UNITS unit = U_V;
double guardBandHigh = 100.0;
double guardBandLow  = 100.0;
const int inc_gain = 10;
        // characterize drv-cmp noise
       /* sout << "S" << dpin->getSlot() << " " ;
        sout << "VERIFY: check calibration for " << ::Levels[volt_type].name << endl;
        m_DCInterface->LogMessage(1,sout);*/
        FOR_EACH_SEL_CH {
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                 VER/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                 VER/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);
        }

        dpin->applyLevelCal(volt_type);

        double Points[] = { TP1, TP2, TP0 };
        double stdev_, s1[ sizeof( Points )/sizeof( Points[0] ) ], s2[ sizeof( Points )/sizeof( Points[0] ) ];
        double e_avg, _min_[ sizeof( Points )/sizeof( Points[0] ) ], _max_[ sizeof( Points )/sizeof( Points[0] ) ];
        double point, mm, __min = +1e6, __max = -1e6, __avg = 0.0;
        FOR_EACH_SEL_CH  { all_pass[ch] = true; _min[ch] = 1e99; _max[ch] = -1e99; }
        for (unsigned int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {
            point = Points[p];
    
            dpin->setVRefVolt(point);
	    PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

//            cout << "DAC = " << adcMeasVolt() << endl;
	    int endpoint;
	    if ( dpin->getFeature()->getisDD109632Dash10() ){	    
		endpoint = 100;
	    }else{
		endpoint = 21;
	    }
	    double volts[endpoint], pdf[96][endpoint];
            _min_[p] = 1e6; _max_[p] = -1e6; e_avg = 0; s1[p] = 0.0; s2[p] = 0.0;
              
            for (int j=0; j<endpoint; j++) {
		if ( dpin->getFeature()->getisDD109632Dash10() ){
		   volts[j] = (point + 0.050) - j * 0.001;
		}else{
		    volts[j] = (point + 0.050) - j * 0.005;
		}
		if ( Level_V_IForce == volt_type ) {
		    dpin->setPPmuIForceAllChnls( VR_range[VR], volts[j]);
		} else {
		    dpin->setVolt(RT_VP_ALL_CH, volt_type, VR_range[VR], volts[j]);
		}
		PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

                dpin->getCmpOuts(cmpOut, volt_type); // get cmp_out for all ch
                FOR_EACH_SEL_CH {
                   pdf[ch][j] = cmpOut[ch];
                }

                if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;
            }

            FOR_EACH_SEL_CH {
                if (f_disp) {
                   sout << "CHANNEL #" << dec << ch << endl;
                }
		if ( dpin->getFeature()->getisDD109632Dash10() ){
		    char ss[100]; sprintf(ss, "PDF(%s, 100 steps*10mV)", ::Levels[volt_type].name);
		    m_calUtil->chartLevel(ss, pdf[ch], volts, 100, 0.1, f_disp, m_DCInterface);
		}else{ 
		    char ss[100]; sprintf(ss, "PDF(%s, 21steps*5mV)", ::Levels[volt_type].name);
		    m_calUtil->chartLevel(ss, pdf[ch], volts, 21, 0.1, f_disp, m_DCInterface);
		}
		mm = m_calUtil->getError();
		s1[p] += mm;
                if (_min[ch] > mm)   _min[ch] = mm;
                if (_max[ch] < mm)   _max[ch] = mm;
                if (_min_[p] > mm)      _min_[p] = mm;
                if (_max_[p] < mm)      _max_[p]= mm;
   //                cout << "ch#" << setw(2) << ch << "  m1= " << m1[ch] << endl;
                s2[p] += (mm*mm);
                TLimits limits; 
                nvm->get_limits((TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type), limits);

		int i = 0;
	        if ( volt_type == Level_VOL )
            	   regName = " Check calibration for VOL ";
			   else if ( volt_type == Level_VOH ) {
					regName =" Check calibration for VOH ";
					i = 100;
			   }else if ( volt_type == Level_CVB_PPMU ) {
					regName =" Check calibration for VOLP";
					i = 200;
			   }else if ( volt_type == Level_CVA_PPMU ) {
					regName =" Check calibration for VOHP";
					i = 300;
			   }
		
		unsigned gbflag = 0;
                result = CSCDCCalUtil::compareVerData2(p * inc_gain + i,
                                                        ch,
                                                        regName,
                                                        unit,
                                                        m_calUtil->getHalfdata(),
                                                        m_calUtil->getEdge(), // getCenter(),
						        guardBandHigh,
						        guardBandLow,
						        limits.min,
                                                        limits.max,
                                                        hdrflag,
							gbflag,
						        m_DCInterface);
 
                all_pass[ch] &= ( !result );

              /* if (CSC::Diag::keCalDiagPass == result) 
				   m_DCInterface->LogMessage(1,sout);
			   else 
				  m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
*/
                if (result == 1 )  {
                   overallResult = false;
                }
                bool reset_pushed = DiagSupportLib::DiagUserReset();
                if (reset_pushed) {
                   string str = DiagSupportLib::GetExternalName();
                   str += " Interrupted by User\n";
                   m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
				}

            }
           // m_DCInterface->LogMessage(1,sout);
        } // for (int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) { // }

        for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {
	    e_avg = stdev_ = 0.0;
            e_avg = s1[q] / num_ch;
            stdev_ = sqrt((num_ch*s2[q]-s1[q]*s1[q])/num_ch/(num_ch-1));
           /* sout << "S" << dpin->getSlot() << " ";
	     sout << ::Levels[volt_type].name << " SUMMARY: (point=" << Points[q]
		 << "[V]) ERROR(min/avg/max/stdev_) = (" << setprecision(1) << _min_[q]
		 << " / " << setprecision(1) << e_avg
		 << " / " << setprecision(1) << _max_[q]
		 << " / " << setprecision(1) << stdev_
		 << ")";
*/
        // m_DCInterface->LogMessage(1,sout);
            __avg += e_avg;
	}
       
        double median = 0.0;
        e_avg = 0.0; __min = +1e6, __max = -1e6;
        FOR_EACH_SEL_CH {
           if (__min > _min[ch])   __min = _min[ch];
           if (__max < _max[ch])   __max = _max[ch];
           if (apply_offs_cor) {  // Apply errors' median offset_correction
               median = (_min[ch] + _max[ch]) / 2;         
#if APPLY_MEDIAN_OFFSET_CORRECTION
               _min[ch] -= median;
               _max[ch] -= median;
#endif
               e_avg += median;
#if 0
               // This code looks like it was pasted here accidentally.
               // We shouldn't be updating the cal constants during verify.
               //                BJW, 2005-11-02

               // adjust the offset_cor with the errors' median value        
               // Don't allow divide by zero.   BJW, 2005-09-08
               if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)  {
                  _cor = 0;
               }
               else  {
                  _cor = (-median-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
               }
               cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
               csc::UINT16 offset_cor = 0x3FFF +
                  m_calUtil->check_correction_value(volt_type, ch, cor,
                  m_DCInterface);
               dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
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
        
       /* sout << "S" << dpin->getSlot() << " ";
	sout << ::Levels[volt_type].name << " SUMMARY: (min..max)= (" << setprecision(1) << __min 
	     << ", " << setprecision(1) << __max
	     << ") range=" << setprecision(1) << __max - __min
	     << endl;

       m_DCInterface->LogMessage(1,sout);
	 */
        //setExecuted(true);
        if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
            (m_calUtil->getPass() == false))  {
           overallResult = false;
        }
       /* sout << "...EXECUTED...: " << (overallResult ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
        m_DCInterface->LogMessage(1,sout);*/
		//m_DCInterface->m_dlog->DLog(400, "...EXECUTED...", overallResult, 1, 1,U_NULL, "", DiagSupportLib::GetSlotNumber(), -1);

        nvm->set_lvl_statistic(volt_type, __min, __avg, __max);
/*/
        _avg /= num_ch;
        cout << endl << Levels[volt_type].name << " SUMMARY: ERROR(min/avg/max) = (" 
             << _min_  << " / " << _avg << " / " << _max_ << ")" << endl;
        nvm->set_lvl_statistic(volt_type, _min_, _avg, _max_);
*/        

   return(overallResult);

}

//---------------------------------------------------------------------------
bool CSCDCDacCmpLevelCalParallel::_DCCmpCal(pate::VRangeSelect vr, pate::Level_Type volt_type, unsigned int call_count_index)
{
         int cor;
         double _cor(0.0);
         bool  overallResult;   
         const int inc_gain = 8;

         string level_name = string("Calibrate ") + string(::Levels[volt_type].name) +string(" ...(using DAC) & Binary Search.") ;
         string comment;
	for(;;)
	{
//         m_DCInterface->m_dlog->DLogTestMessage(1, ss);
         overallResult = true;   // pass
         //set_test_mode(CAL);
         VR = vr;
         
         m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);

         FOR_EACH_SEL_CH {
//            dpin->storeLevelGainCor(ch, volt_type, gain[ch], pate::VRangeSelect_VR1);
//            dpin->storeLevelOffsetCor(ch, volt_type, offset[ch], pate::VRangeSelect_VR1);
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                              CAL/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                              CAL/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/); 
         }
         //setExecuted(false);

         // Stop the opposite comparator from wiggling as we calibrate this one
         dpin->setVolt(RT_VP_ALL_CH, Level_VOH, VR_RANGE_VR1, 1.5);
         dpin->setVolt(RT_VP_ALL_CH, Level_VOL, VR_RANGE_VR1, 1.5);

         // meas & calc gain
         dpin->setGain (ALL_CH, volt_type, 0x3FFF);
         MeasGain(m1);
         //m_DCInterface->CheckState();
         dpin->setGain (ALL_CH, volt_type, 0xBFFF);
         MeasGain(m2);
         //m_DCInterface->CheckState();

         comment = string("gain correction, ") + level_name;
         FOR_EACH_SEL_CH {
            cor = 0;
            if (m1[ch] != m2[ch]) {
                _cor = ((1-m1[ch])/(m2[ch]-m1[ch]));
	        _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
                cor = static_cast<int>(0x8000*_cor+((_cor>0)?.5:-.5));
            }
            else {
               sout << "Warning!  m1 == m2 for gain, " << level_name;
               //chenal information is inserted in LogFail function
               m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, inc_gain*call_count_index, DiagSupportLib::GetExternalName(), sout);
            }
            csc::UINT16 gain_cor = 0x3FFF +
               m_calUtil->check_correction_value(inc_gain*call_count_index + 1, comment.c_str(),volt_type, ch, cor,
               m_DCInterface);
            dpin->setGain (ch, volt_type, gain_cor);   // apply gain !!!
            gain[ch] = gain_cor;
//            if (ch<5) cout << "gain_cor[" << ch <<"]= " << hex << gain_cor << dec << endl;
         }
         // characterize the above applied gain_cor...
         MeasGain(m3);
         //m_DCInterface->CheckState();
         // ...and recalculate gain_cor modifying the m_goal from 1.0 to 1/m3

         comment = string("recalculated gain correction, ") + level_name;
         FOR_EACH_SEL_CH {
             // Don't allow divide by zero.   BJW, 2005-09-08
             if ((m2[ch] - m1[ch]) == 0.0)  {
                _cor = 0;
                sout << "Warning!  m1 == m2 for recalculated gain, " << level_name;
               //chenal information is inserted in LogFail function
                m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, inc_gain*call_count_index + 2, DiagSupportLib::GetExternalName(), sout);
             }
             else {
                _cor = ((1.0/m3[ch] - m1[ch]) / (m2[ch] - m1[ch]));
	        _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
             }
             cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
             csc::UINT16 gain_cor = 0x3FFF +
                m_calUtil->check_correction_value(inc_gain*call_count_index + 3, comment.c_str(), volt_type, ch, cor,
                m_DCInterface);
             dpin->setGain(ch, volt_type, gain_cor);            // apply gain cor !!!
             gain[ch] = gain_cor;
//                if (ch<5) {cout << "ch# " << ch << "  gain_cor (m3=" << m3[ch] << ") = " << gain_cor << endl;}
         }
         // characterize the above applied gain_cor
//       MeasGain(m3);
//          FOR_EACH_SEL_CH {
//             if (ch<5) {cout << "ch# " << ch << "  m3=" << m3[ch] << endl;}
//          }

         // meas & calc offset
         dpin->setOffset (ALL_CH, volt_type, 0x3FFF);
         MeasOffset(DAC_CP1);
         //m_DCInterface->CheckState();
         dpin->setOffset (ALL_CH, volt_type, 0xBFFF);
         MeasOffset(DAC_CP2);
         //m_DCInterface->CheckState();

         comment = string("offset correction, ") + level_name;
         FOR_EACH_SEL_CH {
            cor = 0;
            if (DAC_CP2[ch] != DAC_CP1[ch]) {
               // TODO:  get a real value for ground offset from Gnd Level Cal.
               double gndOffset = m_calUtil->getDUT_GND(ch);
	       if ( dpin->getFeature()->getisDD109632Dash10() ){
		   //GND_OFS for DD1093-10 and newer is 0
		   _cor = (gndOffset-DAC_CP1[ch]/(DAC_CP2[ch]-DAC_CP1[ch]));
	       }else{
               _cor = (+GND_OFS+gndOffset-DAC_CP1[ch]/(DAC_CP2[ch]-DAC_CP1[ch]));
	       }
	       _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
               cor = static_cast<int>(0x8000 * _cor + ((_cor>0)? .5 : -.5));
            }
            else {
               sout << "Warning!  DAC_CP2 == DAC_CP1 for offset, " << level_name;
               //chenal information is inserted in LogFail function
               m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, inc_gain*call_count_index + 4, DiagSupportLib::GetExternalName(), sout);
            }
            csc::UINT16 offset_cor = 0x3FFF +
               m_calUtil->check_correction_value(inc_gain*call_count_index + 5, comment.c_str(),volt_type, ch, cor,
               m_DCInterface);
            dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
            offset[ch] = offset_cor;
//            if (ch<5) cout << "offset_cor[" << ch <<"]= 0x" << hex << offset_cor << dec << endl;
         }
         // characterize the above applied offset_cor...
         MeasOffset(m3);
         //m_DCInterface->CheckState();
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }
//            cout << "ofs = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch])" << endl;
         // ...and recalculate offset_cor modifying the offset_goal from 0 to -m3

         comment = string("recalculated offset correction, ") + level_name;
         FOR_EACH_SEL_CH {
             cor = 0;
             // Don't allow divide by zero.   BJW, 2005-09-08
             if ((DAC_CP2[ch] - DAC_CP1[ch]) != 0.0)  {
                _cor = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
	        _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
             }
             else {
                sout << "Warning!  DAC_CP2 == DAC_CP1 for recalculated offset, " << level_name;
               //chenal information is inserted in LogFail function
                m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, inc_gain*call_count_index + 6, DiagSupportLib::GetExternalName(), sout);
             }
  
             cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
             csc::UINT16 offset_cor = 0x3FFF +
                m_calUtil->check_correction_value(inc_gain*call_count_index + 7, comment.c_str(),volt_type, ch, cor,
                   m_DCInterface);
             dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
             offset[ch] = offset_cor;
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
         }
         // characterize the above applied offset_cor...
//            MeasOffset(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }

         FOR_EACH_SEL_CH {
            dpin->storeLevelGainCor(ch, volt_type, gain[ch], pate::VRangeSelect_VR1);
            dpin->storeLevelOffsetCor(ch, volt_type, offset[ch], pate::VRangeSelect_VR1);
            bool status = gain[ch] != 0 && gain[ch] != 0xFFFF && (m_calUtil->getPass(ch) == true);

            if (status == false) {
               overallResult = false;     // fail
            }
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                              CAL/*test_mode*/, GAIN/*gain_offset*/, 
                              status /*pass*/);
            bool comb_status = status;
            status = offset[ch] != 0 && offset[ch] != 0xFFFF && (m_calUtil->getPass(ch) == true);

            if (status == false) {
               overallResult = false;     // fail
            }
            nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                              CAL/*test_mode*/, OFFSET/*gain_offset*/, 
                              status /*pass*/);

            comb_status&=status;
//            m_DCInterface->SetChannelResult(ch==50 ? keTR_PASSED : keTR_FAILED, ch);
            //m_DCInterface->SetChannelResult(comb_status?keTR_PASSED:keTR_FAILED, ch);
         }
         //setExecuted(true);

         if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
             (m_calUtil->getPass() == false))  {
            overallResult = false;
         }

        int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
        if (ret == keCMD_REPEAT_MEASUREMENT) {
            m_DCInterface->m_dlog->DLogTestMessage(1, "repeating the measurement");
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
//##ModelId=4106A441030C
void CSCDCDacCmpLevelCalParallel::MeasGain(double *m)
{

   dpin->setVRefVolt(CP1);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

//   cout << "DAC = " << adcMeasVolt() << endl;
   BSCmpCal(volt_type, VR, CP1-BS_dV/*lo*/, CP1+BS_dV/*hi*/, BS_LSB/*lsb*/, DAC_CP1/*out*/);

   dpin->setVRefVolt(CP2);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

//   cout << "DAC = " << adcMeasVolt() << endl;
   BSCmpCal(volt_type, VR, CP2-BS_dV/*lo*/, CP2+BS_dV/*hi*/, BS_LSB/*lsb*/, DAC_CP2/*out*/);

   try {
//      cout << "MeasGain:" << endl;
      FOR_EACH_SEL_CH {
         // Don't allow divide by zero.   BJW, 2005-09-08
         if ((CP2 - CP1) == 0)  {
            m[ch] = 9.99E+99;
         }
         else  {
            m[ch] = (DAC_CP2[ch] - DAC_CP1[ch]) / (CP2 - CP1);
         }
//         if (ch<5)  cout << "ch=" << ch << " \tm=" << m[ch] << " \tDAC_CP1 = " << DAC_CP1[ch] << " \tDAC_CP2 = " << DAC_CP2[ch] << endl;
      }
   } catch(...) {
      char ss[100];
      sprintf(ss, ">>>ERROR#1: CSCDCDacCmpCalParallel, ch=%d", ch);
      sout << ss << endl;
      m_DCInterface->m_dlog->DLogTestMessage(1, ss);
      //AddLine(ss);
   }
}

//---------------------------------------------------------------------------
//##ModelId=4106A441032A
void CSCDCDacCmpLevelCalParallel::MeasOffset(double *DAC_CP)
{
   dpin->setVRefVolt(TP0);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

//   cout << "DAC = " << adcMeasVolt() << endl;
   BSCmpCal(volt_type, VR, TP0-BS_dV/*lo*/, TP0+BS_dV/*hi*/, BS_LSB/*lsb*/, DAC_CP/*out*/);
   FOR_EACH_SEL_CH { DAC_CP[ch] -= TP0; }
//   cout << "MeasOffset:" << endl; FOR_EACH_SEL_CH { if (ch<1)  cout << "ch=" << ch << " \tofs=" << DAC_CP[ch] << endl; }
}

//---------------------------------------------------------------------------
//##ModelId=4106A44102F8
TBSWhatNext CSCDCDacCmpLevelCalParallel::BSWhatNext(const csc::UINT32 ch)
{
    double result = cmpOut[ch];
    if       (result <= BS_PDF_LO)      return LOOK_DOWN;
    else if  (result >= BS_PDF_HI)      return LOOK_UP;
    else                                return DONE;
}

//---------------------------------------------------------------------------
//##ModelId=4106A44102A8
double *CSCDCDacCmpLevelCalParallel::BSCmpCal(pate::Level_Type volt_type, pate::VRangeSelect vr,
                                    double _lo, double _hi, double _lsb, double *mid)
{
   bool search_again = true;
   FOR_EACH_SEL_CH { done[ch] = false; lo[ch] = _lo, hi[ch] = _hi; }
   while (search_again) {
      search_again = false;
      FOR_EACH_SEL_CH {   // execute common action. i.e. set levels and wait to settle
         mid[ch] = (lo[ch] + hi[ch]) / 2;
	  if ( Level_V_IForce == volt_type ) {
	      dpin->setPPmuIForce( ch,  VR_range[vr], mid[ch]);
	  } else {
	      dpin->setVolt(ch, volt_type, VR_range[vr], mid[ch]);
	  }
//         if (ch<2)  cout << "ch=" << ch << " \tVIH=" << mid[ch] << endl;

		 if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;

      }
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 3.0e-3);

      dpin->getCmpOuts(cmpOut, volt_type/*which comparator*/); // get cmp_out for all ch
      FOR_EACH_SEL_CH {   //
         if (hi[ch]-lo[ch] > _lsb) {
            switch (BSWhatNext(ch)) {
               case LOOK_UP:     lo[ch] = mid[ch]; break;
               case LOOK_DOWN:   hi[ch] = mid[ch]; break;
               case DONE:        lo[ch] = hi[ch] = mid[ch]; done[ch] = true; break;
            }
         } else {
            lo[ch] = hi[ch] = mid[ch]; done[ch] = true;
#if 0
         if (ch<96)  {
            cout << "BSCmpCal:  ch=" << ch << " \tcmpOut = " << cmpOut[ch]
               << endl;
         }
#endif
         }
      }
      FOR_EACH_SEL_CH { if (done[ch] == false) search_again = true; }
   }
   return mid;
}


