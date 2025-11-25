
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalFI.cpp $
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
// Description: This file describe PpmuCalFI calibration for DPIN96 board
//
//
// 07/21/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>
#include "CDCPpmuCalFI.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "UtilImpl.h"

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


#undef DPIN96_FI_CHAR


extern unsigned FI_DLY;

//static int FI_DELAY[8] = { 58000, 18000, 27000, 100000, 80000, 40000, 30000, 25000 };
// Here are the delay values recommended by Ted.
//static int FI_DELAY[8] = { 10000, 10000, 3000, 1000, 500, 500, 500, 100 };
// Use modified delay values -- need more delay on IR7 (32 mA range)
static int FI_DELAY[8] = { 15000, 10000, 3000, 1000, 500, 500, 500, 200 };

//---------------------------------------------------------------------------
// class CDCPpmuCalFI
//---------------------------------------------------------------------------
CSCDCPpmuCalFI::CSCDCPpmuCalFI(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
   selChnls    = m_DCInterface->GetNumberOfSelectedChannels();
   dpin     = _dpin;
   nvm      = dpin->getNvm();

   /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
   TCdParams  params = {21, 0, 0, 111};
   dpin->cd_setParams(params);
   dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
   dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

   num_ch   = CSCDCCalCommon::getNumCh();
   num_pate = num_ch / 2;
   ALL_CH   = RT_VP_ALL_CH;
   numPEGrpCh = dpin->getNumPEGrpCh();
   m_calUtil    = new CSCDCCalUtil();
   //setExecuted(false);
   m_calUtil->setPass(true);
   // The per-channel version of setPass() added by BJW, 2005-09-22.
   m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
   m_calUtil->set_name("DCPpmuCalFI");
   m_calUtil->set_desc("Do PPMU FI diag/cal/ver for all current ranges.");
   m_calUtil->initPPmuBankRelays(dpin);
   try {
       DAC_CP1  = new double [num_ch];
       DAC_CP2  = new double [num_ch];
       m1       = new double [num_ch];
       m2       = new double [num_ch];
       m3       = new double [num_ch];
       gain     = new double [num_ch];
       offset   = new double [num_ch];
       all_pass = new bool [num_ch];
       offset_per_chan     = new double[num_ch];
       _min_offset_per_ch  = new double [num_ch];
       _max_offset_per_ch  = new double [num_ch];
       _min_gain_per_ch    = new double [num_ch];
       _max_gain_per_ch    = new double [num_ch];
       _min_imeas_err_per_ch    = new double [num_ch];
       _max_imeas_err_per_ch    = new double [num_ch];
       FOR_EACH_CH  {
          all_pass[ch] = true;
          _min_offset_per_ch[ch]  =  1e99;
          _max_offset_per_ch[ch]  = -1e99;
          _min_gain_per_ch[ch]    =  1e99;
          _max_gain_per_ch[ch]    = -1e99;
	  _min_imeas_err_per_ch[ch]   =  1e99;
	  _max_imeas_err_per_ch[ch]   = -1e99;
       }
   }
   catch (...)
   {
   }
}

//---------------------------------------------------------------------------
//##ModelId=4106A44301F6
CSCDCPpmuCalFI::~CSCDCPpmuCalFI()
{
    delete [] DAC_CP1;
    delete [] DAC_CP2;
    delete [] m1;
    delete [] m2;
    delete [] m3;
    delete [] gain;
    delete [] offset;
    delete [] offset_per_chan;
    delete [] all_pass;
    delete [] _min_offset_per_ch;
    delete [] _max_offset_per_ch;
    delete [] _min_gain_per_ch;
    delete [] _max_gain_per_ch;
    delete [] _min_imeas_err_per_ch;
    delete [] _max_imeas_err_per_ch;
    delete m_calUtil;
}


// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCPpmuCalFI::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}

#define adcToCalBusFHigh(connect) dpin->setADCRelays(connect, cal_fh_to_adcin)

//---------------------------------------------------------------------------
bool CSCDCPpmuCalFI::Run()
{
    bool overallResult = true;    // pass
   int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
   string   regName;
   STI_UNITS unit = U_A;
   string   buf1;
   char     buf2[20];
   string   buf3;
   string   brdType;
   string   btype;
   int      hdrflag   = 0;
   char     slot[5];
   int inc_gain = 0;
   int testID = 0;

//    sout << "S" << dpin->getSlot() << " ";
//    sout << "DCPpmuCalFI: PPMU FI cal(using CalRes[] & ADC)..." << endl;
//    m_DCInterface->LogMessage(1,sout);
    if (previewOnly())    return overallResult;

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

    try{

    m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
    TIME_DELAY_us(10000);
    FOR_EACH_SEL_CH { dpin->setCalBusFS(ch, false); } // disconnect all ch from calBus
    dpin->setCalResRelays(false, 0xFF);     // disconnect all res from calBus
    TIME_DELAY_us(10000);
    adcDisconnect();
#   if (0)
    // The connect activity should be done in the function Adc2SH
    adcToCalBusSHigh(true);                 // connect ADC to CalBus SH
#   endif
    //adcToCalBusFHigh(true);                 // BJW
    sout << dec;

    bool *pass = new bool [num_ch];
    FOR_EACH_SEL_CH  { all_pass[ch] = true; }

    for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {
        volt_type = Level_V_IForce;
        m_calUtil->set_details(IRNames[IR]);
        dpin->doLevelTypeSetup(volt_type);
        dpin->setCalResRelays(false, 0xFF);         // disconnect all res from calBus
        dpin->setCalResRelays(true, 1<<(int)IR);    // connect 'IR' cal res to calBus
        TIME_DELAY_us(10000);
        TDCLvlParam *p = &DCLvlParam[volt_type][VRangeSelect_VR1];
        CP1 = p->CP1; CP2 = p->CP2; TP0 = p->TP0;
        // For reference, CP1 = -0.3, CP2 = +0.8, TP0 = 0.0    BJW, 2006-04-04
//******************************************
      //set_test_mode(DIAG);
      if (m_calUtil->runPretest(m_DCInterface)){
          FOR_EACH_SEL_CH {
             // just update run_pass status (for now)
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, true/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, true/*pass*/);

             //m_DCInterface->SetChannelResult(keTR_PASSED, ch);

            if(m_DCInterface->CheckState() == keCMD_STOP)
             throw keTR_ABORTED;
          }
      }
/*****************************************/
        //set_test_mode(CAL);
        if (m_calUtil->get_test_mode() == CAL) {

            int cor;

   // The 'for' loop is used to facilitate the 'repeat measurement' feature.
   // See the end of the for loop.
for(;;)
	{
            bool overallResult_IR = true;   // pass
            std::stringstream comment;

            FOR_EACH_SEL_CH {
               // just update run_pass status (for now)
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
                                  CAL/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
                                  CAL/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);

               if(m_DCInterface->CheckState() == keCMD_STOP)
                throw keTR_ABORTED;
            }
            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);

            string level_name = string("Calibrate ") + string(::Levels[volt_type].name);
            dpin->getNvm()->setPpmuFICalibrated(false);


                if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;
#if 1
            // meas & calc offset
            unsigned int defaultOffset = 0x7FFF;
            unsigned int defaultGain   = 0x7FFF;
            FOR_EACH_SEL_CH {
               dpin->setOffset(ch, volt_type, defaultOffset);
               nvm->setPpmuFIOffsetCor(ch, IR, defaultOffset);
               dpin->setGain(ch, volt_type, defaultGain);
               nvm->setPpmuFIGainCor(ch, IR, defaultGain);
            }
            dpin->reloadCalValuesLocalCopies();

#if 0 && defined(DEBUG_MODE)
            sout << "set gain[allchan] = " << defaultGain << endl;
            sout << "set offset[allchan] = " << defaultOffset << endl;
            m_DCInterface->LogMessage(1,sout);
#endif

            // Measure Vlow and Vhigh
            MeasurePoints(DAC_CP1, DAC_CP2);

            FOR_EACH_SEL_CH {
               // For Current ranges the mid-point = 0.  That's not true for
               // the Venus voltage ranges.
               double Imid = 0.0;

               // Calculate gain
               if (CP2 == CP1)  {
                  gain = 0;
                  sout << "div by zero! " <<__FILE__<< " " <<__LINE__<< endl;
                  m_DCInterface->LogMessage(1,sout);
               }
               else {
                  gain[ch]   = (DAC_CP2[ch] - DAC_CP1[ch]) /
                     ((CP2 - CP1)*IR_range[IR]);
               }

               // Calculate offset - don't call it m2!
               offset[ch] = (DAC_CP2[ch] - Imid) - gain[ch] *
                            (CP2*IR_range[IR] - Imid);

#if 0
               if (ch < 5) {
                  sout << "Ch " << setw(2) << ch << " gain = " << setw(5)
                       << gain[ch] << " offset = " << offset[ch]
                       << setw(10) << endl;
				   m_DCInterface->LogMessage(1,sout);
               }
#endif

               // Calculate cal corrections (invert the gain & offset).
               double gain_cor   = ( 1.0 / gain[ch]);
               double offset_cor = (-1.0 * offset[ch] / gain[ch]);

               // Add code to calibrate gain/offset DAC
	       gain_cor   = dpin->getNvm()->getGainDacValue(ch, gain_cor);
	       offset_cor = dpin->getNvm()->getOffsetDacValue(ch,offset_cor);

#if 0
               if (ch < 5) {
                  sout << "Ch " << setw(2) << ch << " gain_cor = " << setw(5)
                       << gain_cor << " offset_cor = "
                       << offset_cor << setw(10) << endl;
				   m_DCInterface->LogMessage(1,sout);
               }
#endif
               comment.str("");
               comment << "gain correction to hex DAC value, " << level_name << " IR"<<IR;
               // Convert gain & offset correction to hex DAC values.  Most of
               // the constants used here come from the Planet ATE Software
               // Driver document.
                const double minGain = 0.875;
                const double maxGain = 1.125;
                double gainBitWeight = (maxGain-minGain) / 0xFFFF;  // 16 bits
                cor = static_cast<int>((gain_cor - minGain) / gainBitWeight);
                csc::UINT16 gcor = 0x0000 +
                   m_calUtil->check_correction_value(testID, comment.str().c_str(), volt_type,
                   ch, cor, m_DCInterface);

                comment.str("");
                comment << "offset correction to hex DAC value, "<< level_name << " IR"<<IR;
                const double maxOffset = 0.108;
                double offsetBitWeight = (IR_range[IR] * 2 * maxOffset) /
                      0xFFFF;
                cor = static_cast<int>(0x8000 + (offset_cor/offsetBitWeight));

                csc::UINT16 ocor = 0x0000 +
                   m_calUtil->check_correction_value(testID + 1 , comment.str().c_str(), volt_type,
                   ch, cor, m_DCInterface);


#if 0
               if (ch < 5) {
                  sout << "Ch " << setw(2) << ch << " DAC gain_cor = "
                       << setw(7) << gcor << " DAC offset_cor = "
                       << ocor << setw(7) << endl;
				   m_DCInterface->LogMessage(1,sout);
               }
#endif

                // Apply gain & offset correction to hardware now.
                dpin->setGain  (ch, volt_type, gcor);
                dpin->setOffset(ch, volt_type, ocor);
                // Store the cal corrections in the Nvm object (i.e. EEPROM)
                dpin->storePpmuFIGainCor  (ch, IR, gcor);
                dpin->storePpmuFIOffsetCor(ch, IR, ocor);
                dpin->reloadCalValuesLocalCopies();

                // Update the per-channel pass/fail flags in Nvm (EEPROM).
                bool result = gcor != 0 && gcor != 0xFFFF;
                all_pass[ch] &= result;


                if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;

                if ((result == false) || (m_calUtil->getPass() == false) ||
                    (m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false)) {
                  overallResult_IR = false;    // fail
                }

                nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
                                     CAL/*test_mode*/, GAIN/*gain_offset*/,
                                     result);
                result = ocor != 0 && ocor != 0xFFFF;


                if ((result == false) || (m_calUtil->getPass() == false) ||
                    (m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false)) {
                  overallResult_IR = false;    // fail
                }

                nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
                                     CAL/*test_mode*/, OFFSET/*gain_offset*/,
                                     result);
                all_pass[ch] &= result;

                if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;
            }

#endif

            dpin->getNvm()->setPpmuFICalibrated(true);
            //setExecuted(true);

            if ((m_calUtil->getPass() == false) ||
                (m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false)) {
              overallResult_IR = false;    // fail
            }

            FOR_EACH_SEL_CH{
               all_pass[ch]&=m_calUtil->getPass(ch);
            }


            testID = testID + 2;

#if 1
			int ret = m_DCInterface->ReportMsrmntResult((overallResult_IR == true) ? keTR_PASSED : keTR_FAILED);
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

			bool reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) {
				string str = DiagSupportLib::GetExternalName();
				str += " Interrupted by User\n";
				m_DCInterface->LogMessage(1,sout);
                                return keTR_ABORTED;
                        }
#endif
        }
        }
/*****************************************/
        //set_test_mode(VER);
        if (m_calUtil->get_test_mode() == VER) {
            dpin->applyLevelCal(Level_V_IForce);     // BJW
            dpin->reloadCalValuesLocalCopies();      // BJW
            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
           // sout << endl << "VERIFY: Check calibration for " 
             //            << ::Levels[volt_type].name << (int)IR  << endl;
            //m_DCInterface->LogMessage(1,sout);
            FOR_EACH_SEL_CH {
               _min_offset_per_ch[ch]  =  1.0E+99;
               _max_offset_per_ch[ch]  = -1.0E+99;
               _min_gain_per_ch[ch]    =  1.0E+99;
               _max_gain_per_ch[ch]    = -1.0E+99;
	       _min_imeas_err_per_ch[ch]    =  1.0E+99;
               _max_imeas_err_per_ch[ch]    = -1.0E+99;
            }

//            dpin->applyLevelCal(volt_type);
            // Order the test points so that 0 (i.e. force 0.0 Amp) comes
            // first.  This is necessary so we can measure offset before gain
            // (% of reading error).
#if defined(DPIN96_FI_CHAR)
            double Points[] = {
                0.0*IR_range[IR],
               -0.5*IR_range[IR],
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
            double Points[] = { TP0*IR_range[IR], CP1*IR_range[IR], CP2*IR_range[IR],
            -0.1*IR_range[IR] };
#endif
            double error;
            double /*stdev_offset,*/  s1_offset[sizeof( Points )/sizeof( Points[0] )],  s2_offset[sizeof( Points )/sizeof( Points[0] )];
            double /*stdev_gain,*/    s1_gain[sizeof( Points )/sizeof( Points[0] )],    s2_gain[sizeof( Points )/sizeof( Points[0] )];
	    double /*stdev_imeas_err,*/    s1_imeas_err[sizeof( Points )/sizeof( Points[0] )],  s2_imeas_err[sizeof( Points )/sizeof( Points[0] )];
            // Record min, max, and avg over all channels for all test points
            double min_offset_all_chan[sizeof( Points )/sizeof( Points[0] )],  avg_offset_all_chan;
	    double max_offset_all_chan[sizeof( Points )/sizeof( Points[0] )];
            double min_gain_all_chan[sizeof( Points )/sizeof( Points[0] )],    avg_gain_all_chan;
	    double max_gain_all_chan[sizeof( Points )/sizeof( Points[0] )];
	    double min_imeas_err_all_chan[sizeof( Points )/sizeof( Points[0] )],    avg_imeas_err_all_chan;
	    double max_imeas_err_all_chan[sizeof( Points )/sizeof( Points[0] )];
	    double guardBandHigh = 100.0;
	    double guardBandLow  = 100.0;

            FOR_EACH_SEL_CH  {
               all_pass[ch] = true;
               dpin->loadPateDataByPin(ch, A_PE_PPMU_CFG, PPMU_En_Off);
            }
/*
            MeasGain(m1);
            _min = 1e6; _max = -1e6;
            FOR_EACH_SEL_CH {
                double mm = m1[ch];
                s1 += mm;
                if (_min > mm)   _min = mm;
                if (_max < mm)   _max = mm;
//                cout << "ch#" << setw(2) << ch << "  m1= " << m1[ch] << endl;
                s2 += (mm*mm);
            }
            m_avg = s1 / num_ch;
            stdev_ = sqrt((num_ch*s2-s1*s1)/num_ch/(num_ch-1));
            sout << Levels[volt_type].name
                 << " SUMMARY: GAIN(min/avg/max/stdev_) = (" << _min  << " / " << m_avg
                 << " / " << _max << " / " << stdev_ << ")" << endl;
*/          double point, mm;
            // Record min, max, and avg over all channels, AND for all test
            // points.
            double min_offset_all_points  = +1e99, max_offset_all_points  = -1e99, avg_offset_all_points  = 0;
            double min_gain_all_points = +1e99,    max_gain_all_points = -1e99,    avg_gain_all_points = 0;
	    double min_imeas_err_all_points = +1e99,    max_imeas_err_all_points = -1e99,    avg_imeas_err_all_points = 0;
	    TLimits offset_limits, error_limits, FI_limits, MI_limits, CMI_limits;
            for (unsigned int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {
                point = Points[p];
		if ( Level_V_IForce == volt_type ) {
		    FOR_EACH_SEL_CH { dpin->setPPmuIForce(ch, IR_range[IR], point); }
		} else {
		    FOR_EACH_SEL_CH { dpin->setVolt(ch, volt_type, IR_range[IR], point); }
		}
		REAL_TIME_SET_VOLT();  // wait 300us
		min_offset_all_chan[p] = min_gain_all_chan[p] = min_imeas_err_all_chan[p] = 1e99;
		max_offset_all_chan[p] = max_gain_all_chan[p] = max_imeas_err_all_chan[p] = -1e99;
		avg_offset_all_chan = avg_gain_all_chan = avg_imeas_err_all_chan= 0;
		s1_offset[p] = s1_gain[p] = s1_imeas_err[p] = 0.0;
		s2_gain[p] = s2_offset[p] = s2_imeas_err[p] = 0.0;
		FOR_EACH_SEL_CH dpin->setCalBusFS(ch, false);
		++inc_gain; // = m_DCInterface->m_dlog->getTestID();
		FOR_EACH_SEL_CH {

#if defined(DPIN96_FI_CHAR)
                   // This section not for production use!  BJW, 2006-04-17.
                   // Run verify with default cal values.
                   dpin-> setGain(ch, volt_type, 0x7FFF);
                   dpin-> setOffset(ch, volt_type, 0x7FFF);
#endif


                   dpin->loadPateDataByPin(ch, A_PE_PPMU_CFG, PPMU_En_On);
                   Adc2SH(ch);
                   CSCUtilImpl::DMD_wait(300.0e-06);
                   double imeas = adcMeasVolt() / dpin->restoreCalResValue(IR);
                   dpin->loadPateDataByPin(ch, A_PE_PPMU_CFG, PPMU_En_Off);
                   dpin->setCalBusFS(ch, false);
                   error = imeas - point; // error
                   mm = error/* - GND_OFS*/;
                   //nvm->get_limits((TCalItem)(CAL_ITEM_FIRST_FI+IR), limits);
                   //bool f_pass = mm > limits.min/*-10e-3*/ && mm < limits.max/*10e-3*/;
		    nvm->get_enhanced_limits((TCalItem)(+CAL_ITEM_FIRST_FI+IR),
					    offset_limits, error_limits,
					    FI_limits, MI_limits, CMI_limits);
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
		   char buf3[40];
		   sprintf(buf3, "Check calibration for FI%d", (int)IR);
		   regName = buf3;

		   if (IR <= 4) {  //switch to display in uA units
		     unit = U_A;
		   }else{
		     unit = U_A;
		   }
		   unsigned gbflag = 0;

                   if (point == 0.0)  {
					   char bufr[60];
                      offset_per_chan[ch] = mm;
                      s1_offset[p] += mm;
                      s2_offset[p] += (mm*mm);
                      if (_min_offset_per_ch[ch] > mm) {
                         _min_offset_per_ch[ch] = mm;
                      }
                      if (_max_offset_per_ch[ch] < mm) {
                         _max_offset_per_ch[ch] = mm;
                      }
                      if (min_offset_all_chan[p] > mm) {
                         min_offset_all_chan[p] = mm;
                      }
                      if (max_offset_all_chan[p] < mm) {
                         max_offset_all_chan[p] = mm;
                      }

                      result = CSCDCCalUtil::compareIVerData2(inc_gain,
								   ch,
								   regName,
							       unit,
							       point,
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
                      // Note:  This step requires that offset be the FIRST
                      // test point measured during verify.
                      error = (((imeas - offset_per_chan[ch]) - point) /
                            IR_range[IR] );
                      double gn = 1.0 + error;
		      double imeas_err = imeas - point;
                      s1_gain[p] += error;
                      s2_gain[p] += (error*error);
		      s1_imeas_err[p] += imeas_err;
		      s2_imeas_err[p] += (imeas_err*imeas_err);
                      if (_min_gain_per_ch[ch] > gn) {
                         _min_gain_per_ch[ch] = gn;
                      }
                      if (_max_gain_per_ch[ch] < gn) {
                         _max_gain_per_ch[ch] = gn;
                      }
                      if (min_gain_all_chan[p] > gn) {
                         min_gain_all_chan[p] = gn;
                      }
                      if (max_gain_all_chan[p] < gn) {
                         max_gain_all_chan[p] = gn;
                      }
		      if (_min_imeas_err_per_ch[ch] > imeas_err) {
                         _min_imeas_err_per_ch[ch] = imeas_err;
                      }
                      if (_max_imeas_err_per_ch[ch] < imeas_err) {
                         _max_imeas_err_per_ch[ch] = imeas_err;
                      }
		      if (min_imeas_err_all_chan[p] > imeas_err) {
			  min_imeas_err_all_chan[p] = imeas_err;
                      }
                      if (max_imeas_err_all_chan[p] < imeas_err) {
			  max_imeas_err_all_chan[p] = imeas_err;
                      }

		      //display measurements in datalogger as per Ted and manufacturing
					  result = CSCDCCalUtil::compareIVerData2(inc_gain,
					 			   ch,
								   regName,
							       unit,
							       point,
							       imeas,
							       guardBandHigh,
							       guardBandLow,
							       point + FI_limits.min,
							       point + FI_limits.max,
							       hdrflag,
							       gbflag,
							       m_DCInterface);
		   }

		   all_pass[ch] &= ( !result );
		   if ( CSC::Diag::keCalDiagFail == result) {
		     overallResult = false;    // fail
		     m_calUtil->setPass(ch, false);
		   }

                   if(m_DCInterface->CheckState() == keCMD_STOP)
                     throw keTR_ABORTED;
			/*if(CSC::Diag::keCalDiagPass == result )
				m_DCInterface->LogMessage(1,sout);
			else
				m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, p*10, DiagSupportLib::GetExternalName(), sout);*/
#if 0
     	   int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
							       ? keTR_PASSED : keTR_FAILED);
                   if (ret == keCMD_REPEAT_MEASUREMENT) {
                       ch--;
                       m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
                       continue;
                   }
                   else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                       throw keTR_ABORTED;
                   }else
					   break;
#else
					bool reset_pushed = DiagSupportLib::DiagUserReset();
					if (reset_pushed) {
						string str = DiagSupportLib::GetExternalName();
						str += " Interrupted by User";
						///<SPR_128061> In the original source (see above) "throw" statement is used
						m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
						throw keTR_ABORTED;
					}
#endif
						///</SPR_128061>

                }// FOR_EACH_SEL_CH

		m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
                TIME_DELAY_us(10000);
				//m_DCInterface->LogMessage(1,sout);
            } // for (int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) { //}

            for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {

		point = Points[q];
		avg_offset_all_chan = avg_gain_all_chan = avg_imeas_err_all_chan= 0.0;
		//stdev_offset = stdev_gain = stdev_imeas_err =0.0;
                avg_offset_all_chan  = s1_offset[q]  / num_ch;
                avg_gain_all_chan    = s1_gain[q] / num_ch;
		avg_imeas_err_all_chan   = s1_imeas_err[q]/ num_ch;
                //stdev_offset  = sqrt((num_ch*s2_offset[q]-s1_offset[q]*s1_offset[q])/num_ch/(num_ch-1));
                //stdev_gain    = sqrt((num_ch*s2_gain[q]-s1_gain[q]*s1_gain[q])/num_ch/(num_ch-1));
		//stdev_imeas_err   = sqrt((num_ch*s2_imeas_err[q]-s1_imeas_err[q]*s1_imeas_err[q])/num_ch/(num_ch-1));

                if (point == 0.0)  {
                   if (min_offset_all_points > min_offset_all_chan[q]) {
                      min_offset_all_points = min_offset_all_chan[q];
                   };
                   if (max_offset_all_points < max_offset_all_chan[q]) {
                      max_offset_all_points = max_offset_all_chan[q];
                   };
                   avg_offset_all_points += avg_offset_all_chan;
                  /* sout << ::Levels[volt_type].name << " (IR" << (int)IR
                       << ") offset SUMMARY: (point=" << Points[q]
		       << "[A]) ERROR(min/avg/max/stdev_offset) = (" << setprecision(3) << min_offset_all_chan[q]
			<< " / " << setprecision(3) <<avg_offset_all_chan
			<< " / " << setprecision(3) << max_offset_all_chan[q]
			<< " / " <<setprecision(3) <<  stdev_offset << ")" << endl;*/
                }
                else  {
                   if (min_gain_all_points > min_gain_all_chan[q]) {
                      min_gain_all_points = min_gain_all_chan[q];
                   };
                   if (max_gain_all_points < max_gain_all_chan[q]) {
                      max_gain_all_points = max_gain_all_chan[q];
                   };

                   avg_gain_all_points += avg_gain_all_chan;
		   if (min_imeas_err_all_points > min_imeas_err_all_chan[q]) {
                      min_imeas_err_all_points = min_imeas_err_all_chan[q];
                   };
                   if (max_imeas_err_all_points < max_imeas_err_all_chan[q]) {
                      max_imeas_err_all_points = max_imeas_err_all_chan[q];
                   };
                   avg_imeas_err_all_points += avg_imeas_err_all_chan;
                   /*sout << endl << ::Levels[volt_type].name << " (IR" << (int)IR
			<< ")  imeas_err  SUMMARY: (point=" << setprecision(3) << Points[q]
			<< "[A]) ERROR(min/avg/max/stdev_imeas) = (" << setprecision(3) << min_imeas_err_all_chan[q]
			<< " / " << setprecision(3) << avg_imeas_err_all_chan
			<< " / " << setprecision(3) <<max_imeas_err_all_chan[q]
			<< " / " << setprecision(3) << stdev_imeas_err << ")" << endl;  */
                }
	    }// for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++)
            FOR_EACH_SEL_CH {
                nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR), VER/*test_mode*/,
                                   GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
                nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_FI+IR), VER/*test_mode*/,
                                   OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);


                if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;

                TLimits offset_errors_per_ch;
                //TLimits gain_errors_per_ch;
		TLimits imeas_errors_per_ch;
                offset_errors_per_ch.min = _min_offset_per_ch[ch];
                offset_errors_per_ch.max = _max_offset_per_ch[ch];
                //gain_errors_per_ch.min = _min_gain_per_ch[ch] - 1.0;
                //gain_errors_per_ch.max = _max_gain_per_ch[ch] - 1.0;
		imeas_errors_per_ch.min = _min_imeas_err_per_ch[ch];
                imeas_errors_per_ch.max = _max_imeas_err_per_ch[ch];
                nvm->set_enhanced_errorsPerCh(ch,
					      (TCalItem)(+CAL_ITEM_FIRST_FI+IR),
					      offset_errors_per_ch, imeas_errors_per_ch);

            }
            // Average offset is calculated only for the test point(s) where
            // FI = 0.0 (i.e. just one point).  Avg gain is calculated
            // based on all remaining test points.
            avg_offset_all_points  /= 1;
            avg_gain_all_points /= (sizeof(Points)/sizeof(Points[0])) - 1;
            avg_imeas_err_all_points  /= 1;

            nvm->set_FI_statistic(IR,
				  min_offset_all_points,  avg_offset_all_points,  max_offset_all_points,
				  min_imeas_err_all_points,    avg_imeas_err_all_points,    max_imeas_err_all_points);

            sout << endl;
         /*   sout << ::Levels[volt_type].name << " (IR" << (int)IR
		<< ") SUMMARY: offset (min..max)= (" << setprecision(3) << min_offset_all_points
		 << ", " << setprecision(3) << max_offset_all_points
		 << ") range=" << setprecision(3) << max_offset_all_points - min_offset_all_points << endl;
            sout << ::Levels[volt_type].name << " (IR" << (int)IR
		<< ") SUMMARY: imeas_err   (min..max)= (" << setprecision(3) << min_imeas_err_all_points << ", "
		 << setprecision(3) << max_imeas_err_all_points
		 << ") range=" << setprecision(3) << max_imeas_err_all_points - min_imeas_err_all_points << endl << endl;
		 	m_DCInterface->LogMessage(1,sout);
           */ //setExecuted(true);
        }

/*****************************************/
      }
      if(m_calUtil->get_test_mode() == CAL || m_calUtil->get_test_mode() == VER)
      {
        FOR_EACH_SEL_CH{
          //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
        }
      }

      delete [] pass;

}
catch(teTaskResult taskResul)
{
		overallResult = false;
  string str = DiagSupportLib::GetExternalName();
  str += " : Aborted by User\n";
  m_DCInterface->LogMessage(1,sout);
	}

	adcDisconnect();
	dpin->setCalBusFS(ALL_CH, false);
	dpin->setCalResRelays(false, 0xFF);
	m_calUtil->setPPmuBankRelays(false, 0xFF);
        m_calUtil->enableDrivers(dpin);

	for (IR = (IRangeSelect)0; IR < (IRangeSelect)NUM_IR; IR=(IRangeSelect)(IR+1)) {
		dpin->setPPmuIForceAllChnls( IR_range[IR], 0.0);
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
void CSCDCPpmuCalFI::MeasurePoints(double *iLow, double *iHigh)
{
         // set all channels to CP1 voltage
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
         TIME_DELAY_us(10000);
         // Force Vlow (Ilow)
	 if ( Level_V_IForce == volt_type ) {
	     FOR_EACH_SEL_CH { dpin->setPPmuIForce(ch, IR_range[IR], CP1*IR_range[IR]); }
	 } else {
	     FOR_EACH_SEL_CH { dpin->setVolt(ch, volt_type, IR_range[IR], CP1*IR_range[IR]); }
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage on all channels by ADC
         FOR_EACH_SEL_CH dpin->setCalBusFS(ch, false);

         CSCUtilImpl::DMD_wait(1.0);   // BJW
         FOR_EACH_SEL_CH {
            Adc2SH(ch);
            iLow[ch] = adcMeasVolt() / dpin->restoreCalResValue(IR);
#if 0
            {
               csc::UINT16   offset, gain;
               unsigned int defaultOffset = 0x7FFF;
               unsigned int defaultGain   = 0x7FFF;

               dpin->getOffset(ch, volt_type, offset);
               dpin->getGain(  ch, volt_type, gain);
               if ((offset != defaultOffset) || (gain != defaultGain)) {
                  sout << "Warning!  Gain / Offset DAC values are not "
                       << "as expected!" << endl;
               }
               // TODO:  set breakpoint here, and check the DAC values with
               // bringup tool.  The getOffset() and getGain() functions do not
               // work yet.
            }
#endif
            dpin->setCalBusFS(ch, false);
#if 0
  if (ch<5) {
     cout << "ch#" << dec << ch << "  iLow[ch] = " << DAC_CP1[ch] << endl;
     }
#endif
            if(m_DCInterface->CheckState() == keCMD_STOP)
              throw keTR_ABORTED;
         }

         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
         TIME_DELAY_us(10000);
         // set all channels to CP2 voltage
	 if ( Level_V_IForce == volt_type ) {
	     FOR_EACH_SEL_CH { dpin->setPPmuIForce(ch, IR_range[IR], CP2*IR_range[IR]); }
	 } else {
	     FOR_EACH_SEL_CH { dpin->setVolt(ch, volt_type, IR_range[IR], CP2*IR_range[IR]); }
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage on all channels by ADC
         FOR_EACH_SEL_CH dpin->setCalBusFS(ch, false);
         CSCUtilImpl::DMD_wait(1.0);   // BJW
         FOR_EACH_SEL_CH {
            Adc2SH(ch);
            iHigh[ch] = adcMeasVolt() / dpin->restoreCalResValue(IR);
            dpin->setCalBusFS(ch, false);
//   if (ch<5) cout << "ch#" << dec << ch << "  DAC_CP2[ch] = " << DAC_CP2[ch] << endl;

            if(m_DCInterface->CheckState() == keCMD_STOP)
              throw keTR_ABORTED;
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
         TIME_DELAY_us(10000);

}

//---------------------------------------------------------------------------

// Connect the central ADC to the PMU Sense High (SH) bus.

void CSCDCPpmuCalFI::Adc2SH(int ch)
{
   numPEGrpCh = dpin->getNumPEGrpCh();

   if(m_calUtil->PpmuBankRelayClosed(ch) == false) {
     int a = 1<<(ch/numPEGrpCh);
     m_calUtil->setPPmuBankRelays(false, 0xFF);
     TIME_DELAY_us(10000);
     m_calUtil->setPPmuBankRelays(true, a);
     TIME_DELAY_us(10000);
   }
   //dpin->setCalBusFS_ex(ch, ForceOnSenseOff);
   dpin->setCalBusFS_ex(ch, ForceOnSenseOff);    // BJW
   dpin->setADCRelays(true, dpin96::CAL_SH_TO_ADCIN);
   // Turn OFF the SV switch
   dpin->getpPate()->loadPateData(ch, A_PE_CPU_FORCE, CPU_SV_0_Off );

   if (ch == 0)  {
      TIME_DELAY_us(20000);
   }
   TIME_DELAY_us(FI_DELAY[IR]);
}

